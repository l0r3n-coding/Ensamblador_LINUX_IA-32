.print_str:
	push ebp
	mov ebp, esp
	sub esp, 4

	push dword[ebp+8]
	call str_len
	mov [ebp-4], eax

	mov eax, 4
	mov ebx, 1
	mov ecx, [ebp+8]
	mov edx, [ebp-4]
	int 0x80

	;add esp, 4
	mov esp, ebp
	pop ebp
	ret