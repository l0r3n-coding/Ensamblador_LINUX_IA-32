BITS 32
section .text

; ============================================================================
; PRUEBA INTEGRAL DEL ENSAMBLADOR IA-32 (Etapas 1 a 5)
; ============================================================================

INICIO:
    ; 1. Inmediatos en distintas bases (decimal, 0x, h, 0b, b) y minúsculas
    MOV EAX, 10
    MOV EBX, 0x14
    MOV ECX, 0FFh
    mov edx, 0b1010
    MOV ESI, 1111b

    ; 2. Operaciones aritméticas y comparación (reg-reg y reg-imm)
    ADD EAX, EBX            ; EAX = 30
    SUB ECX, 15             ; ECX = 240
    CMP EAX, 30             ; Activa bandera ZF = 1

    ; 3. Salto condicional hacia adelante (se registra para Backpatching)
    JE CONTINUAR
    MOV EDI, 99             ; Instrucción saltada

CONTINUAR:
    ; 4. Manejo de pila (PUSH / POP)
    PUSH EBP
    MOV EBP, ESP

    ; 5. Modos de direccionamiento de memoria (ModR/M y SIB)
    MOV EAX, [EBX]              ; Base simple (mod = 00)
    MOV [EBX], ECX              ; Escritura en memoria simple
    MOV EAX, [EBP-4]            ; Desplazamiento negativo de 8 bits (mod = 01)
    MOV [EBP-8], EBX            ; Escritura con disp8 negativo
    MOV EAX, [EBX+200]          ; Desplazamiento de 32 bits (mod = 10)
    MOV [EBX+200], EAX          ; Escritura con disp32
    MOV EAX, [ESP+4]            ; Caso especial ESP (requiere byte SIB)
    MOV [ESP+4], EBX            ; Escritura con base ESP + SIB
    MOV EAX, [EBX+ECX*4+8]      ; Direccionamiento completo [base + indice*escala + disp]
    MOV [EBX+ECX*4+8], EAX      ; Escritura con SIB completo

    ; 6. Etiqueta en la misma línea y salto hacia atrás (resuelto en Fase 1)
    MOV ECX, 3
CICLO: SUB ECX, 1
    CMP ECX, 0
    JNZ CICLO

    ; 7. Salto incondicional hacia adelante y etiqueta declarada sin usar
    JMP FIN

ETIQUETA_SIN_USAR:
    MOV EAX, 0

FIN:
    POP EBP
    RET