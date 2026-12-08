;; @param a, la direccion de memoria a[0]
;; @param tam, el tamaño del arreglo
;; @return no devueve nada

;; Argumentos
;;	[ebp+8] = a
;;	[ebp+12] = tam
;; 	esi = i
;;	ebx = a	

extern print_int
extern print_str
extern print_ln

section .data
	str1 db ", ", 0   ; CORRECCION: agregar terminador nulo

section .text
	global print_array

.print_array:
	push ebp
	mov ebp, esp
	push esi
	push ebx

	mov esi, 0

	.begin_print:
		cmp esi, [ebp+12]
		jge .end_print
		mov eax, 4
		mul esi

		mov ecx, [ebp+8]
		add ecx, eax

		push dword[ecx]
		call print_int
		add esp, 4		;;pop

		push str1
		call print_str
		add esp, 4

		inc esi
		jmp .begin_print

	.end_print:
		call print_ln
		pop ebx
		pop esi
		mov esp, ebp
		pop ebp
		ret