global _start
extern print_str

section .data
    msg_error db "No se pudo abrir.", 0
    msg_abierto db "Archivo abierto", 0
    msg_faltan db "Faltan argumentos", 0

section .text

_start:
    push ebp
    mov ebp, esp
    sub esp, 4

    mov eax, [ebp+4]       ; eax = argc

    cmp eax, 2             ; CORRECCION: verificar argumentos
    jl .faltan_args

    mov dword [ebp-4], 1   ; i = 1
    mov ebx, [ebp-4]
    mov ebx, [ebp+ebx*4+8] ; ebx = argv[i]

    mov eax, 5             ; sys_open
    mov ecx, 0             ; Solo lectura
    int 0x80

    test eax, eax
    js .error_apertura

    mov esi, eax

    push msg_abierto
    call print_str
    add esp, 4

    jmp .fin

.error_apertura:
    push msg_error
    call print_str
    add esp, 4
    jmp .fin

.faltan_args:
    push msg_faltan
    call print_str
    add esp, 4

.fin:
    mov eax, 1             ; sys_exit
    xor ebx, ebx
    int 0x80