
#ifndef lexer_h
#define lexer_h

#include <stddef.h>         // Incluido

typedef enum{
    TOKEN_MNEMONICO,        // MOV, ADD
    TOKEN_REGISTRO,         // EAX, EBX
    TOKEN_IDENTIFICADOR,    // etiquetas o variables
    TOKEN_NUMERO,           // 10, 0xFF, 1010b
    TOKEN_COMA,             // ,
    TOKEN_CORCHETE_ABRE,    // [
    TOKEN_CORCHETE_CIERRA,  // ]
    TOKEN_OPERADOR,         // + - * /
    TOKEN_DIRECTIVA,        // "section", ".data"
  //TOKEN_COMENTARIO        // Desde el inicio no hay pq se ignora solamente
    TOKEN_FIN_LINEA,         // Sirve para terminar si hay un comentario
    TOKEN_DESCONOCIDO
} TipoToken;


// Los token tienen la siguiente estructura:
typedef struct {
    TipoToken tipo;
    char *lexema;
    size_t numeroLinea;
    size_t columna;
} Token;
// Ej. MNEMONICO | MOV | LINEA 5 | COLUMNA 3

// Prototipos de la función para usar en el módulo de archivo, se explican solas
Token *analizar_lineas(char **lineas, int n, int *total);
void imprimir_tokens(Token *tokens, int total);
void liberar_tokens(Token *tokens, int total);


#endif                      // lexer.h