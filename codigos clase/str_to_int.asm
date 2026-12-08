section .data
    num dd 0
    i dd 0
    signo db 1
    msg db "Ingresa un numero", 10
    len equ $-msg

section .bss
    numstr resb 12

section .text:
    global str_to_int

.str_to_int:
    mov eax, 4
    mov ebx, 1
    mov ecx, msg
    mov edx, len
    int 0x80

    mov eax, 3
    mov ebx, 0
    mov ecx, numstr
    mov edx, 12
    int 0x80
    
    ; AÑADIDO
    test eax, eax
    jle .fin
    mov edx, eax

    cmp byte [numstr], '-'
    jne .sin_signo

    neg byte [signo]
    inc dword [i]


.sin_signo:
    mov dword[num], 0
    mov ebx, numstr
    mov esi, [i]

.ciclo:
    cmp esi, edx
    jge .fin

    cmp [ebx+esi], 10
    je .fin
    
; AÑADIDO, NO COMPILABA Y MARCABA ERRORES. COMPLETADO
    movzx eax, byte [ebx+esi] ; CORRECCIÓN: leer y extender carácter

    cmp al, '0'             ; FALTABA: verificar dígito
    jb .fin
    cmp al, '9'
    ja .fin

    sub al, '0'
    imul ecx, [num], 10

    add ecx, eax            ; FALTABA: sumar el dígito
    mov [num], ecx          ; FALTABA: guardar resultado
    inc esi                 ; FALTABA: incrementar índice
    jmp .ciclo               ; FALTABA: repetir ciclo

.fin:
    mov eax, [num]          ; FALTABA: recuperar resultado
    movsx ecx, byte [signo]
    imul eax, ecx           ; FALTABA: aplicar signo

    mov ebx, eax
    mov eax, 1              ; FALTABA: terminar programa
    int 0x80