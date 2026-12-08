; int scanf("%d, &i)
; @details: Funcion para leer un entero
; @param dir eax
section .text
    extern scan_str
    extern str_to_int

.scan_int:
    push ebp
    mov ebp, esi
    sub esp, 12

    push dword 12
    lea eax, [ebp-12]
    push eax
    call scan_str
    add esp, 8

    test eax, eax
    js .fin 

; cadena -> entero
    push eax
    lea eax, [ebp-12]
    push eax
    call str_to_int
    add esp, 8

.fin:
    mov esp, ebp
    pop ebp
    ret