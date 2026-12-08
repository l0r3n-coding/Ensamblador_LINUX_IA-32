global str_rev
    
section .data
section .text
    extern str_len 

.str_rev:
    push ebp
    mov ebp, esp
    push esi
    sub esp, 20

    push dword [ebp+8]
    call str_len
    add esp, 4

    mov [ebp-8], eax
    mov dword [ebp-12], 0
    mov eax, [ebp-8]
    sub eax, 1
    mov [ebp-16], eax
    mov esi, [ebp+8]

.start:
    mov eax, [ebp-12]
    cmp eax, [ebp-16]
    jge .end

    mov eax, [ebp-12]
    mov al, byte [esi+eax]
    mov byte [ebp-20], al

    mov eax, [ebp-12]
    mov edx, [ebp-16]
    mov cl, byte[esi+edx]
    mov byte [esi+eax], cl

    mov edx, [ebp-16]
    mov cl, byte[ebp-20]
    mov byte [esi+edx], cl

    inc dword[ebp-12]
    dec dword[ebp-16]
    jmp .start

end:
    add esp, 20
    pop esi
    mov esp, ebp
    pop ebp
    ret

