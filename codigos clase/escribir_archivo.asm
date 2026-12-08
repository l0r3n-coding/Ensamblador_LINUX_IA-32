global _start
extern print_str

section .data
    msg_error1 db "Error, faltan argumentos", 10, 0
    msg_error2 db "No se pudo abrir el archivo: ", 0
    msg_error3 db "Error de escritura", 10, 0

    nombre db "MiNombre"
    longitud equ $-nombre

section .text

_start:
    push ebp
    mov ebp, esp
    sub esp, 8

    mov dword [ebp-8], 0

    ; Comprobar argumentos
    cmp dword [ebp+4], 2
    jl .error_1

    ; Crear y abrir archivo
    mov eax, 5
    mov ebx, [ebp+12]
    mov ecx, 577         ; CORRECCION: escritura y creacion
    mov edx, 0644o       ; CORRECCION: permisos del archivo
    int 0x80

    mov [ebp-4], eax
    test eax, eax
    js .error_apertura

.ciclo_leernombre:
    cmp dword [ebp-8], longitud
    jge .fin_ciclo_leernombre

    mov esi, [ebp-8]
    lea ecx, [nombre+esi]

    mov eax, 4
    mov ebx, [ebp-4]
    mov edx, 1
    int 0x80

    cmp eax, 1
    jne .error_escritura

    inc dword [ebp-8]
    jmp .ciclo_leernombre

.fin_ciclo_leernombre:
    mov eax, 6
    mov ebx, [ebp-4]
    int 0x80

    jmp .salir

.error_apertura:
    push msg_error2
    call print_str
    add esp, 4

    push dword [ebp+12]
    call print_str
    add esp, 4

    jmp .salir

.error_escritura:        ; CORRECCION: etiqueta faltante
    mov eax, 6
    mov ebx, [ebp-4]
    int 0x80

    push msg_error3
    call print_str
    add esp, 4

    jmp .salir

.error_1:
    push msg_error1
    call print_str
    add esp, 4

.salir:
    mov esp, ebp
    pop ebp
    mov eax, 1
    xor ebx, ebx
    int 0x80