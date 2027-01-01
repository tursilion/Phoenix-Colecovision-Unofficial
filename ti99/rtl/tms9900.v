// TMS9900 for the CollectorVision Phoenix TI-99/4A core.
//
// Written for this project.  Instruction results, the order of the memory
// accesses and the cycle counts are checked in lockstep against Classic99's
// CPU (sim/cpu).
//
// Timing: the core runs on a fast clock (clk) and finishes an instruction's
// work early.  `debt` holds the 3MHz cycles it still owes; the next
// instruction starts when they are paid.  `tick` is one clock per 3MHz
// cycle.  An access to memory behind the console's 8-bit multiplexer
// (`slow`) owes 4 more.  `freeze` stops the paying (GROM READY, a page
// being fetched from the SD card), so that time comes on top.  `turbo`
// (Overdrive) forgives all of it; freeze still works because the memory
// controller withholds mem_ack.
//
// Memory: mem_req stays up, with address, write flag and data, until
// mem_ack; mem_rdata is taken in the clock of mem_ack.

`timescale 1ns / 1ps

module tms9900
  ( input             clk
  , input             reset
  , input             tick
  , input             turbo
  , input             freeze

  , output reg        mem_req = 0
  , output reg        mem_we = 0
  , output reg [15:0] mem_addr = 0      // always even
  , output reg [15:0] mem_wdata = 0
  , output reg        mem_iaq = 0       // an instruction's first word
  , input             mem_ack
  , input      [15:0] mem_rdata
  , input             slow

  , output reg [11:0] cru_addr = 0
  , output reg        cru_out = 0
  , output reg        cru_stb = 0       // one clock: cru_out is valid
  , output reg        cru_rd = 0        // one clock: cru_in is taken
  , input             cru_in            // taken 3 clocks after cru_addr

  , input             int_req           // level 1, the only one a 4A has
  , input             load_req          // LOAD: vector FFFC, never masked
  , output reg        load_ack = 0      // one clock, before its first access
  , output reg        rtwp_done = 0     // one clock, after an RTWP's reads
  );

   reg [15:1] pc /* verilator public_flat_rw */ = 0;
   reg [15:1] wp /* verilator public_flat_rw */ = 0;
   reg [15:0] st /* verilator public_flat_rw */ = 0;
   reg [15:0] ir = 0;
   reg [15:0] md = 0;           // last word read
   reg [15:0] ea = 0;           // operand address
   reg [15:0] sv = 0;           // source value
   reg [15:0] x = 0;            // work: index, quotient, CRU data
   reg  [4:0] cnt = 0;
   reg        dst = 0;          // working on the destination operand
   reg        noint /* verilator public_flat_rw */ = 0;        // the next instruction can't be interrupted
   reg signed [9:0] debt /* verilator public_flat_rw */ = 0;

   localparam LGT = 15, AGT = 14, EQ = 13, CY = 12, OV = 11, OP = 10, XF = 9;

   localparam [5:0]
     FETCH = 0, DEC = 1, EXEC = 2, MEM = 3, OPA = 4, OPA1 = 5, OPA2 = 6,
     OPA3 = 7, OPA4 = 8, OPDONE = 9, SRCGOT = 10, DSTGOT = 11, ALU = 12,
     WB = 13, IMM = 14, IMMGOT = 15, SH0 = 16, SH1 = 17, SH2 = 18, SHW = 19,
     CTX0 = 20, CTX1 = 21, CTX2 = 22, CTX3 = 23, CTX4 = 24, CTX5 = 25,
     RT1 = 26, RT2 = 27, RT3 = 28, CRB = 29, CRB1 = 30, CR0 = 31, CR1 = 32,
     CR2 = 33, CR3 = 34, CRE = 35, STW = 36, MUL1 = 37, MUL2 = 38, MUL3 = 39,
     DIV1 = 40, DIV2 = 41, DIV3 = 42, DIV4 = 43, IDLE = 44, ONEGOT = 45,
     RESET = 46, XGOT = 47, CTXX = 48;
   reg [5:0] state /* verilator public_flat_rw */ = RESET;
   reg [5:0] ret = 0;

   // Instruction classes, from ir
   wire two    = ir[15] | ir[14];                      // format I
   wire bytes  = two ? ir[12]                          // byte operands
               : ir[15:11] == 5'b00110 && ir[9:6] != 0 && ir[9:6] <= 8;
   wire is_c   = ir[15:13] == 3'b100;
   wire is_mov = ir[15:13] == 3'b110;

   // Workspace register addresses
   reg  [4:0] rn;
   wire [15:0] wreg = {wp + {10'd0, rn}, 1'b0};
   always @* case (state)
     OPA:              rn = dst ? ir[9:6] : ir[3:0];
     SRCGOT:           rn = ir[9:6];
     SH0:              rn = 0;
     CRB, OPDONE:      rn = 12;
     MUL3, DIV1, DIV4: rn = ir[9:6] + 5'd1;
     DIV3:             rn = ir[9:6];
     CTXX, ONEGOT:     rn = 11;
     CTX1, RT2:        rn = 13;
     CTX2, RT1:        rn = 14;
     CTX3, EXEC:       rn = state == EXEC ? ir[3:0] : 4'd15;
     default:          rn = ir[3:0];
   endcase

   // The operand in md, in the upper byte for byte instructions
   wire [15:0] mdb = !bytes ? md : ea[0] ? {md[7:0], 8'd0} : {md[15:8], 8'd0};

   // ALU: d (destination) with s (source)
   reg  [15:0] d, s;
   reg   [2:0] f;
   localparam [2:0] F_ADD = 0, F_SUB = 1, F_AND = 2, F_ANDN = 3, F_OR = 4,
                    F_XOR = 5, F_S = 6;
   always @* begin
      d = mdb;
      s = sv;
      f = F_S;
      if (state == IMMGOT) begin
         // sv = immediate, md = register
         case (ir[7:5])
           3'd0:    f = F_S;                           // LI
           3'd1:    f = F_ADD;                         // AI
           3'd2:    f = F_AND;                         // ANDI
           3'd3:    f = F_OR;                          // ORI
           default: begin f = F_SUB; d = sv; s = md; end // CI
         endcase
      end else if (two)
        case (ir[15:13])
          3'b010:  f = F_ANDN;                         // SZC
          3'b011:  f = F_SUB;                          // S
          3'b100:  f = F_SUB;                          // C
          3'b101:  f = F_ADD;                          // A
          3'b111:  f = F_OR;                           // SOC
          default: f = F_S;                            // MOV
        endcase
      else if (ir[13])
        case (ir[12:10])
          3'b000:  begin f = F_ANDN; d = sv; s = md; end // COC
          3'b001:  f = F_AND;                          // CZC
          3'b010:  f = F_XOR;                          // XOR
          default: begin f = F_SUB; d = x; s = sv; end // DIV
        endcase
      else
        case (ir[9:6])                                 // one operand
          4'h3:    begin f = F_S; s = 16'h0000; end    // CLR
          4'hC:    begin f = F_S; s = 16'hFFFF; end    // SETO
          4'h4, 4'hD: begin f = F_SUB; d = 0; s = md; end // NEG, ABS
          4'h5:    begin f = F_XOR; s = 16'hFFFF; end  // INV
          4'h6:    begin f = F_ADD; s = 16'd1; end     // INC
          4'h7:    begin f = F_ADD; s = 16'd2; end     // INCT
          4'h8:    begin f = F_ADD; s = 16'hFFFF; end  // DEC
          4'h9:    begin f = F_ADD; s = 16'hFFFE; end  // DECT
          default: begin f = F_S; s = {md[7:0], md[15:8]}; end // SWPB
        endcase
   end
   wire        sub = f == F_SUB;
   wire [16:0] sum = {1'b0, d} + {1'b0, s ^ {16{sub}}} + {16'd0, sub};
   reg  [15:0] r;
   always @* case (f)
     F_ADD, F_SUB: r = sum[15:0];
     F_AND:        r = d & s;
     F_ANDN:       r = d & ~s;
     F_OR:         r = d | s;
     F_XOR:        r = d ^ s;
     default:      r = s;
   endcase
   wire r_z   = r == 0;
   wire r_ov  = (d[15] ^ s[15] ^ !sub) && r[15] != d[15];
   wire c_agt = d[15] != s[15] ? d[15] : !sum[16];     // s > d, signed

   // Flags of a plain value (shifts, CRU)
   wire x_z = x == 0;

   // Shifts, one place a clock, in x
   wire       sh_out = ir[9:8] == 2'b10 ? x[15] : x[0];
   wire [15:0] sh_x  = ir[9:8] == 2'b10 ? {x[14:0], 1'b0}
                     : {ir[9:8] == 2'b00 ? x[15] : ir[9:8] == 2'b11 & x[0], x[15:1]};

   reg [31:0] product = 0;
   always @(posedge clk) product <= sv * md;

   reg jump;
   always @* case (ir[11:8])
     4'h0:    jump = 1;
     4'h1:    jump = !st[AGT] && !st[EQ];
     4'h2:    jump = !st[LGT] ||  st[EQ];
     4'h3:    jump =  st[EQ];
     4'h4:    jump =  st[LGT] ||  st[EQ];
     4'h5:    jump =  st[AGT];
     4'h6:    jump = !st[EQ];
     4'h7:    jump = !st[CY];
     4'h8:    jump =  st[CY];
     4'h9:    jump = !st[OV];
     4'hA:    jump = !st[LGT] && !st[EQ];
     4'hB:    jump =  st[LGT] && !st[EQ];
     default: jump =  st[OP];
   endcase

   reg [6:0] owe;      // cycles added in this clock

   task rd(input [15:0] a, input [5:0] next);
      begin
         mem_addr <= {a[15:1], 1'b0};
         mem_we <= 0;
         mem_req <= 1;
         ret <= next;
         state <= MEM;
      end
   endtask
   task wr(input [15:0] a, input [15:0] v, input [5:0] next);
      begin
         mem_addr <= {a[15:1], 1'b0};
         mem_wdata <= v;
         mem_we <= 1;
         mem_req <= 1;
         ret <= next;
         state <= MEM;
      end
   endtask
   task imm(input [5:0] next);          // the word at PC
      begin
         rd({pc, 1'b0}, next);
         pc <= pc + 15'd1;
      end
   endtask

   wire int_now  = int_req && st[3:0] != 0;
   wire paid     = turbo || debt <= 0;

   always @(posedge clk) begin
      owe = 0;
      cru_stb <= 0;
      cru_rd <= 0;
      load_ack <= 0;
      rtwp_done <= 0;

      case (state)
        RESET: begin
           st[3:0] <= 0;
           ea <= 0;
           owe = 26;
           rd(16'h0000, CTX0);
        end

        FETCH: begin
           dst <= 0;
           ir[15:0] <= 16'h0400;        // an interrupt works like a BLWP
           if (paid) begin
              if (load_req && !noint) begin
                 load_ack <= 1;
                 ea <= 16'hFFFC;
                 cnt[4:0] <= 5'h10;     // new interrupt mask, and: set it
                 owe = 22;
                 rd(16'hFFFC, CTX0);
              end else if (int_now && !noint) begin
                 ea <= 16'h0004;
                 cnt[4:0] <= 5'h10;
                 owe = 22;
                 rd(16'h0004, CTX0);
              end else begin
                 cnt <= 0;
                 noint <= 0;
                 mem_iaq <= 1;
                 imm(DEC);
              end
           end
        end

        MEM: if (mem_ack) begin
           mem_req <= 0;
           mem_iaq <= 0;
           if (!mem_we) md <= mem_rdata;
           if (slow) owe = 4;
           state <= ret;
        end

        DEC: begin
           ir <= md;
           state <= EXEC;
        end

        EXEC: begin
           state <= FETCH;
           owe = 6;                             // illegal instructions
           casez (ir)
             16'b1???_????_????_????,
             16'b01??_????_????_????: begin owe = 14; state <= OPA; end
             16'b0011_0???_????_????: begin     // LDCR, STCR
                owe = !ir[10] ? 20 : ir[9:6] == 0 ? 60 : ir[9:6] < 8 ? 42
                    : ir[9:6] == 8 ? 44 : 58;
                state <= OPA;
             end
             16'b0011_10??_????_????: begin owe = 52; state <= OPA; end // MPY
             16'b0011_11??_????_????: begin owe = 16; state <= OPA; end // DIV
             16'b0010_11??_????_????: begin owe = 36; state <= OPA; end // XOP
             16'b0010_????_????_????: begin owe = 14; state <= OPA; end
             16'b0001_11??_????_????:
                if (ir[9:8] == 0) begin         // JOP
                   owe = jump ? 10 : 8;
                   if (jump) pc <= pc + {{7{ir[7]}}, ir[7:0]};
                end else begin                  // SBO, SBZ, TB
                   owe = 12;
                   state <= CRB;
                end
             16'b0001_????_????_????: begin
                owe = jump ? 10 : 8;
                if (jump) pc <= pc + {{7{ir[7]}}, ir[7:0]};
             end
             16'b0000_10??_????_????: begin     // shifts
                owe = ir[7:4] == 0 ? 20 : 12;
                cnt <= {1'b0, ir[7:4]};
                state <= ir[7:4] == 0 ? SH0 : SH1;
             end
             16'b0000_0111_1???_????: ;
             16'b0000_01??_????_????: begin
                case (ir[9:6])
                  4'h0:       owe = 26;         // BLWP
                  4'h1:       owe = 8;          // B
                  4'h2:       owe = 4;          // X: 8, less a fetch
                  4'h4, 4'hA, 4'hD: owe = 12;   // NEG, BL, ABS
                  default:    owe = 10;
                endcase
                state <= OPA;
             end
             16'b0000_0010_1010_????,
             16'b0000_0010_1011_????: begin owe = 8; state <= STW; end  // STWP
             16'b0000_0010_1100_????,
             16'b0000_0010_1101_????: begin owe = 8; state <= STW; end  // STST
             16'b0000_0010_111?_????: begin owe = 10; imm(IMM); end     // LWPI
             16'b0000_0011_000?_????: begin owe = 16; imm(IMM); end     // LIMI
             16'b0000_0010_????_????: begin
                owe = ir[7:5] == 0 ? 12 : 14;
                imm(IMM);
             end
             16'b0000_0011_100?_????: begin     // RTWP
                owe = 14;
                sv <= {wp, 1'b0};
                rd({wp + 15'd15, 1'b0}, RT1);
             end
             16'b0000_0011_010?_????: begin     // IDLE
                owe = 12;
                state <= IDLE;
             end
             16'b0000_0011_011?_????: begin     // RSET
                owe = 12;
                st[3:0] <= 0;
             end
             16'b0000_0011_101?_????,
             16'b0000_0011_11??_????: owe = 12; // CKON, CKOF, LREX
             default: ;
           endcase
        end

        IDLE: if (int_now || load_req) state <= FETCH;

        // ---- operand address: into ea; dst says which one -------------
        OPA: begin
           x <= 0;
           ea <= wreg;
           case (dst ? ir[11:10] : ir[5:4])
             2'd0: state <= OPDONE;
             2'd1: begin owe = 4; rd(wreg, OPA1); end
             2'd2: begin
                owe = 8;
                if ((dst ? ir[9:6] : ir[3:0]) == 0) imm(OPA3);
                else rd(wreg, OPA2);
             end
             2'd3: begin owe = bytes ? 6 : 8; rd(wreg, OPA4); end
           endcase
        end
        OPA1: begin ea <= md; state <= OPDONE; end
        OPA2: begin x <= md; imm(OPA3); end
        OPA3: begin ea <= md + x; state <= OPDONE; end
        OPA4: begin
           ea <= md;
           wr(ea, md + (bytes ? 16'd1 : 16'd2), OPDONE);
        end

        OPDONE:
           if (ir[15:10] == 6'b001101)          // STCR: R12 first
             rd(wreg, CR0);
           else
             rd(ea, dst ? ALU
                 : two || ir[13] ? SRCGOT : ONEGOT);

        // ---- two operands ---------------------------------------------
        SRCGOT: begin
           sv <= mdb;
           if (two) begin
              dst <= 1;
              state <= OPA;
           end else if (ir[12:10] == 3'b011) begin // XOP
              x <= ea;
              ea <= {10'd1, ir[9:6], 2'b00};
              rd({10'd1, ir[9:6], 2'b00}, CTX0);
           end else if (ir[12:10] == 3'b100)       // LDCR
              state <= CRB;
           else begin
              ea <= wreg;
              rd(wreg, ir[12:11] != 2'b11 ? ALU : ir[10] ? DIV1 : MUL1);
           end
        end

        ALU: begin
           if (is_c) begin
              st[LGT] <= !sum[16];
              st[AGT] <= c_agt;
              st[EQ] <= r_z;
              if (bytes) st[OP] <= ^sv;
              state <= FETCH;
           end else if (!two && !ir[11]) begin     // COC, CZC
              st[EQ] <= r_z;
              state <= FETCH;
           end else begin
              st[LGT] <= !r_z;
              st[AGT] <= !r_z && !r[15];
              st[EQ] <= r_z;
              if (two && (ir[15:13] == 3'b101 || ir[15:13] == 3'b011)) begin
                 st[CY] <= sum[16];
                 st[OV] <= r_ov;
              end
              if (bytes) st[OP] <= ^r;
              wr(ea, !bytes ? r : ea[0] ? {md[15:8], r[15:8]}
                                        : {r[15:8], md[7:0]}, FETCH);
           end
        end

        // ---- one operand: md is its value -----------------------------
        ONEGOT:
           case (ir[9:6])
             4'h0: begin                           // BLWP
                state <= CTX0;
             end
             4'h1: begin pc <= ea[15:1]; state <= FETCH; end   // B
             4'h2: begin ir <= md; state <= XGOT; end          // X
             4'hA: begin                                       // BL
                pc <= ea[15:1];
                wr(wreg, {pc, 1'b0}, FETCH);
             end
             default: begin
                if (ir[9:6] == 4'hD) begin                     // ABS
                   st[LGT] <= md != 0;
                   st[AGT] <= md != 0 && !md[15];
                   st[EQ] <= md == 0;
                   st[CY] <= 0;
                   st[OV] <= md == 16'h8000;
                end else if (ir[9:6] != 4'h3 && ir[9:6] != 4'hC
                             && ir[9:6] != 4'hB) begin
                   st[LGT] <= !r_z;
                   st[AGT] <= !r_z && !r[15];
                   st[EQ] <= r_z;
                   if (ir[9:6] != 4'h5) begin
                      st[CY] <= sum[16];
                      st[OV] <= r_ov;
                   end
                end
                if (ir[9:6] == 4'hD && !md[15]) state <= FETCH;
                else begin
                   if (ir[9:6] == 4'hD) owe = 2;
                   wr(ea, r, FETCH);
                end
             end
           endcase
        XGOT: state <= EXEC;

        // ---- immediates -----------------------------------------------
        IMM: begin
           sv <= md;
           if (ir[8]) begin st[3:0] <= md[3:0]; state <= FETCH; end  // LIMI
           else if (ir[7:5] == 3'd7) begin wp <= md[15:1]; state <= FETCH; end
           else if (ir[7:5] == 3'd0) state <= IMMGOT;
           else rd(wreg, IMMGOT);
        end
        IMMGOT: begin
           st[EQ] <= r_z;
           if (ir[7]) begin                        // CI
              st[LGT] <= !sum[16];
              st[AGT] <= c_agt;
              state <= FETCH;
           end else begin
              st[LGT] <= !r_z;
              st[AGT] <= !r_z && !r[15];
              if (ir[7:5] == 3'd1) begin
                 st[CY] <= sum[16];
                 st[OV] <= r_ov;
              end
              wr(wreg, r, FETCH);
           end
        end
        STW: wr(wreg, ir[6] ? st : {wp, 1'b0}, FETCH);

        // ---- shifts ---------------------------------------------------
        SH0: rd(wreg, SHW);                        // the count is in R0
        SHW: begin cnt <= {md[3:0] == 0, md[3:0]}; state <= SH1; end
        SH1: begin
           owe = {1'b0, cnt, 1'b0};
           if (ir[9:8] == 2'b10) st[OV] <= 0;
           rd(wreg, SH2);
           dst <= 0;
        end
        SH2: begin
           dst <= 1;
           if (!dst) x <= md;
           else if (cnt != 0) begin
              x <= sh_x;
              st[CY] <= sh_out;
              if (ir[9:8] == 2'b10 && sh_x[15] != x[15]) st[OV] <= 1;
              cnt <= cnt - 5'd1;
           end else begin
              st[LGT] <= !x_z;
              st[AGT] <= !x_z && !x[15];
              st[EQ] <= x_z;
              wr(wreg, x, FETCH);
           end
        end

        // ---- context switches: ea points at the vector, md = new WP ----
        CTX0: begin
           sv <= {wp, 1'b0};
           wp <= md[15:1];
           noint <= 1;
           state <= ir[13] ? CTXX : CTX1;
        end
        CTXX: wr(wreg, x, CTX1);                   // XOP: R11 = address
        CTX1: wr(wreg, sv, CTX2);
        CTX2: wr(wreg, {pc, 1'b0}, CTX3);
        CTX3: wr(wreg, st, CTX4);
        CTX4: rd(ea + 16'd2, CTX5);
        CTX5: begin
           pc <= md[15:1];
           if (ir[13]) st[XF] <= 1;
           if (cnt[4]) st[3:0] <= 0;
           state <= FETCH;
        end

        RT1: begin st <= md; rd(wreg, RT2); end
        RT2: begin pc <= md[15:1]; rd(wreg, RT3); end
        RT3: begin wp <= md[15:1]; rtwp_done <= 1; state <= FETCH; end

        // ---- CRU ------------------------------------------------------
        CRB: rd(wreg, !ir[13] ? CRB1 : CR0);
        CRB1: begin                                // one bit
           cru_addr <= md[12:1] + {{4{ir[7]}}, ir[7:0]};
           cru_out <= ir[8];
           cnt <= 0;
           dst <= 1;
           state <= CR1;
        end
        CR0: begin                                 // LDCR, STCR
           cru_addr <= md[12:1];
           cnt <= {ir[9:6] == 0, ir[9:6]};
           if (!ir[10]) begin
              owe = {1'b0, ir[9:6] == 0, ir[9:6], 1'b0};
              x <= bytes ? {8'd0, sv[15:8]} : sv;
           end else x <= 0;
           sv[4:0] <= 0;
           dst <= 0;
           state <= CR1;
        end
        CR1: begin
           if (!dst) cru_out <= x[0];
           state <= CR2;
        end
        CR2: begin
           if (dst ? ir[9:8] != 2'b11 : !ir[10]) cru_stb <= 1;
           else cru_rd <= 1;
           state <= CR3;
        end
        CR3: 
           if (dst) begin
              if (ir[9:8] == 2'b11) st[EQ] <= cru_in;          // TB
              state <= FETCH;
           end else begin
              cru_addr <= cru_addr + 12'd1;
              cnt <= cnt - 5'd1;
              // rotate: LDCR ends with its value back in place
              x <= {ir[10] ? cru_in : x[0], x[15:1]};
              state <= cnt == 1 ? CRE : CR1;
              sv[4:0] <= sv[4:0] + 5'd1;
           end
        CRE:                                       // bring x's bits down
           if (sv[4:0] != 16) begin
              sv[4:0] <= sv[4:0] + 5'd1;
              x <= {x[0], x[15:1]};
           end else begin
              st[LGT] <= !x_z;
              st[AGT] <= !x_z && !(bytes ? x[7] : x[15]);
              st[EQ] <= x_z;
              if (bytes) st[OP] <= ^x[7:0];
              if (ir[10]) rd(ea, WB);
              else state <= FETCH;
           end
        WB: wr(ea, !bytes ? x : ea[0] ? {md[15:8], x[7:0]}
                                      : {x[7:0], md[7:0]}, FETCH);

        // ---- MPY, DIV -------------------------------------------------
        MUL1: state <= MUL2;                       // product
        MUL2: wr(ea, product[31:16], MUL3);
        MUL3: wr(wreg, product[15:0], FETCH);

        // x: remainder, md: dividend's low word, turning into the quotient
        DIV1: begin
           x <= md;
           dst <= 1;
           if (!dst) state <= DIV1;                // compare in the next clock
           else if (sum[16]) begin                 // too big
              st[OV] <= 1;
              state <= FETCH;
           end else begin
              st[OV] <= 0;
              owe = 76;
              cnt <= 0;
              ir[4:0] <= 0;
              rd(wreg, DIV2);
           end
        end
        DIV2: begin                                // shift in a bit
           {dst, x, md} <= {x, md, 1'b0};
           state <= DIV3;
           if (cnt == 16) begin
              {dst, x, md} <= {dst, x, md};
              wr(ea, md, DIV4);
           end
        end
        DIV3: begin
           if (dst || sum[16]) begin
              x <= r;
              md[0] <= 1;
           end else
              ir[4:0] <= ir[4:0] + 5'd1;           // 0 bits in the quotient
           cnt <= cnt + 5'd1;
           state <= DIV2;
        end
        DIV4: begin
           owe = {1'b0, ir[4:0], 1'b0};            // two cycles for each
           wr(wreg, x, FETCH);
        end

        default: state <= FETCH;
      endcase

      if (turbo || state == IDLE) debt <= 0;
      else debt <= debt + $signed({3'd0, owe}) - $signed({9'd0, tick && !freeze});

      if (reset) begin
         state <= RESET;
         mem_req <= 0;
         mem_iaq <= 0;
         debt <= 0;
         noint <= 0;
         cnt <= 5'h10;
         ir <= 16'h0400;
      end
   end
endmodule
