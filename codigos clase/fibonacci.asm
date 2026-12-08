Fibonacci:
    push ebp
    mov ebp, esp
    sub esp, 4

    mov eax, [ebp+8]
    cmp eax, 0
    jnz if_2
    mov eax, 0
    jmp fin

.if_2:
    cmp eax, 1
    jne rec
    mov eax, 1
    jmp .fin

.rec: 
    dec eax
    push eax
    call Fibonacci
    add esp, 4
    mov[ebp-4], eax

    push ebx
    mov ebx,[ebp+8]
    sub ebx, 2; debe calcular F(n-2)
    dec ebx
    push ebx
    call Fibonacci
    add esp, 4

    mov ebx, [ebp-4]
    add eax, ebx
    pop ebx

.fin: 
    mov esp, ebp
    pop ebp
    ret