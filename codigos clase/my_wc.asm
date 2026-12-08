global _start

section .data

    msg_error1 db "Error, faltan argumentos", 10, 0
    msg_error1_l equ $-msg_error1-1

    msg_error2 db "No se pudo abrir el archivo", 10, 0
    msg_error2_l equ $-msg_error2-1

    msg_error3 db "Error al leer el archivo", 10, 0
    msg_error3_l equ $-msg_error3-1

    msg_lineas db "Lineas: ", 0
    msg_lineas_l equ $-msg_lineas-1

    msg_palabras db "Palabras: ", 0
    msg_palabras_l equ $-msg_palabras-1

    msg_bytes db "Bytes: ", 0
    msg_bytes_l equ $-msg_bytes-1

    salto db 10
    salto_l equ $-salto

section .text

_start:
    push ebp
    mov ebp, esp
    sub esp, 20

    ; Comprobar argumentos
    cmp dword [ebp+4], 2
    jl .error_1

    ; Abrir archivo
    mov eax, 5
    mov ebx, [ebp+12]
    mov ecx, 0
    int 0x80

    mov [ebp-4], eax
    test eax, eax
    js .error_apertura

    ; Inicializar contadores
    mov dword [ebp-12], 0
    mov dword [ebp-16], 0
    mov dword [ebp-20], 0

.ciclo_lectura:
    mov eax, 3
    mov ebx, [ebp-4]
    lea ecx, [ebp-8]
    mov edx, 1           ; CORRECCION: leer un byte
    int 0x80

    cmp eax, 0
    je .fin_lectura
    jl .error_lectura

    ; switch(c)
    cmp byte [ebp-8], 10
    je .caso_salto

    cmp byte [ebp-8], 32
    je .caso_separador

    cmp byte [ebp-8], 9
    je .caso_separador

    jmp .default_

.caso_salto:
    inc dword [ebp-12]
    inc dword [ebp-20]
    inc dword [ebp-16]
    jmp .ciclo_lectura

.caso_separador:
    inc dword [ebp-16]
    inc dword [ebp-20]
    jmp .ciclo_lectura

.default_:
    inc dword [ebp-20]
    jmp .ciclo_lectura

.fin_lectura:

    ; Cerrar archivo
    mov eax, 6
    mov ebx, [ebp-4]
    int 0x80

    ; Imprimir lineas
    push msg_lineas_l
    push msg_lineas
    call print_str
    add esp, 8

    push dword [ebp-12]
    call print_num
    add esp, 4

    push salto_l
    push salto
    call print_str
    add esp, 8

    ; Imprimir palabras
    push msg_palabras_l
    push msg_palabras
    call print_str
    add esp, 8

    push dword [ebp-16]
    call print_num
    add esp, 4

    push salto_l
    push salto
    call print_str
    add esp, 8

    ; Imprimir bytes
    push msg_bytes_l
    push msg_bytes
    call print_str
    add esp, 8

    push dword [ebp-20]
    call print_num
    add esp, 4

    push salto_l
    push salto
    call print_str
    add esp, 8

    mov ebx, 0
    jmp .salir

.error_1:
    push msg_error1_l
    push msg_error1
    call print_str
    add esp, 8

    mov ebx, 1
    jmp .salir

.error_apertura:
    push msg_error2_l
    push msg_error2
    call print_str
    add esp, 8

    mov ebx, 1
    jmp .salir

.error_lectura:
    mov eax, 6
    mov ebx, [ebp-4]
    int 0x80

    push msg_error3_l
    push msg_error3
    call print_str
    add esp, 8

    mov ebx, 1
    jmp .salir

.salir:
    mov esp, ebp
    pop ebp
    mov eax, 1
    int 0x80


; ==================================
; FUNCION PRINT_STR
; ==================================

print_str:
    push ebp
    mov ebp, esp

    mov eax, 4
    mov ebx, 1
    mov ecx, [ebp+8]
    mov edx, [ebp+12]
    int 0x80

    mov esp, ebp
    pop ebp
    ret


; ==================================
; FUNCION PRINT_NUM
; ==================================

print_num:
    push ebp
    mov ebp, esp

    push eax
    push ebx
    push ecx
    push edx
    push esi

    sub esp, 12

    mov eax, [ebp+8]
    mov ebx, 10
    lea esi, [esp+12]    ; CORRECCION: final del buffer
    mov ecx, esi

.convertir:
    xor edx, edx
    div ebx
    add dl, '0'

    dec ecx
    mov [ecx], dl

    cmp eax, 0
    jne .convertir      ; CORRECCION: salto condicional

    mov edx, esi
    sub edx, ecx

    mov eax, 4
    mov ebx, 1
    int 0x80

    add esp, 12

    pop esi
    pop edx
    pop ecx
    pop ebx
    pop eax

    mov esp, ebp
    pop ebp
    ret