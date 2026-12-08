section .text
	extern int_to_str   ; CORRECCION: declarar funcion externa
	extern print_str    ; CORRECCION: declarar funcion externa

.print_int:
	push ebp
	mov ebp, esp
	sub esp, 12

	mov eax, [ebp+8]
	mov edx, [ebp-1]
	
	push edx
	call int_to_str
	add esp, 4

	push edx
	call print_str
	add esp, 4

	;add esp, 12
	mov esp, ebp
	pop ebp
	ret