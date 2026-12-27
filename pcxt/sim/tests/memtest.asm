; MEMTEST.COM - all of DOS's memory (640K with the page file) for the Phoenix
; PC/XT: fills it with a pattern of its own for every 4K page, checks it in
; order, then takes pages at random (check, new pattern), single words at
; random, and writes and reads a file with buffers anywhere in it.
; MEMTEST n = n rounds (1-9, else 3).
; nasm -f bin memtest.asm -o memtest.com
        org     100h
        cpu     186
start:
        mov     sp, 1ffeh
        cld
        mov     al, [81h]
        cmp     byte [80h], 2
        jb      noarg
        mov     al, [82h]
        sub     al, '1'
        cmp     al, 9
        jae     noarg
        inc     al
        mov     [rounds], al
noarg:
        mov     dx, m_title
        call    pstr
        int     12h
        call    pdec
        mov     dx, m_k
        call    pstr
        ; pages: from 8K after our start to the top
        mov     ax, cs
        add     ax, 200h + 0ffh
        mov     al, 0
        xchg    al, ah
        mov     [first], ax
        mov     ax, [2]
        mov     al, ah
        mov     ah, 0
        mov     [last], ax              ; one past it
        sub     ax, [first]
        mov     [pages], ax
        shl     ax, 2
        call    pdec
        mov     dx, m_test
        call    pstr
        push    0
        pop     es
        mov     ax, [es:46ch]
        mov     [t0], ax

round:
        mov     dx, m_round
        call    pstr
        mov     al, [rounds]
        mov     ah, 0
        call    pdec
        mov     dx, m_fill
        call    pstr
        mov     bx, [first]
fill:
        inc     byte [gen + bx]
        call    wpage
        inc     bx
        cmp     bx, [last]
        jb      fill
        mov     dx, m_check
        call    pstr
        call    checkall
        mov     dx, m_rand
        call    pstr
        mov     cx, 100
rnd:
        call    rpage
        call    cpage
        inc     byte [gen + bx]
        call    wpage
        loop    rnd
        ; single words anywhere
        mov     dx, m_words
        call    pstr
        mov     cx, 300
words:
        call    rpage
        call    random
        and     ax, 0ffeh
        mov     di, ax
        call    pat
        mov     es, dx
        mov     ax, di
        shr     ax, 1
        mul     word [mulw]
        add     ax, bp
        cmp     ax, [es:di]
        je      words1
        call    bad
words1:
        not     word [es:di]            ; change it, and back
        not     word [es:di]
        loop    words
        ; a file
        mov     dx, m_file
        call    pstr
        mov     cx, 4
files:
        push    cx
        call    onefile
        pop     cx
        loop    files
        mov     dx, m_check
        call    pstr
        call    checkall
        dec     byte [rounds]
        jnz     round

        mov     dx, m_done
        call    pstr
        mov     ax, [errors]
        call    pdec
        mov     dx, m_errs
        call    pstr
        push    0
        pop     es
        mov     ax, [es:46ch]
        sub     ax, [t0]
        xor     dx, dx
        mov     cx, 18
        div     cx
        call    pdec
        mov     dx, m_secs
        call    pstr
        mov     dx, fname
        mov     ah, 41h
        int     21h
        mov     ax, 4c00h
        int     21h

; write 28K from random pages (at an odd address) to a file, read it to others
onefile:
        call    random
        xor     dx, dx
        mov     cx, [pages]
        sub     cx, 8
        div     cx
        add     dx, [first]
        mov     [src], dx
of1:
        call    random
        xor     dx, dx
        mov     cx, [pages]
        sub     cx, 8
        div     cx
        add     dx, [first]
        mov     ax, dx
        sub     ax, [src]
        jns     of2
        neg     ax
of2:
        cmp     ax, 8
        jb      of1
        mov     [dst], dx
        mov     ah, 3ch
        xor     cx, cx
        mov     dx, fname
        int     21h
        jc      ferr
        mov     bx, ax
        push    ds
        mov     dx, [src]
        mov     dh, dl
        mov     dl, 0
        mov     ds, dx
        mov     dx, 1
        mov     cx, 7000h
        mov     ah, 40h
        int     21h
        pop     ds
        jc      ferr
        mov     ah, 3eh
        int     21h
        mov     ax, 3d00h
        mov     dx, fname
        int     21h
        jc      ferr
        mov     bx, ax
        push    ds
        mov     dx, [dst]
        mov     dh, dl
        mov     dl, 0
        mov     ds, dx
        mov     dx, 1
        mov     cx, 7000h
        mov     ah, 3fh
        int     21h
        pop     ds
        jc      ferr
        cmp     ax, 7000h
        jne     ferr
        mov     ah, 3eh
        int     21h
        ; the same?
        push    ds
        mov     ax, [dst]
        mov     ah, al
        mov     al, 0
        mov     es, ax
        mov     ax, [src]
        mov     ah, al
        mov     al, 0
        mov     ds, ax
        mov     si, 1
        mov     di, 1
        mov     cx, 7000h
        repe    cmpsb
        pop     ds
        je      of3
        call    bad
        mov     dx, m_filebad
        call    pstr
of3:
        ; the destination's pages have their patterns again
        mov     bx, [dst]
        mov     cx, 8
of4:
        call    wpage
        inc     bx
        loop    of4
        ret
ferr:
        call    bad
        mov     dx, m_ferr
        jmp     pstr

checkall:
        mov     bx, [first]
ca1:
        call    cpage
        inc     bx
        cmp     bx, [last]
        jb      ca1
        ret

; BX = page -> BP = its first word, DX = segment
pat:
        mov     ah, bl
        mov     al, [gen + bx]
        mov     bp, ax
        mov     dh, bl
        mov     dl, 0
        ret

; write page BX
wpage:
        push    cx
        call    pat
        mov     es, dx
        xor     di, di
        mov     ax, bp
        mov     cx, 2048
wp1:
        stosw
        add     ax, [mulw]
        loop    wp1
        pop     cx
        ret

; check page BX
cpage:
        push    cx
        call    pat
        mov     es, dx
        xor     di, di
        mov     ax, bp
        mov     cx, 2048
cp1:
        scasw
        jne     cp2
        add     ax, [mulw]
        loop    cp1
        pop     cx
        ret
cp2:
        pop     cx
        call    bad
        ret

; an error in page BX: the first eight are shown
bad:
        pusha
        inc     word [errors]
        cmp     word [errors], 8
        ja      bad1
        mov     dx, m_bad
        call    pstr
        mov     ax, bx
        shl     ax, 2
        call    pdec
        mov     dx, m_k
        call    pstr
bad1:
        popa
        ret

; BX = a random page
rpage:
        call    random
        xor     dx, dx
        div     word [pages]
        mov     bx, dx
        add     bx, [first]
        ret
random:
        mov     ax, [seed]
        shr     ax, 1
        jnc     random1
        xor     ax, 0b400h
random1:
        mov     [seed], ax
        ret

pstr:
        mov     ah, 9
        int     21h
        ret
; print AX
pdec:
        pusha
        mov     cx, 0
pd1:
        xor     dx, dx
        mov     bx, 10
        div     bx
        push    dx
        inc     cx
        test    ax, ax
        jnz     pd1
pd2:
        pop     dx
        add     dl, '0'
        mov     ah, 2
        int     21h
        loop    pd2
        popa
        ret

seed    dw      0ace1h
mulw    dw      1357h
rounds  db      3
errors  dw      0
m_title db      'Memory test: INT 12h says $'
m_k     db      'K $'
m_test  db      'K are tested', 13, 10, '$'
m_round db      'Round $'
m_fill  db      ': fill$'
m_check db      ', check$'
m_rand  db      ', pages$'
m_words db      ', words$'
m_file  db      ', files$'
m_bad   db      ' BAD at $'
m_filebad db    ' (file)$'
m_ferr  db      ' FILE ERROR$'
m_done  db      13, 10, 'Done: $'
m_errs  db      ' errors, $'
m_secs  db      ' seconds', 13, 10, '$'
fname   db      'MEMTEST.TMP', 0
        section .bss
first   resw    1
last    resw    1
pages   resw    1
src     resw    1
dst     resw    1
t0      resw    1
gen     resb    256
