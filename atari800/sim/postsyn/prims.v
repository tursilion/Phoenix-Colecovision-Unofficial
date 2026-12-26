// Plain models of the Xilinx primitives that XST uses, for Verilator (functions only, no delays)

module LUT1 #(parameter [1:0] INIT=0)(output O, input I0); assign O = INIT[{I0}]; endmodule
module LUT2 #(parameter [3:0] INIT=0)(output O, input I0,I1); assign O = INIT[{I1,I0}]; endmodule
module LUT3 #(parameter [7:0] INIT=0)(output O, input I0,I1,I2); assign O = INIT[{I2,I1,I0}]; endmodule
module LUT4 #(parameter [15:0] INIT=0)(output O, input I0,I1,I2,I3); assign O = INIT[{I3,I2,I1,I0}]; endmodule
module LUT5 #(parameter [31:0] INIT=0)(output O, input I0,I1,I2,I3,I4); assign O = INIT[{I4,I3,I2,I1,I0}]; endmodule
module LUT6 #(parameter [63:0] INIT=0)(output O, input I0,I1,I2,I3,I4,I5); assign O = INIT[{I5,I4,I3,I2,I1,I0}]; endmodule
module INV(output O,input I); assign O=~I; endmodule
module GND(output G); assign G=0; endmodule
module VCC(output P); assign P=1; endmodule
module MUXCY(output O,input CI,DI,S); assign O=S?CI:DI; endmodule
module XORCY(output O,input CI,LI); assign O=CI^LI; endmodule
module MUXF7(output O,input I0,I1,S); assign O=S?I1:I0; endmodule
module MUXF8(output O,input I0,I1,S); assign O=S?I1:I0; endmodule
module FD #(parameter INIT=1'b0)(output reg Q, input C,D); initial Q=INIT; always @(posedge C) Q<=D; endmodule
module FDE #(parameter INIT=1'b0)(output reg Q, input C,CE,D); initial Q=INIT; always @(posedge C) if(CE)Q<=D; endmodule
module FDR #(parameter INIT=1'b0)(output reg Q, input C,D,R); initial Q=INIT; always @(posedge C) if(R)Q<=0;else Q<=D; endmodule
module FDS #(parameter INIT=1'b1)(output reg Q, input C,D,S); initial Q=INIT; always @(posedge C) if(S)Q<=1;else Q<=D; endmodule
module FDRE #(parameter INIT=1'b0)(output reg Q, input C,CE,D,R); initial Q=INIT; always @(posedge C) if(R)Q<=0;else if(CE)Q<=D; endmodule
module FDSE #(parameter INIT=1'b1)(output reg Q, input C,CE,D,S); initial Q=INIT; always @(posedge C) if(S)Q<=1;else if(CE)Q<=D; endmodule
module FDC #(parameter INIT=1'b0)(output reg Q, input C,CLR,D); initial Q=INIT; always @(posedge C or posedge CLR) if(CLR)Q<=0;else Q<=D; endmodule
module FDCE #(parameter INIT=1'b0)(output reg Q, input C,CE,CLR,D); initial Q=INIT; always @(posedge C or posedge CLR) if(CLR)Q<=0;else if(CE)Q<=D; endmodule
module FDP #(parameter INIT=1'b1)(output reg Q, input C,D,PRE); initial Q=INIT; always @(posedge C or posedge PRE) if(PRE)Q<=1;else Q<=D; endmodule
module FDPE #(parameter INIT=1'b1)(output reg Q, input C,CE,D,PRE); initial Q=INIT; always @(posedge C or posedge PRE) if(PRE)Q<=1;else if(CE)Q<=D; endmodule
module SRLC16E #(parameter [15:0] INIT=0)(output Q,Q15,input A0,A1,A2,A3,CE,CLK,D); reg [15:0] s; initial s=INIT; always @(posedge CLK) if(CE) s<={s[14:0],D}; assign Q=s[{A3,A2,A1,A0}]; assign Q15=s[15]; endmodule
module RAMB16BWER #(parameter DATA_WIDTH_A=0,DATA_WIDTH_B=0,WRITE_MODE_A="WRITE_FIRST",WRITE_MODE_B="WRITE_FIRST",DOA_REG=0,DOB_REG=0,INIT_A=0,INIT_B=0,SRVAL_A=0,SRVAL_B=0,EN_RSTRAM_A="x",EN_RSTRAM_B="x",RST_PRIORITY_A="x",RST_PRIORITY_B="x",RSTTYPE="x",INIT_FILE="x",SIM_COLLISION_CHECK="x",SIM_DEVICE="x",RAM_MODE="x",INIT_00=256'h0,INIT_01=256'h0,INIT_02=256'h0,INIT_03=256'h0,INIT_04=256'h0,INIT_05=256'h0,INIT_06=256'h0,INIT_07=256'h0,INIT_08=256'h0,INIT_09=256'h0,INIT_0A=256'h0,INIT_0B=256'h0,INIT_0C=256'h0,INIT_0D=256'h0,INIT_0E=256'h0,INIT_0F=256'h0,INIT_10=256'h0,INIT_11=256'h0,INIT_12=256'h0,INIT_13=256'h0,INIT_14=256'h0,INIT_15=256'h0,INIT_16=256'h0,INIT_17=256'h0,INIT_18=256'h0,INIT_19=256'h0,INIT_1A=256'h0,INIT_1B=256'h0,INIT_1C=256'h0,INIT_1D=256'h0,INIT_1E=256'h0,INIT_1F=256'h0,INIT_20=256'h0,INIT_21=256'h0,INIT_22=256'h0,INIT_23=256'h0,INIT_24=256'h0,INIT_25=256'h0,INIT_26=256'h0,INIT_27=256'h0,INIT_28=256'h0,INIT_29=256'h0,INIT_2A=256'h0,INIT_2B=256'h0,INIT_2C=256'h0,INIT_2D=256'h0,INIT_2E=256'h0,INIT_2F=256'h0,INIT_30=256'h0,INIT_31=256'h0,INIT_32=256'h0,INIT_33=256'h0,INIT_34=256'h0,INIT_35=256'h0,INIT_36=256'h0,INIT_37=256'h0,INIT_38=256'h0,INIT_39=256'h0,INIT_3A=256'h0,INIT_3B=256'h0,INIT_3C=256'h0,INIT_3D=256'h0,INIT_3E=256'h0,INIT_3F=256'h0,INITP_00=256'h0,INITP_01=256'h0,INITP_02=256'h0,INITP_03=256'h0,INITP_04=256'h0,INITP_05=256'h0,INITP_06=256'h0,INITP_07=256'h0)
 (input REGCEA,CLKA,ENB,RSTB,CLKB,REGCEB,RSTA,ENA,input [31:0] DIA,DIB,input [3:0] DIPA,DIPB,WEA,WEB,input [13:0] ADDRA,ADDRB,output reg [31:0] DOA,DOB,output reg [3:0] DOPA,DOPB);
  reg [16383:0] mem /*verilator public_flat_rd*/; reg [2047:0] par; integer iA,jA,iB,jB;
  initial begin mem={INIT_3F,INIT_3E,INIT_3D,INIT_3C,INIT_3B,INIT_3A,INIT_39,INIT_38,INIT_37,INIT_36,INIT_35,INIT_34,INIT_33,INIT_32,INIT_31,INIT_30,INIT_2F,INIT_2E,INIT_2D,INIT_2C,INIT_2B,INIT_2A,INIT_29,INIT_28,INIT_27,INIT_26,INIT_25,INIT_24,INIT_23,INIT_22,INIT_21,INIT_20,INIT_1F,INIT_1E,INIT_1D,INIT_1C,INIT_1B,INIT_1A,INIT_19,INIT_18,INIT_17,INIT_16,INIT_15,INIT_14,INIT_13,INIT_12,INIT_11,INIT_10,INIT_0F,INIT_0E,INIT_0D,INIT_0C,INIT_0B,INIT_0A,INIT_09,INIT_08,INIT_07,INIT_06,INIT_05,INIT_04,INIT_03,INIT_02,INIT_01,INIT_00}; par={INITP_07,INITP_06,INITP_05,INITP_04,INITP_03,INITP_02,INITP_01,INITP_00}; DOA=0;DOB=0;DOPA=0;DOPB=0; end
  generate if (DATA_WIDTH_A==1||DATA_WIDTH_A==2||DATA_WIDTH_A==4) begin : gAn
    always @(posedge CLKA) if (ENA) begin
      if (WEA[0]) for (iA=0;iA<DATA_WIDTH_A;iA=iA+1) mem[{ADDRA[13:$clog2(DATA_WIDTH_A+(DATA_WIDTH_A==0))]}*DATA_WIDTH_A+iA] <= DIA[iA];
      for (jA=0;jA<DATA_WIDTH_A;jA=jA+1) DOA[jA] <= (WEA[0] && WRITE_MODE_A=="WRITE_FIRST") ? DIA[jA] : mem[(ADDRA>>$clog2(DATA_WIDTH_A+(DATA_WIDTH_A==0)))*DATA_WIDTH_A+jA];
      if (RSTA) DOA <= 0;
    end
  end else if (DATA_WIDTH_A>=9) begin : gAb
    localparam B=DATA_WIDTH_A/9; localparam S=(B==1)?3:(B==2)?4:5;
    always @(posedge CLKA) if (ENA) begin
      for (iA=0;iA<B;iA=iA+1) begin
        if (WEA[iA]) begin mem[((ADDRA>>S)*B+iA)*8 +: 8] <= DIA[iA*8 +: 8]; par[(ADDRA>>S)*B+iA] <= DIPA[iA]; end
        DOA[iA*8 +: 8] <= (WEA[iA] && WRITE_MODE_A=="WRITE_FIRST") ? DIA[iA*8 +: 8] : mem[((ADDRA>>S)*B+iA)*8 +: 8];
        DOPA[iA] <= (WEA[iA] && WRITE_MODE_A=="WRITE_FIRST") ? DIPA[iA] : par[(ADDRA>>S)*B+iA];
      end
      if (RSTA) begin DOA <= 0; DOPA <= 0; end
    end
  end endgenerate
  generate if (DATA_WIDTH_B==1||DATA_WIDTH_B==2||DATA_WIDTH_B==4) begin : gBn
    always @(posedge CLKB) if (ENB) begin
      if (WEB[0]) for (iB=0;iB<DATA_WIDTH_B;iB=iB+1) mem[{ADDRB[13:$clog2(DATA_WIDTH_B+(DATA_WIDTH_B==0))]}*DATA_WIDTH_B+iB] <= DIB[iB];
      for (jB=0;jB<DATA_WIDTH_B;jB=jB+1) DOB[jB] <= (WEB[0] && WRITE_MODE_B=="WRITE_FIRST") ? DIB[jB] : mem[(ADDRB>>$clog2(DATA_WIDTH_B+(DATA_WIDTH_B==0)))*DATA_WIDTH_B+jB];
      if (RSTB) DOB <= 0;
    end
  end else if (DATA_WIDTH_B>=9) begin : gBb
    localparam B=DATA_WIDTH_B/9; localparam S=(B==1)?3:(B==2)?4:5;
    always @(posedge CLKB) if (ENB) begin
      for (iB=0;iB<B;iB=iB+1) begin
        if (WEB[iB]) begin mem[((ADDRB>>S)*B+iB)*8 +: 8] <= DIB[iB*8 +: 8]; par[(ADDRB>>S)*B+iB] <= DIPB[iB]; end
        DOB[iB*8 +: 8] <= (WEB[iB] && WRITE_MODE_B=="WRITE_FIRST") ? DIB[iB*8 +: 8] : mem[((ADDRB>>S)*B+iB)*8 +: 8];
        DOPB[iB] <= (WEB[iB] && WRITE_MODE_B=="WRITE_FIRST") ? DIPB[iB] : par[(ADDRB>>S)*B+iB];
      end
      if (RSTB) begin DOB <= 0; DOPB <= 0; end
    end
  end endgenerate
endmodule
module RAMB8BWER #(parameter DATA_WIDTH_A=0,DATA_WIDTH_B=0,WRITE_MODE_A="WRITE_FIRST",WRITE_MODE_B="WRITE_FIRST",DOA_REG=0,DOB_REG=0,INIT_A=0,INIT_B=0,SRVAL_A=0,SRVAL_B=0,EN_RSTRAM_A="x",EN_RSTRAM_B="x",RST_PRIORITY_A="x",RST_PRIORITY_B="x",RSTTYPE="x",INIT_FILE="x",SIM_COLLISION_CHECK="x",SIM_DEVICE="x",RAM_MODE="x",INIT_00=256'h0,INIT_01=256'h0,INIT_02=256'h0,INIT_03=256'h0,INIT_04=256'h0,INIT_05=256'h0,INIT_06=256'h0,INIT_07=256'h0,INIT_08=256'h0,INIT_09=256'h0,INIT_0A=256'h0,INIT_0B=256'h0,INIT_0C=256'h0,INIT_0D=256'h0,INIT_0E=256'h0,INIT_0F=256'h0,INIT_10=256'h0,INIT_11=256'h0,INIT_12=256'h0,INIT_13=256'h0,INIT_14=256'h0,INIT_15=256'h0,INIT_16=256'h0,INIT_17=256'h0,INIT_18=256'h0,INIT_19=256'h0,INIT_1A=256'h0,INIT_1B=256'h0,INIT_1C=256'h0,INIT_1D=256'h0,INIT_1E=256'h0,INIT_1F=256'h0,INITP_00=256'h0,INITP_01=256'h0,INITP_02=256'h0,INITP_03=256'h0)
 (input RSTBRST,ENBRDEN,REGCEA,ENAWREN,CLKAWRCLK,CLKBRDCLK,REGCEBREGCE,RSTA,input [1:0] WEAWEL,WEBWEU,DIPADIP,DIPBDIP,input [15:0] DIADI,DIBDI,input [12:0] ADDRAWRADDR,ADDRBRDADDR,output reg [15:0] DOADO,DOBDO,output reg [1:0] DOPADOP,DOPBDOP);
  reg [8191:0] mem; reg [1023:0] par; integer iA,jA,iB,jB;
  initial begin mem={INIT_1F,INIT_1E,INIT_1D,INIT_1C,INIT_1B,INIT_1A,INIT_19,INIT_18,INIT_17,INIT_16,INIT_15,INIT_14,INIT_13,INIT_12,INIT_11,INIT_10,INIT_0F,INIT_0E,INIT_0D,INIT_0C,INIT_0B,INIT_0A,INIT_09,INIT_08,INIT_07,INIT_06,INIT_05,INIT_04,INIT_03,INIT_02,INIT_01,INIT_00}; par={INITP_03,INITP_02,INITP_01,INITP_00}; DOADO=0;DOBDO=0;DOPADOP=0;DOPBDOP=0; end
  generate if (DATA_WIDTH_A==1||DATA_WIDTH_A==2||DATA_WIDTH_A==4) begin : gAn
    always @(posedge CLKAWRCLK) if (ENAWREN) begin
      if (WEAWEL[0]) for (iA=0;iA<DATA_WIDTH_A;iA=iA+1) mem[{ADDRAWRADDR[12:$clog2(DATA_WIDTH_A+(DATA_WIDTH_A==0))]}*DATA_WIDTH_A+iA] <= DIADI[iA];
      for (jA=0;jA<DATA_WIDTH_A;jA=jA+1) DOADO[jA] <= (WEAWEL[0] && WRITE_MODE_A=="WRITE_FIRST") ? DIADI[jA] : mem[(ADDRAWRADDR>>$clog2(DATA_WIDTH_A+(DATA_WIDTH_A==0)))*DATA_WIDTH_A+jA];
      if (RSTA) DOADO <= 0;
    end
  end else if (DATA_WIDTH_A>=9) begin : gAb
    localparam B=DATA_WIDTH_A/9; localparam S=(B==1)?3:(B==2)?4:5;
    always @(posedge CLKAWRCLK) if (ENAWREN) begin
      for (iA=0;iA<B;iA=iA+1) begin
        if (WEAWEL[iA]) begin mem[((ADDRAWRADDR>>S)*B+iA)*8 +: 8] <= DIADI[iA*8 +: 8]; par[(ADDRAWRADDR>>S)*B+iA] <= DIPADIP[iA]; end
        DOADO[iA*8 +: 8] <= (WEAWEL[iA] && WRITE_MODE_A=="WRITE_FIRST") ? DIADI[iA*8 +: 8] : mem[((ADDRAWRADDR>>S)*B+iA)*8 +: 8];
        DOPADOP[iA] <= (WEAWEL[iA] && WRITE_MODE_A=="WRITE_FIRST") ? DIPADIP[iA] : par[(ADDRAWRADDR>>S)*B+iA];
      end
      if (RSTA) begin DOADO <= 0; DOPADOP <= 0; end
    end
  end endgenerate
  generate if (DATA_WIDTH_B==1||DATA_WIDTH_B==2||DATA_WIDTH_B==4) begin : gBn
    always @(posedge CLKBRDCLK) if (ENBRDEN) begin
      if (WEBWEU[0]) for (iB=0;iB<DATA_WIDTH_B;iB=iB+1) mem[{ADDRBRDADDR[12:$clog2(DATA_WIDTH_B+(DATA_WIDTH_B==0))]}*DATA_WIDTH_B+iB] <= DIBDI[iB];
      for (jB=0;jB<DATA_WIDTH_B;jB=jB+1) DOBDO[jB] <= (WEBWEU[0] && WRITE_MODE_B=="WRITE_FIRST") ? DIBDI[jB] : mem[(ADDRBRDADDR>>$clog2(DATA_WIDTH_B+(DATA_WIDTH_B==0)))*DATA_WIDTH_B+jB];
      if (RSTBRST) DOBDO <= 0;
    end
  end else if (DATA_WIDTH_B>=9) begin : gBb
    localparam B=DATA_WIDTH_B/9; localparam S=(B==1)?3:(B==2)?4:5;
    always @(posedge CLKBRDCLK) if (ENBRDEN) begin
      for (iB=0;iB<B;iB=iB+1) begin
        if (WEBWEU[iB]) begin mem[((ADDRBRDADDR>>S)*B+iB)*8 +: 8] <= DIBDI[iB*8 +: 8]; par[(ADDRBRDADDR>>S)*B+iB] <= DIPBDIP[iB]; end
        DOBDO[iB*8 +: 8] <= (WEBWEU[iB] && WRITE_MODE_B=="WRITE_FIRST") ? DIBDI[iB*8 +: 8] : mem[((ADDRBRDADDR>>S)*B+iB)*8 +: 8];
        DOPBDOP[iB] <= (WEBWEU[iB] && WRITE_MODE_B=="WRITE_FIRST") ? DIPBDIP[iB] : par[(ADDRBRDADDR>>S)*B+iB];
      end
      if (RSTBRST) begin DOBDO <= 0; DOPBDOP <= 0; end
    end
  end endgenerate
endmodule
