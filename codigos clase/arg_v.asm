global_start:

section .data
    msg_error db "No se pudo abrir.", 0
    msg_abierto db "Archivo abierto", 0 

section .text
    extern print_str

_start:
    push ebp
    mov ebp, esp
    sub esp, 4

    mov eax, [ebp+4]
    cmp eax, 2 ; AÑADIDO: Verificar que exista un arg. 
    js .error_apertura

    mov dword [ebp-4], 1
    mov ebx, [ebp-4]
    mov ebx, [ebp+ebx*4+8]
    
    mov eax, 5
    mov ecx, 0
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

.fin:
    mov eax, 1; sys exit
    xor ebx, ebx
    int 0x80