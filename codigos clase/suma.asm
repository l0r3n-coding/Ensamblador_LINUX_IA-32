.suma:
    push ebp
    mov ebp, esp
    mov esp, 4

    push ebx

    mov eax, [ebp+8]
    mov eax, [ebp+12]
    mov eax, ebx

    mov [ebp-4], eax
    ; mov [ebp+16], eax ; ERROR ya que sobrescribe tercer parámetro
    pop ebx
    mov esp, ebp
    pop ebp
    ret
