;; @param a, la dirección de memoria de a[0]
;; @param n, tamaño del arreglo
;; @return no devuelve nada

;; Argumentos
;;	[ebp+8] = a
;;	[ebp+12] = n
;;	esi = i
;;	edi = j

bubble_sort:
	push ebp
	mov ebp, esp
	push edi
	push esi
	push ebx

	mov esi, 0
	mov edx, [ebp+12]
	dec edx

	mov ebx, [ebp+8]

	.w1:
		cmp esi, edx
		jge .end_w1

		mov edi, 0
		mov ecx, edx
		sub ecx, esi

	.w2:
		cmp edi, ecx
		jge .end_w2

		mov eax, 4
		imul eax, edi ; CORRECCION: evitar modificar edx
		push edx
		mov edx, [ebx+eax]
		cmp edx, [ebx+eax+4]
		jg .end_cmp

		push ecx
		mov ecx, [ebx+eax+4]
		mov [ebx+eax], ecx
		mov [ebx+eax+4], edx
		pop ecx

	.end_cmp:
		pop edx ; CORECCION: recuperar limite
		inc edi
		jmp .w2

	.end_w2:
		inc esi
		jmp .w1

	.end_w1:
		pop ebx
		pop esi
		pop edi
		mov esp, ebp
		pop ebp
		ret