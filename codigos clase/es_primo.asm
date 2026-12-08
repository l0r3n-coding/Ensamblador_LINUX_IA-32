;; @details: Evalua si un numero es primo
;; @param n: numero entero positivo
;; @return: 1 si es primo, 0 si no es primo

;; esi = i
;; t1 = [ebp-8]
;; n = [ebp+12]
;; return = [ebp+8]

section .text
global es_primo

.es_primo:
    push ebp
    mov ebp, esp
    push esi
    sub esp, 4          ; CORRECCION: reservar memoria
    push ebx            ; Conservar ebx

    cmp dword [ebp+12], 1
    jg .l1

    mov dword [ebp+8], 0
    jmp .end

.l1:
    mov esi, 2
    mov eax, [ebp+12]
    xor edx, edx        ; Limpiar edx antes de dividir
    mov ebx, 2
    div ebx

    mov [ebp-8], eax    ; t1 = n/2

.ciclo:
    cmp esi, [ebp-8]
    jg .primo

    mov eax, [ebp+12]
    xor edx, edx
    div esi

    cmp edx, 0
    je .no_primo

    inc esi
    jmp .ciclo

.primo:
    mov dword [ebp+8], 1
    jmp .end

.no_primo:
    mov dword [ebp+8], 0

.end:
    pop ebx
    add esp, 4
    pop esi
    mov esp, ebp
    pop ebp
    ret