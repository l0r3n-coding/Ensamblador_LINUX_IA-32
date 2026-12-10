/* ============================================================================
    MÓDULO: Analizador Sintáctico / Parser (parser.c)
    DESCRIPCIÓN:Recibe los tokens correspondientes a una línea del código
                fuente, valida su estructura gramatical, clasifica sus
                operandos y construye una estructura Instruccion.
   ============================================================================ */

//////////////////////////////
//      Parser              //
//////////////////////////////

#include <stdio.h>
#include <string.h>
#include <ctype.h>

#include "parser.h"

///////// Funciones para apoyo //////////

// Copia una cadena convirtiéndola a mayúsculas de forma segura
static void copiar_mayusculas(char *destino, size_t max_len, const char *origen) {
    size_t i = 0;
    while (origen[i] != '\0' && i < max_len - 1) {              // Mientras no sea el nulo (Fin de cadena) y menor que la longitud de cadena
        destino[i] = (char)toupper((unsigned char)origen[i]);   // Convierte cada caracter a mayuscula
        i++;
    }
    destino[i] = '\0';                                          // Aseguramos que el último caracter sea '\0'
}

// Función que verifica si un TOKEN_IDENTIFICADOR termina en ':' (Etiqueta)
static bool es_declaracion_etiqueta(const Token *tok) {
    if (tok->tipo != TOKEN_IDENTIFICADOR) return false;         // De cajón, si no es IDENT. entonces falso
    size_t len = strlen(tok->lexema);                           // Longitud del lexema
    return (len > 1 && tok->lexema[len - 1] == ':');            // VERDADERO si el último caracter es ":" (y si la longitud no solo es el ":")
}



////// PARSEO DE OPERANDOS INDIVIDUALES ///////

/* Analiza un operando a partir de tokens [*pos que aumenta por cada token] y avanza al 
    siguiente token no consumido. Retorna true si el operando es sintácticamente válido. */
static bool parsear_operando(const Token *tokens, size_t cantidad, size_t *pos, Operando *op) {
    if (*pos >= cantidad) {
        return false;
    }

    const Token *actual = &tokens[*pos];

    // Caso 1: Registro (ej. EAX, EBX)
    if (actual->tipo == TOKEN_REGISTRO) {
        op->tipo = OPERANDO_REGISTRO;
        copiar_mayusculas(op->valor, sizeof(op->valor), actual->lexema);
        op->tamano = 32;
        (*pos)++;
        return true;
    }

    // Caso 2: Valor inmediato (ej. 10, 0xFF, 1010b)
    if (actual->tipo == TOKEN_NUMERO) {
        op->tipo = OPERANDO_INMEDIATO;
        snprintf(op->valor, sizeof(op->valor), "%s", actual->lexema);
        op->tamano = 32;
        (*pos)++;
        return true;
    }

    // Caso 3: Etiqueta o identificador usado como operando (ej. JMP FIN)
    if (actual->tipo == TOKEN_IDENTIFICADOR) {
        if (es_declaracion_etiqueta(actual)) {
            printf("Error sintactico (Linea %zu, Col %zu): etiqueta '%s' con ':' no valida como operando.\n",
                   actual->numeroLinea, actual->columna, actual->lexema);
            return false;
        }
        op->tipo = OPERANDO_ETIQUETA;
        snprintf(op->valor, sizeof(op->valor), "%s", actual->lexema);
        op->tamano = 32;
        (*pos)++;
        return true;
    }

    // Caso 4: Operando de memoria entre corchetes (ej. [EBX+4])
    if (actual->tipo == TOKEN_CORCHETE_ABRE) {
        (*pos)++; // Consumir '['
        op->tipo = OPERANDO_MEMORIA;
        op->valor[0] = '\0';
        op->tamano = 32;

        bool esperaba_operando = true; // Alterna entre término (EBX, 4) y operador (+, -)
        bool cerrado = false;

        while (*pos < cantidad) {
            const Token *t = &tokens[*pos];

            if (t->tipo == TOKEN_CORCHETE_CIERRA) {
                // Si se esperaba un término (ej. "[]" o "[EBX+]"), está incompleto
                if (esperaba_operando) {
                    printf("Error sintactico (Linea %zu, Col %zu): expresion de memoria incompleta antes de ']'.\n",
                           t->numeroLinea, t->columna);
                    return false;
                }
                cerrado = true;
                (*pos)++; // Consumir ']'
                break;
            }

            if (esperaba_operando) {
                // Turno de registro, número o identificador (sin ':')
                if ((t->tipo != TOKEN_REGISTRO && t->tipo != TOKEN_NUMERO)) {
                    printf("Error sintactico (Linea %zu, Col %zu): se esperaba registro o numero dentro de '[]', se encontro '%s'.\n",
                           t->numeroLinea, t->columna, t->lexema);
                    return false;
                }
                esperaba_operando = false; // Lo siguiente debe ser operador o ']'
            } else {
                // Turno de operador aritmético (+, -, *, /)
                if (t->tipo != TOKEN_OPERADOR) {
                    printf("Error sintactico (Linea %zu, Col %zu): se esperaba operador o ']', se encontro '%s'.\n",
                           t->numeroLinea, t->columna, t->lexema);
                    return false;
                }
                esperaba_operando = true; // Después del operador debe venir otro término
            }

            // Concatenar el elemento al texto del operando (ej. "EBX" + "+" + "4")
            size_t usado = strlen(op->valor);
            if (usado + strlen(t->lexema) < sizeof(op->valor)) {
                if (t->tipo == TOKEN_REGISTRO) {
                    copiar_mayusculas(op->valor + usado, sizeof(op->valor) - usado, t->lexema);
                } else {
                    snprintf(op->valor + usado, sizeof(op->valor) - usado, "%s", t->lexema);
                }
            }

            (*pos)++;
        }

        if (!cerrado) {
            printf("Error sintactico (Linea %zu): falta corchete de cierre ']'.\n",
                   actual->numeroLinea);
            return false;
        }

        return true;
    }

    // Cualquier otro token (coma suelta, corchete cerrado, etc.) es error sintáctico
    printf("Error sintactico (Linea %zu, Col %zu): se esperaba un operando, se encontro '%s'.\n",
           actual->numeroLinea, actual->columna, actual->lexema);
    return false;
}

//////// ANÁLISIS COMPLETO DE UNA LINEA/ESTRUCTURA ////////
// Nuevamente, TRUE si la instrucción es válida
//  Se le dan los tokens, la cantidad de tokens y la instrucción en sí
bool analizar_instruccion(const Token *tokens, size_t cantidad, Instruccion *instruccion) {
    
    // Limpia los bytes struct de Instrucción (0 para números, FALSE para bools y '\0' para strings [Viene de string.h])
    memset(instruccion, 0, sizeof(Instruccion));                        // Se le pasa el inicio del puntero, el valor a cambiar y el tamaño

    if (tokens != NULL && cantidad > 0) {
        instruccion->numeroLinea = tokens[0].numeroLinea;               // Si no hay tokens
    }

    if (cantidad > 0 && tokens[cantidad - 1].tipo == TOKEN_FIN_LINEA) { // Descartamos TOKEN_FIN_LINEA si viene incluido al final del arreglo
        cantidad--;
    }

    if (cantidad == 0) {                                                // Línea vacía o que solo tenía un comentario
        instruccion->esVacia = true;
        return true;
    }

    for (size_t i = 0; i < cantidad; i++) {                             // Validar caracteres desconocidos en la línea antes de analizar
        if (tokens[i].tipo == TOKEN_DESCONOCIDO) {
            printf("Error lexico/sintactico (Linea %zu, Col %zu): caracter no reconocido '%s'.\n",
                   tokens[i].numeroLinea, tokens[i].columna, tokens[i].lexema);
            return false;                                               // Si las hay, la instrucción NO es válida
        }
    }


    size_t pos = 0;

    if (es_declaracion_etiqueta(&tokens[pos])) {            // 1: Revisamos si la línea inicia con una etiqueta (ej. "INICIO:")
        size_t len = strlen(tokens[pos].lexema) - 1;        // Longitud sin el ':'
            if (len >= sizeof(instruccion->etiqueta)) {     // Si alguien escribe una instrucción más larga que el espacio asignado
                len = sizeof(instruccion->etiqueta) - 1;    // Se corta a su máxima capacidad
            }
        memcpy(instruccion->etiqueta, tokens[pos].lexema, len);     // [NOTA 1*]
        instruccion->etiqueta[len] = '\0';

        instruccion->tieneEtiqueta = true;                  // Es válido
        pos++;

        if (pos == cantidad) {                              // Si la línea solo contenía la etiqueta (ej. "FIN:"), es válida y termina aquí
            instruccion->esVacia = true;
            return true;
        }
    }


    if (tokens[pos].tipo == TOKEN_DIRECTIVA) {              // 2: Verificar si es una directiva (ej. "BITS 32", "section .text")
        instruccion->esDirectiva = true;
        copiar_mayusculas(instruccion->mnemonico, sizeof(instruccion->mnemonico), tokens[pos].lexema);
        pos++;

        if (pos < cantidad) {
            // Caso especial: directivas seguidas de otra directiva (ej. "section .text")
            if (tokens[pos].tipo == TOKEN_DIRECTIVA) {
                instruccion->operandos[0].tipo = OPERANDO_ETIQUETA;
                snprintf(instruccion->operandos[0].valor,
                         sizeof(instruccion->operandos[0].valor), "%s", tokens[pos].lexema);
                instruccion->operandos[0].tamano = 0;
                pos++;
            } else if (!parsear_operando(tokens, cantidad, &pos, &instruccion->operandos[0])) {
                return false;
            }
            instruccion->cantidadOperandos = 1;
        }

        if (pos < cantidad) {
            printf("Error sintactico (Linea %zu, Col %zu): tokens adicionales inesperados en directiva '%s'.\n",
                   tokens[pos].numeroLinea, tokens[pos].columna, tokens[pos].lexema);
            return false;
        }

        return true;
    }

    // Paso 3: Debe haber un mnemónico válido (MOV, ADD, SUB, JMP, etc.)
    if (tokens[pos].tipo != TOKEN_MNEMONICO) {
        printf("Error sintactico (Linea %zu, Col %zu): se esperaba un mnemonico, se encontro '%s'.\n",
               tokens[pos].numeroLinea, tokens[pos].columna, tokens[pos].lexema);
        return false;
    }

    copiar_mayusculas(instruccion->mnemonico, sizeof(instruccion->mnemonico), tokens[pos].lexema);
    pos++;

    // Instrucción sin operandos (ej. RET, MOVSB)
    if (pos == cantidad) {
        instruccion->cantidadOperandos = 0;
        return true;
    }

    // Paso 4: Primer operando (Destino)
    if (!parsear_operando(tokens, cantidad, &pos, &instruccion->operandos[0])) {
        return false;
    }
    instruccion->cantidadOperandos = 1;

    // Instrucción de un solo operando (ej. JMP FIN, PUSH EAX)
    if (pos == cantidad) {
        return true;
    }

    // Paso 5: Separador coma ',' obligatorio antes del segundo operando
    if (tokens[pos].tipo != TOKEN_COMA) {
        printf("Error sintactico (Linea %zu, Col %zu): se esperaba ',' despues del primer operando, se encontro '%s'.\n",
               tokens[pos].numeroLinea, tokens[pos].columna, tokens[pos].lexema);
        return false;
    }
    pos++; // Consumir ','

    if (pos == cantidad) {
        printf("Error sintactico (Linea %zu): falta el segundo operando despues de ','.\n",
               instruccion->numeroLinea);
        return false;
    }

    // Paso 6: Segundo operando (Fuente)
    if (!parsear_operando(tokens, cantidad, &pos, &instruccion->operandos[1])) {
        return false;
    }
    instruccion->cantidadOperandos = 2;

    // Paso 7: Verificar que no sobren tokens al final de la instrucción
    if (pos < cantidad) {
        printf("Error sintactico (Linea %zu, Col %zu): token inesperado '%s' al final de la instruccion.\n",
               tokens[pos].numeroLinea, tokens[pos].columna, tokens[pos].lexema);
        return false;
    }

    return true;
}

/* ----------------------------------------------------------------------------
 * 4. IMPRESIÓN DE DEPURACIÓN
 * ---------------------------------------------------------------------------- */

static const char *nombre_operando(TipoOperando tipo) {
    switch (tipo) {
        case OPERANDO_REGISTRO:  return "REGISTRO";
        case OPERANDO_INMEDIATO: return "INMEDIATO";
        case OPERANDO_MEMORIA:   return "MEMORIA";
        case OPERANDO_ETIQUETA:  return "ETIQUETA";
        default:                 return "DESCONOCIDO";
    }
}

void imprimir_instruccion(const Instruccion *inst) {
    printf("Linea %2zu | ", inst->numeroLinea);

    if (inst->tieneEtiqueta) {
        printf("[Etiqueta: %s] ", inst->etiqueta);
    }

    if (inst->esVacia) {
        printf("(Sin instruccion)\n");
        return;
    }

    printf("%s: %-6s | Operandos (%zu): ",
           inst->esDirectiva ? "Directiva" : "Mnemonico",
           inst->mnemonico,
           inst->cantidadOperandos);

    for (size_t i = 0; i < inst->cantidadOperandos; i++) {
        printf("[%s: %s (%d bits)] ",
               nombre_operando(inst->operandos[i].tipo),
               inst->operandos[i].valor,
               inst->operandos[i].tamano);
    }
    printf("\n");
}


/*  BIENVENIDO DE VUELTA A LAS NOTAS
    1. memcpy(destino, origen, bytes) copia cadenas (como strcpy) pero unicamente la longitud que le digas.
        Esto ya que se espera evitar el ':' del final, por lo tanto:
        origen:     I   N   I   C   I   O   :   \0      strcpy copiaria hasta el ':' por que para cuando encuentra \0
                    0   1   2   3   4   5   6   7
                    |______len = 6______|               sin embargo, se utilizó strlen-1 para evitar el ':'

        destino:    I   N   I   C   I   O   \0          se copia en la instrucción, y se pone un \0 al final
*/
