.factorial_2:
    push ebp
    mov ebp, esp
    push esi

    mov esi, [ebp+8]
    cmp esi, 1
    je .base

    cmp esi, 0
    je .base

    mov eax, esi
    dec eax
    push eax
    call factorial_2
    add esp, 4
    imul eax, esi
    jmp .fin

.base:
    mov eax, 1
    
.fin:
    pop esi
    mov esp, ebp
    pop ebp
    ret