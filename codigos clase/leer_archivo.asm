global _start
extern print_str

section .data
    msg_error1 db "Error, faltan argumentos", 10, 0
    msg_error2 db "No se pudo abrir el archivo: ", 0
    msg_error3 db "Error al leer el archivo", 10, 0

section .text

_start:
    push ebp
    mov ebp, esp
    sub esp, 5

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

.ciclo_lectura:
    mov eax, 3
    mov ebx, [ebp-4]
    lea ecx, [ebp-5]     ; CORRECCION: direccion del buffer
    mov edx, 1           ; CORRECCION: cantidad de bytes
    int 0x80

    test eax, eax
    js .error_lectura
    jz .fin_ciclo_lectura

    ; Imprimir un caracter
    mov eax, 4           ; CORRECCION: sys_write
    mov ebx, 1
    lea ecx, [ebp-5]
    mov edx, 1
    int 0x80

    jmp .ciclo_lectura

.fin_ciclo_lectura:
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

.error_lectura:          ; CORRECCION: etiqueta faltante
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