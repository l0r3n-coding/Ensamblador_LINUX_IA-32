#ifndef PARSER_H
#define PARSER_H

#include <stddef.h>
#include <stdbool.h>
#include "lexer.h"

// Categorías hechas en el lexer
typedef enum {
    OPERANDO_REGISTRO,      // Ej. EAX, EBX
    OPERANDO_INMEDIATO,     // Ej. 10, 0xFF, 1010b
    OPERANDO_MEMORIA,       // Ej. [EBX+4]
    OPERANDO_ETIQUETA       // Ej. FIN, CICLO (identificador usado como destino)
} TipoOperando;

// Un operando solito
typedef struct {
    TipoOperando tipo;
    char valor[32];         // Texto limpio del operando (ej. "EAX", "10", "EBX+4")
    int tamano;             // Tamaño en bits
} Operando;

// La instrucción con cada componente
typedef struct {
    char etiqueta[64];          // Nombre de etiqueta si la línea declara una (sin ':')
    bool tieneEtiqueta;         // true si la línea empezó con "etiqueta:"
    char mnemonico[10];         // Mnemónico o directiva en mayúsculas (ej. "MOV", "BITS")
    Operando operandos[2];      // Hasta 2 operandos (destino [0], fuente [1])
    size_t cantidadOperandos;   // 0, 1 o 2
    size_t numeroLinea;         // Línea original en el archivo .asm
    bool esDirectiva;           // true si es una directiva (ej. BITS 32)
    bool esVacia;               // true si es línea vacía, solo comentario o solo etiqueta
} Instruccion;

/* Analiza los tokens de UNA sola línea (sin incluir TOKEN_FIN_LINEA).
    - Llena la estructura 'instruccion' y retorna true si la sintaxis es válida
    - Falso si detecta algún error sintáctico. */
bool analizar_instruccion(const Token *tokens, size_t cantidad, Instruccion *instruccion);

// Función auxiliar de depuración para imprimir la instrucción estructurada :3
void imprimir_instruccion(const Instruccion *instruccion);

#endif