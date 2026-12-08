global _start
extern print_str

section .data
    nl db 10, 0           ; CORRECCION: salto de linea
    msg db "Error: Faltan argumentos", 10, 0

section .text

_start:
    push ebp
    mov ebp, esp
    sub esp, 4

    mov eax, [ebp+4]      ; eax = argc
    cmp eax, 2
    jge .mostrar_args

    push msg
    call print_str
    add esp, 4

    mov eax, 1
    mov ebx, -1
    int 0x80

.mostrar_args:
    mov dword [ebp-4], 0  ; i = 0

.b_w:
    mov eax, [ebp-4]      ; CORRECCION: recuperar i
    cmp eax, [ebp+4]      ; comparar i con argc
    jge .e_w

    mov ebx, [ebp-4]

    mov ecx, [ebp+ebx*4+8] ; CORRECCION: obtener argv[i]

    push ecx
    call print_str
    add esp, 4

    push nl               ; Imprimir salto de linea
    call print_str
    add esp, 4

    inc dword [ebp-4]
    jmp .b_w

.e_w:
    mov eax, 1
    xor ebx, ebx
    int 0x80              ; CORRECCION: ejecutar sys_exit