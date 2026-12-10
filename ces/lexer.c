
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <ctype.h>

#include "lexer.h"

// Toda palabra que encuentra se vuelve minuscula para evitar problemas de mayusculas
static void minusculas(char *palabra){
    // Recorre las palabras de la cadena hasta encontrar '\0'
    for (int i = 0; palabra[i] != '\0'; i++){
        palabra[i] = tolower((unsigned char)palabra[i]);
        // La convierte en minuscula.
        // (unsigned char fuerza a este char a ser positivo, por cosas de caracteres extendidos como la ñ)
    }
}

///// LISTAS PARA GUARDAR LAS PALABRAS RESERVADAS /////////////

// En orden del documento de la profa c:
static const char *registros[] = {          // const ya que se espera que no se modifiquem
    "eax", "ebx", "ecx", "edx",
    "esi", "edi", "esp", "ebp",
    NULL                                    // NULL se usa como fin del array, para los for de las funciones
};                                          // Esto es particularmente util para recorrerla completamente sin lineas raras

static const char *mnemonicos[] = {
    "mov", "lea", "xchg",                   // 3. Movimiento de datos
    "add", "sub", "inc", "dec",             // 4. Operaciones aritméticas
    "xor", "and", "or", "test",             // 5. Operaciones lógicas
    "mul", "imul", "div", "idiv",           // 6. Multiplicación y división
    "cmp",                                  // 7. Comparación
    "push", "pop",                          // 8. Control de pila (Stack)
    "jnz", "jne", "jz", "je", "jle",        // 9. Saltos condicionales
    "jl", "jge", "jg", "jcc",               //      (Jamás habia visto jcc)
    "call", "ret", "jmp",                   // 10. Control de flujo (No hay 11?)
    "movzx", "movsx",                       // 12. Extensión de datos
                                            //      13. Desplazamientos y rotaciones
    "shl", "shr", "sar",                    // 13.1 Desplazamientos lógicos y aritméticos
    "rol", "ror",                           // 13.2 Rotaciones
                                            //      14. Operaciones aritméticas complementarias
    "neg",                                  // 14.1 Negación
    "not",                                  // 14.2 Complemento a uno
    "adc",                                  // 14.3 Suma con acarreo
    "sbb",                                  // 14.4 Resta con préstamos
                                            //      15. Operaciones con cadenas
    "movsb", "movsw", "movsd",              // 15.1 Movimiento de cadenas
    "lodsb", "lodsw", "lodsd",              // 15.2 Carga de cadenas
    "stosb", "stosw", "stosd",              // 15.3 Almacenamiento de cadenas (STOS)
    "cmpsb", "cmpsw", "cmpsd",              // 15.4 Comparación de cadenas
    "rep", "repe", "repz", "repne", "repnz",// 15.5 PREFIJOS DE REPETICIÓN
    NULL    // Preguntame por que puse el comentario
};

static const char *directivas[] = {
    "section", ".data", ".text", ".bss",    // Secciones del programa
    "global", "extern", "equ",              // Declaración de símbolos
    "db", "dw", "dd",                       // Declaración de datos
    "resb", "resw", "resd",                 // Reserva de memoria
    "byte", "word", "dword", "bits",        // Tamaño de los operandos
    NULL    //
};

// Aqui las funciones que buscan si son palabras conocidas
static int es_registro(const char *palabra) {
    for (int i = 0; registros[i] != NULL ; i++) {   // Aquí la razón de que NULL esté en los arreglos
        if (strcmp(palabra, registros[i]) == 0) return 1;   // Si se encuentra, regresa 1
    }
    return 0;                                               // Si no, es 0
}

static int es_mnemonico(const char *palabra) {
    for (int i = 0; mnemonicos[i] != NULL ; i++) {
        if (strcmp(palabra, mnemonicos[i]) == 0) return 1;
    }
    return 0;
}

static int es_directiva(const char *palabra) {
    for (int i = 0; directivas[i] != NULL ; i++) {
        if (strcmp(palabra, directivas[i]) == 0) return 1;
    }
    return 0;
}



// Decidir el tipo de numero (decimal, hexadecimal o binario)
/*  Evalua:
    - Hexadecimal:  prefijo "0x" o sufijo "h"   (Ejemplo: 0xFF o 0FFh respectivamente) 
    - Binario:      prefijo "0b" o sufijo "b"   (Ej. 0b1010 o 1010b resp.)
    - Decimal:      Solo digitos del o al 9      */

// 1. Recibe la palabra y calcula su longitud
static int tipo_numero(char *palabra){
// Durante prueba 1. Imprime 3, es decir token no imrprime o guarda tipo numero, solo detecta que son numeros

    int n = strlen(palabra);

    if (n == 0) return 0; // Comprobar si es cadena vacia 

    // Numeros hexadecimales: 0xFF o 0FFh
    if (n > 1 && ((palabra[0] == '0' && palabra[1] == 'x') ||
                (palabra[n-1] == 'h' && isdigit((unsigned char)palabra[0])))){

        int inicio = 0;
        int fin = n;

        // Si empieza con 0x, ignoramos los primeros dos caracteres
        if (palabra[0] == '0' && palabra[1] == 'x'){
            inicio = 2;
        }
        // Si termina con h, ignoramos el ultimo caracter
        else if (palabra[n-1] == 'h'){
            fin = n-1;
        }

        // Comprobamos que existan digitos
        if (inicio >= fin) return 0;

        // Comprobamos que todos los caracteres sean hexadecimales
        for (int i = inicio; i < fin; i++){
            if (!isxdigit((unsigned char)palabra[i])) return 0;
        }

        return 1;
    }


// Numeros binarios ya se que terminen con b o 0b 
    if (n > 1 && ((palabra[0] == '0' && palabra[1] == 'b') ||
                palabra[n-1] == 'b')){

        int inicio = 0;
        int fin = n;

        // Si empieza con 0b, ignoramos los primeros dos caracteres
        if (palabra[0] == '0' && palabra[1] == 'b'){
            inicio = 2;
        }
        // Si termina con b, ignoramos el ultimo caracter
        else if (palabra[n-1] == 'b'){
            fin = n-1;
        }

        // Comprobamos que existan digitos
        if (inicio >= fin) return 0;

        // Comprobamos que todos los digitos sean 0 o 1
        for (int i = inicio; i < fin; i++){
            if (palabra[i] != '0' && palabra[i] != '1') return 0;
        }

        return 1;
    }

// Numeros decimales
    for (int i = 0; i < n; i++){
        if (!isdigit((unsigned char)palabra[i])) return 0;
    }

    return 1;
}


// Clasificacion del tipo de token al que pertenece la palabra
static TipoToken clasificar_palabra(char *palabra){

    // Reservamos memoria para copiar la palabra
    // El +1 es para guardar tambien el caracter '\0'
    char *copia = malloc((strlen(palabra)+1)*sizeof(char));

    if (copia == NULL){
        perror("Error al reservar memoria para clasificar palabras.");
        return TOKEN_DESCONOCIDO;
    }

    strcpy(copia, palabra);              // Copiamos para no modificar la original

    minusculas(copia);                   // Funcion que hicimos al principio

    // Si no coincide con ninguna de las categorias de abajo,
    // suponemos que es un identificador (una etiqueta, variable, etc.)
    TipoToken tipo = TOKEN_IDENTIFICADOR;

    if      (es_registro(copia))    tipo = TOKEN_REGISTRO;
    else if (es_mnemonico(copia))   tipo = TOKEN_MNEMONICO;
    else if (es_directiva(copia))   tipo = TOKEN_DIRECTIVA;
    else if (tipo_numero(copia))    tipo = TOKEN_NUMERO;

    free(copia);                         // Ya no necesitamos la copia

    return tipo;                         // Regresamos la categoria encontrada
}

// Prueba 2. Guardar cada palabra que ya clasificamos dentro de un arreglo dinamico de estructuras
// Funcion para guardar los tokens que ya fueron clasificados
static int agregar_token(Token **tokens, int *total,
                         TipoToken tipo, char *palabra,
                         size_t numeroLinea, size_t columna){

    // Reservamos espacio para un token nuevo
    Token *temp = realloc(*tokens, (*total+1)*sizeof(Token));

    if (temp == NULL){
        perror("Error en REALLOC al asignar memoria");
        return 0;
    }

    *tokens = temp;

    // Reservamos memoria para guardar la palabra
    char *lexema = malloc((strlen(palabra)+1)*sizeof(char));

    if (lexema == NULL){
        perror("Error en MALLOC al asignar memoria");
        return 0;
    }

    strcpy(lexema, palabra);

    // Se guardan los datos del token llenando los tres campos que se definio en la estructura de token en lexer.h
    (*tokens)[*total].tipo = tipo;
    (*tokens)[*total].lexema = lexema;
    (*tokens)[*total].numeroLinea = numeroLinea;
    (*tokens)[*total].columna = columna;

    (*total)++;

    return 1;
}

// Liberamos la memoria utilizada por los tokens
void liberar_tokens(Token *tokens, int total){

    for (int i = 0; i < total; i++){
        free(tokens[i].lexema);
    }

    free(tokens);
}

// Funcion que supuestamente deberia de recorrer caracter por caracter y separar las palabras y los simbolos
// Analiza una linea del archivo caracter por caracter
static int analizar_linea(char *linea, size_t numeroLinea,
                          Token **tokens, int *total){

    int i = 0;
    int n = strlen(linea);

    while (i < n){

        // Ignoramos espacios y tabulaciones
        if (isspace((unsigned char)linea[i])){
            i++;
            continue;
        }

        // Si encontramos un comentario se ignora el resto de la linea
        if (linea[i] == ';'){
            break;
        }

        // Reconocimiento de simbolos
        TipoToken tipo = TOKEN_DESCONOCIDO;

        // Esto fué solo por que tic de que me daba cosa como estaba acomodado jiji
        if      (linea[i] == ',') tipo = TOKEN_COMA;
        else if (linea[i] == '[') tipo = TOKEN_CORCHETE_ABRE;
        else if (linea[i] == ']') tipo = TOKEN_CORCHETE_CIERRA;
        else if (linea[i] == '+' || 
                 linea[i] == '-' ||
                 linea[i] == '*' ||
                 linea[i] == '/') tipo = TOKEN_OPERADOR;

        // Si encontramos un simbolo lo guardamos
        if (tipo != TOKEN_DESCONOCIDO){

            // Combinada esta linea por que es array
            char simbolo[2] = {linea[i], '\0'};

            if (agregar_token(tokens, total, tipo,
                              simbolo, numeroLinea, (size_t)(i + 1)) == 0){
                return 0;
            }

            i++;
            continue;
        }

        // Reconocimiento de palabras y numeros (con ':' al final)
        if (isalnum((unsigned char)linea[i]) ||
            linea[i] == '_' || linea[i] == '.'){
            int inicio = i;

            // Avanzamos hasta encontrar el final de la palabra
            while (i < n &&
                  (isalnum((unsigned char)linea[i]) ||
                   linea[i] == '_' || linea[i] == '.')){

                i++;
            }

            // Si termina en ':' (como "inicio:"), se incluye
            if (i<n && linea [i] == ':') {
                i++;
            }


            int longitud = i-inicio;

            // Reservamos memoria para la palabra encontrada
            char *palabra = malloc((longitud+1)*sizeof(char));
            if (palabra == NULL){
                perror("Error al reservar memoria para palabra");
                return 0;
            }

            // Copiamos la palabra
            memcpy(palabra, &linea[inicio], longitud);
            palabra[longitud] = '\0';                   // Y agregamos un '\0'

            // Clasificamos la palabra
            tipo = clasificar_palabra(palabra);

            // Guardamos el token
            if (agregar_token(tokens, total, tipo,
                              palabra, numeroLinea, (size_t)(inicio+1)) == 0){
                                                    // Agregada columna
                free(palabra);
                return 0;
            }

            free(palabra);
            continue;
        }

        // Si el caracter no pertenece a ninguna categoria
        char desconocido[2] = { linea[i], '\0' };
        if (agregar_token(tokens, total, TOKEN_DESCONOCIDO,
                          desconocido, numeroLinea, (size_t)(i+1)) == 0){
            return 0;
        }

        i++;
    }

    // Una vez termina la linea, se emiten su token
    if (agregar_token(tokens, total, TOKEN_FIN_LINEA,
                          "\\n", numeroLinea, (size_t)(n+1)) == 0) {
            return 0;
    }
    
    return 1;
}

// Recibimos todas las lineas que guardo el main en 3aetapa.c
Token *analizar_lineas(char **lineas, int n, int *total){

    Token *tokens = NULL;
    *total = 0;

    // Recorremos todas las lineas del archivo
    for (int i = 0; i < n; i++){

        // Analizamos cada linea individualmente
        if (analizar_linea(lineas[i], i+1, &tokens, total) == 0){
            liberar_tokens(tokens, *total);
            *total = -1;
            return NULL;
        }
    }

    return tokens;
}


// AQUI EMPIEZA LA NUEVA FUNCION
static const char *nombre_token(TipoToken tipo) {
    switch (tipo) {
        case TOKEN_MNEMONICO:       return "MNEMONICO";
        case TOKEN_REGISTRO:        return "REGISTRO";
        case TOKEN_IDENTIFICADOR:   return "IDENTIFICADOR";
        case TOKEN_NUMERO:          return "NUMERO";
        case TOKEN_COMA:            return "COMA";
        case TOKEN_CORCHETE_ABRE:   return "CORCHETE_ABRE";
        case TOKEN_CORCHETE_CIERRA: return "CORCHETE_CIERRA";
        case TOKEN_OPERADOR:        return "OPERADOR";
        case TOKEN_DIRECTIVA:       return "DIRECTIVA";
        case TOKEN_FIN_LINEA:       return "FIN_LINEA";
        default:                    return "DESCONOCIDO";
    }
}

// Imprimimos todos los tokens encontrados
void imprimir_tokens(Token *tokens, int total){

    for (int i = 0; i < total; i++){

        printf("Linea: %2zu | Col %2zu | Tipo: %-15s | Lexema: %s\n",   // Los numeros reservan espacio 
               tokens[i].numeroLinea,                                   // Asigna siempre 2 lugares
               tokens[i].columna,                                       // V  El nombre más largo es de 15
               nombre_token(tokens[i].tipo),                            //    caracteres, y "-" lo alinea a la izquierda
               tokens[i].lexema);                                       // Esta no tiene chiste
    }

    printf("Total de tokens: %d\n", total);
}
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <ctype.h>

#include "lexer.h"

// Toda palabra que encuentra se vuelve minuscula para evitar problemas de mayusculas
static void minusculas(char *palabra){
    // Recorre las palabras de la cadena hasta encontrar '\0'
    for (int i = 0; palabra[i] != '\0'; i++){
        palabra[i] = tolower((unsigned char)palabra[i]);
        // La convierte en minuscula.
        // (unsigned char fuerza a este char a ser positivo, por cosas de caracteres extendidos como la ñ)
    }
}

///// LISTAS PARA GUARDAR LAS PALABRAS RESERVADAS /////////////

// En orden del documento de la profa c:
static const char *registros[] = {          // const ya que se espera que no se modifiquem
    "eax", "ebx", "ecx", "edx",
    "esi", "edi", "esp", "ebp",
    NULL                                    // NULL se usa como fin del array, para los for de las funciones
};                                          // Esto es particularmente util para recorrerla completamente sin lineas raras

static const char *mnemonicos[] = {
    "mov", "lea", "xchg",                   // 3. Movimiento de datos
    "add", "sub", "inc", "dec",             // 4. Operaciones aritméticas
    "xor", "and", "or", "test",             // 5. Operaciones lógicas
    "mul", "imul", "div", "idiv",           // 6. Multiplicación y división
    "cmp",                                  // 7. Comparación
    "push", "pop",                          // 8. Control de pila (Stack)
    "jnz", "jne", "jz", "je", "jle",        // 9. Saltos condicionales
    "jl", "jge", "jg", "jcc",               //      (Jamás habia visto jcc)
    "call", "ret", "jmp",                   // 10. Control de flujo (No hay 11?)
    "movzx", "movsx",                       // 12. Extensión de datos
                                            //      13. Desplazamientos y rotaciones
    "shl", "shr", "sar",                    // 13.1 Desplazamientos lógicos y aritméticos
    "rol", "ror",                           // 13.2 Rotaciones
                                            //      14. Operaciones aritméticas complementarias
    "neg",                                  // 14.1 Negación
    "not",                                  // 14.2 Complemento a uno
    "adc",                                  // 14.3 Suma con acarreo
    "sbb",                                  // 14.4 Resta con préstamos
                                            //      15. Operaciones con cadenas
    "movsb", "movsw", "movsd",              // 15.1 Movimiento de cadenas
    "lodsb", "lodsw", "lodsd",              // 15.2 Carga de cadenas
    "stosb", "stosw", "stosd",              // 15.3 Almacenamiento de cadenas (STOS)
    "cmpsb", "cmpsw", "cmpsd",              // 15.4 Comparación de cadenas
    "rep", "repe", "repz", "repne", "repnz",// 15.5 PREFIJOS DE REPETICIÓN
    NULL    // Preguntame por que puse el comentario
};

static const char *directivas[] = {
    "section", ".data", ".text", ".bss",    // Secciones del programa
    "global", "extern", "equ",              // Declaración de símbolos
    "db", "dw", "dd",                       // Declaración de datos
    "resb", "resw", "resd",                 // Reserva de memoria
    "byte", "word", "dword", "bits",        // Tamaño de los operandos
    NULL    //
};

// Aqui las funciones que buscan si son palabras conocidas
static int es_registro(const char *palabra) {
    for (int i = 0; registros[i] != NULL ; i++) {   // Aquí la razón de que NULL esté en los arreglos
        if (strcmp(palabra, registros[i]) == 0) return 1;   // Si se encuentra, regresa 1
    }
    return 0;                                               // Si no, es 0
}

static int es_mnemonico(const char *palabra) {
    for (int i = 0; mnemonicos[i] != NULL ; i++) {
        if (strcmp(palabra, mnemonicos[i]) == 0) return 1;
    }
    return 0;
}

static int es_directiva(const char *palabra) {
    for (int i = 0; directivas[i] != NULL ; i++) {
        if (strcmp(palabra, directivas[i]) == 0) return 1;
    }
    return 0;
}



// Decidir el tipo de numero (decimal, hexadecimal o binario)
/*  Evalua:
    - Hexadecimal:  prefijo "0x" o sufijo "h"   (Ejemplo: 0xFF o 0FFh respectivamente) 
    - Binario:      prefijo "0b" o sufijo "b"   (Ej. 0b1010 o 1010b resp.)
    - Decimal:      Solo digitos del o al 9      */

// 1. Recibe la palabra y calcula su longitud
static int tipo_numero(char *palabra){
// Durante prueba 1. Imprime 3, es decir token no imrprime o guarda tipo numero, solo detecta que son numeros

    int n = strlen(palabra);

    if (n == 0) return 0; // Comprobar si es cadena vacia 

    // Numeros hexadecimales: 0xFF o 0FFh
    if (n > 1 && ((palabra[0] == '0' && palabra[1] == 'x') ||
                (palabra[n-1] == 'h' && isdigit((unsigned char)palabra[0])))){

        int inicio = 0;
        int fin = n;

        // Si empieza con 0x, ignoramos los primeros dos caracteres
        if (palabra[0] == '0' && palabra[1] == 'x'){
            inicio = 2;
        }
        // Si termina con h, ignoramos el ultimo caracter
        else if (palabra[n-1] == 'h'){
            fin = n-1;
        }

        // Comprobamos que existan digitos
        if (inicio >= fin) return 0;

        // Comprobamos que todos los caracteres sean hexadecimales
        for (int i = inicio; i < fin; i++){
            if (!isxdigit((unsigned char)palabra[i])) return 0;
        }

        return 1;
    }


// Numeros binarios ya se que terminen con b o 0b 
    if (n > 1 && ((palabra[0] == '0' && palabra[1] == 'b') ||
                palabra[n-1] == 'b')){

        int inicio = 0;
        int fin = n;

        // Si empieza con 0b, ignoramos los primeros dos caracteres
        if (palabra[0] == '0' && palabra[1] == 'b'){
            inicio = 2;
        }
        // Si termina con b, ignoramos el ultimo caracter
        else if (palabra[n-1] == 'b'){
            fin = n-1;
        }

        // Comprobamos que existan digitos
        if (inicio >= fin) return 0;

        // Comprobamos que todos los digitos sean 0 o 1
        for (int i = inicio; i < fin; i++){
            if (palabra[i] != '0' && palabra[i] != '1') return 0;
        }

        return 1;
    }

// Numeros decimales
    for (int i = 0; i < n; i++){
        if (!isdigit((unsigned char)palabra[i])) return 0;
    }

    return 1;
}


// Clasificacion del tipo de token al que pertenece la palabra
static TipoToken clasificar_palabra(char *palabra){

    // Reservamos memoria para copiar la palabra
    // El +1 es para guardar tambien el caracter '\0'
    char *copia = malloc((strlen(palabra)+1)*sizeof(char));

    if (copia == NULL){
        perror("Error al reservar memoria para clasificar palabras.");
        return TOKEN_DESCONOCIDO;
    }

    strcpy(copia, palabra);              // Copiamos para no modificar la original

    minusculas(copia);                   // Funcion que hicimos al principio

    // Si no coincide con ninguna de las categorias de abajo,
    // suponemos que es un identificador (una etiqueta, variable, etc.)
    TipoToken tipo = TOKEN_IDENTIFICADOR;

    if      (es_registro(copia) == 1)   tipo = TOKEN_REGISTRO;
    else if (es_mnemonico(copia) == 1)  tipo = TOKEN_MNEMONICO;
    else if (es_directiva(copia) == 1)  tipo = TOKEN_DIRECTIVA;
    else if (tipo_numero(copia) == 1)   tipo = TOKEN_NUMERO;

    free(copia);                         // Ya no necesitamos la copia

    return tipo;                         // Regresamos la categoria encontrada
}

// Prueba 1. Ver que imprime 
// Funcion temporal para comprobar que funciona la clasificacion

/*
mov: 0
eax: 1
section: 8
255: 3
0xFF: 3
1010b: 3
mensaje: 2
MOV: 0
*/ 

/*
Funcion para almacenar los tokens en memoria 
// Por la estructura en lexer. h seria algo asi
token[0]:
mov
tipo = TOKEN_MNEMONICO
numeroLinea = 1
*/

// Prueba 2. Guardar cada palabra que ya clasificamos dentro de un arreglo dinamico de estructuras
// Funcion para guardar los tokens que ya fueron clasificados
static int agregar_token(Token **tokens, int *total,
                         TipoToken tipo, char *palabra,
                         size_t numeroLinea, size_t columna){

    // Reservamos espacio para un token nuevo
    Token *temp = realloc(*tokens, (*total+1)*sizeof(Token));

    if (temp == NULL){
        perror("Error en REALLOC al asignar memoria");
        return 0;
    }

    *tokens = temp;

    // Reservamos memoria para guardar la palabra
    char *lexema = malloc((strlen(palabra)+1)*sizeof(char));

    if (lexema == NULL){
        perror("Error en MALLOC al asignar memoria");
        return 0;
    }

    strcpy(lexema, palabra);

    // Se guardan los datos del token llenando los tres campos que se definio en la estructura de token en lexer.h
    (*tokens)[*total].tipo = tipo;
    (*tokens)[*total].lexema = lexema;
    (*tokens)[*total].numeroLinea = numeroLinea;
    (*tokens)[*total].columna = columna;

    (*total)++;

    return 1;
}

/*
Lexema: mov | Tipo: 0 | Linea: 1
Lexema: eax | Tipo: 1 | Linea: 1
Lexema: , | Tipo: 4 | Linea: 1
Lexema: 15 | Tipo: 3 | Linea: 1
Total de tokens: 4
*/

// Liberamos la memoria utilizada por los tokens
void liberar_tokens(Token *tokens, int total){

    for (int i = 0; i < total; i++){
        free(tokens[i].lexema);
    }

    free(tokens);
}

// Funcion que supuestamente deberia de recorrer caracter por caracter y separar las palabras y los simbolos
// Analiza una linea del archivo caracter por caracter
static int analizar_linea(char *linea, size_t numeroLinea,
                          Token **tokens, int *total){

    int i = 0;
    int n = strlen(linea);

    while (i < n){

        // Ignoramos espacios y tabulaciones
        if (isspace((unsigned char)linea[i])){
            i++;
            continue;
        }

        // Si encontramos un comentario se ignora el resto de la linea
        if (linea[i] == ';'){
            break;
        }

        // Reconocimiento de simbolos
        TipoToken tipo = TOKEN_DESCONOCIDO;

        // Esto fué solo por que tic de que me daba cosa como estaba acomodado jiji
        if      (linea[i] == ',') tipo = TOKEN_COMA;
        else if (linea[i] == '[') tipo = TOKEN_CORCHETE_ABRE;
        else if (linea[i] == ']') tipo = TOKEN_CORCHETE_CIERRA;
        else if (linea[i] == '+' || 
                 linea[i] == '-' ||
                 linea[i] == '*' ||
                 linea[i] == '/') tipo = TOKEN_OPERADOR;

        // Si encontramos un simbolo lo guardamos
        if (tipo != TOKEN_DESCONOCIDO){

            // Combinada esta linea por que es array
            char simbolo[2] = {linea[i], '\0'};

            if (agregar_token(tokens, total, tipo,
                              simbolo, numeroLinea, (size_t)(i + 1)) == 0){
                return 0;
            }

            i++;
            continue;
        }

        // Reconocimiento de palabras y numeros (con ':' al final)
        if (isalnum((unsigned char)linea[i]) ||
            linea[i] == '_' || linea[i] == '.'){
            int inicio = i;

            // Avanzamos hasta encontrar el final de la palabra
            while (i < n &&
                  (isalnum((unsigned char)linea[i]) ||
                   linea[i] == '_' || linea[i] == '.')){

                i++;
            }

            // Si termina en ':' (como "inicio:"), se incluye
            if (i<n && linea [i] == ':') {
                i++;
            }


            int longitud = i-inicio;

            // Reservamos memoria para la palabra encontrada
            char *palabra = malloc((longitud+1)*sizeof(char));
            if (palabra == NULL){
                perror("Error al reservar memoria para palabra");
                return 0;
            }

            // Copiamos la palabra
            memcpy(palabra, &linea[inicio], longitud);
            palabra[longitud] = '\0';                   // Y agregamos un '\0'

            // Clasificamos la palabra
            tipo = clasificar_palabra(palabra);

            // Guardamos el token
            if (agregar_token(tokens, total, tipo,
                              palabra, numeroLinea, (size_t)(inicio+1)) == 0){
                                                    // Agregada columna
                free(palabra);
                return 0;
            }

            free(palabra);
            continue;
        }

        // Si el caracter no pertenece a ninguna categoria
        char desconocido[2] = { linea[i], '\0' };
        if (agregar_token(tokens, total, TOKEN_DESCONOCIDO,
                          desconocido, numeroLinea, (size_t)(i+1)) == 0){
            return 0;
        }

        i++;
    }

    // Una vez termina la linea, se emiten su token
    if (agregar_token(tokens, total, TOKEN_FIN_LINEA,
                          "\\n", numeroLinea, (size_t)(n+1)) == 0) {
            return 0;
    }
    
    return 1;
}

/*
Prueba 3: Ver que si funcione funcion analizar_linea
*/
/*Lexema: mov | Tipo: 0 | Linea: 1
Lexema: eax | Tipo: 1 | Linea: 1
Lexema: , | Tipo: 4 | Linea: 1
Lexema: [ | Tipo: 5 | Linea: 1
Lexema: ebp | Tipo: 1 | Linea: 1
Lexema: - | Tipo: 7 | Linea: 1
Lexema: 4 | Tipo: 3 | Linea: 1
Lexema: ] | Tipo: 6 | Linea: 1
Total de tokens: 8
*/

// Recibimos todas las lineas que guardo el main en 3aetapa.c
Token *analizar_lineas(char **lineas, int n, int *total){

    Token *tokens = NULL;
    *total = 0;

    // Recorremos todas las lineas del archivo
    for (int i = 0; i < n; i++){

        // Analizamos cada linea individualmente
        if (analizar_linea(lineas[i], i+1, &tokens, total) == 0){
            liberar_tokens(tokens, *total);
            *total = -1;
            return NULL;
        }
    }

    return tokens;
}


// AQUI EMPIEZA LA NUEVA FUNCION
static const char *nombre_token(TipoToken tipo) {
    switch (tipo) {
        case TOKEN_MNEMONICO:       return "MNEMONICO";
        case TOKEN_REGISTRO:        return "REGISTRO";
        case TOKEN_IDENTIFICADOR:   return "IDENTIFICADOR";
        case TOKEN_NUMERO:          return "NUMERO";
        case TOKEN_COMA:            return "COMA";
        case TOKEN_CORCHETE_ABRE:   return "CORCHETE_ABRE";
        case TOKEN_CORCHETE_CIERRA: return "CORCHETE_CIERRA";
        case TOKEN_OPERADOR:        return "OPERADOR";
        case TOKEN_DIRECTIVA:       return "DIRECTIVA";
        case TOKEN_FIN_LINEA:       return "FIN_LINEA";
        default:                    return "DESCONOCIDO";
    }
}

// Imprimimos todos los tokens encontrados
void imprimir_tokens(Token *tokens, int total){

    for (int i = 0; i < total; i++){

        printf("Linea: %2zu | Col %2zu | Tipo: %-15s | Lexema: %s\n",   // Los numeros reservan espacio 
               tokens[i].numeroLinea,                                   // Asigna siempre 2 lugares
               tokens[i].columna,                                       // V  El nombre más largo es de 15
               nombre_token(tokens[i].tipo),                            //    caracteres, y "-" lo alinea a la izquierda
               tokens[i].lexema);                                       // Esta no tiene chiste
    }

    printf("Total de tokens: %d\n", total);
}
