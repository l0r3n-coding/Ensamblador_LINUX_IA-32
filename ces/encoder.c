// CODIFICADOR: Genera los bytes de código máquina
// De parser.h se usara estructura: Instruccion

#include <stdio.h>
#include <string.h>
#include <stdlib.h>
#include <stdint.h> 
#include <ctype.h> 

#include "encoder.h"

// Codificacion de REGISTROS
static const char *registros[] = { // ORDENADPS DE ACUERDO CON SU CODIGO BINARIO
    "EAX", "ECX", "EDX", "EBX",
    "ESP", "EBP", "ESI", "EDI",
    NULL
};

// Funcion para obtener el binario de un registro
int codigo_registro(const char *registro){

    for (int i = 0; registros[i] != NULL; i++){

        if (strcmp(registro, registros[i]) == 0){ // Si registro analizado es igual a alguno de la lista registros
            return i;
        }
    }

    // Si no existe el registro
    return -1;
}
// En C, un número entero ya se almacena en binario. 
// No necesitamos convertirlo manualmente a una cadena de ceros y unos. xd. No lo sabia

long convertir_inmediato(const char *numero){ // Comvierte una cadena de caract. a un #

    int longitud = strlen(numero); // 1. Obtiene longitud

    if (longitud == 0){ // 2. Comprueba no este vacia
        return 0;
    }

    char ultimo = numero[longitud - 1]; // Obtiene ultimo caract. de la cadena PARA VER SI TIENE SUFIJO

// CADA IF CHECA UN TIPO DE SIST. NUMERICO DIFERENTE

    // Prefijo hexadecimal: 0xFF
    if (numero[0] == '0' &&
        (numero[1] == 'x' || numero[1] == 'X')){

// COMANDO strol: De string to long. Convierte una cadena de texto en un número entero largo 
//                                            según una base numérica específica            
        return strtol(numero + 2, NULL, 16); // strtol(cadena, endptr, base);
/*                    numero + 2 : omite los primeros dos caracteres de la cadena (0x)
                      NULL : indica que no nos interesa saber en qué carácter terminó la conversion
                        ya que ENDPTR avisa dónde se detuvo al leer el número, en este caso la base numerica
                      16: indica que el numero esta escrito en base hexadecimal */

    }

    // Prefijo binario: 0b1010
    if (numero[0] == '0' &&
        (numero[1] == 'b' || numero[1] == 'B')){

        return strtol(numero + 2, NULL, 2);
    }

    // NUEVO: Sufijo hexadecimal
    if (ultimo == 'h' || ultimo == 'H'){

        return strtol(numero, NULL, 16);
    }

    // NUEVO: Sufijo binario
    if (ultimo == 'b' || ultimo == 'B'){

        return strtol(numero, NULL, 2);
    }

    // Decimal
    return strtol(numero, NULL, 10);
}

// FUNCION 3: Little Endian

void escribir_little_endian(uint32_t numero, uint8_t *bytes){ // No devuelve nada, modifica el arreglo recibido

    for (int i = 0; i < 4; i++){ // REPITE 4 VECES: 1 por cada byte de #

        // Guarda byte extraido en el arreglo, va guardando conj. de 8 bits por cada iteracion
        bytes[i] = (numero >> (8 * i)) & 0xFF; // Desplaza los bits del # hacia la derecha en multiplos de 8
                                               // Primero 0 bits, luego 8, 16, 24

        /* >> es el operador de desplazamiento a la derecha (right shift) a nivel de bits.
           >> (8 * i): desplaza los bits hacia la derecha para colocar el byte que queremos extraer al final
           & 0xFF: almacena únicamente los últimos ocho bits y elimina los demás  '

Número:    10110010 10100110
0xFF:      00000000 11111111
           ----------------
Resultado: 00000000 10100110 */ 
                                                 
    }
}

// FUNCION 4: Obtener opcode MOV registro, inmediato
int opcode_mov_inmediato(const char *registro){ 

    // Obtener el codigo del registro
    int rd = codigo_registro(registro); // llama funcion codigo_registro para obtener su cod.numerico y lo guarda rd

    // Verificar que exista el registro
    if (rd == -1){
        return -1;
    }

    // Opcode base de MOV + codigo del registro (rd)
    return 0xB8 + rd; // Al sumarlos, obtenemos el opcode específico para ese registro
}

// FUNCION 5: Construir el byte ModR/M

// uint8_t: tipo de dato en C que permite almacenar un número entero sin signo de exactamente 8 bits (1 byte).
uint8_t construir_modrm(uint8_t mod, uint8_t reg, uint8_t rm){

    return (mod << 6) | (reg << 3) | rm; // une tres valores en un solo byte de 8 bits, 
                                         // colocando cada uno en su posición correspondiente
/* Ej: mod : 00000011 → 11000000
       reg : 00000011 → 00011000
       rm  : 00000010
       11  |   011  | 010
    2 bits + 3 bits + 3 bits = 8 bits
*/

}

// FUNCION 6: Codificar MOV registro, inmediato
// Se encarga de generar el código máquina completo de una instrucción MOV
                                                // Recibe 3 parametros
int codificar_mov_reg_imm(const char *registro, // Nombre del registro de destino  
                         const char *inmediato, // El valor inmediato como cadena de caracteres
                         uint8_t *bytes){       // Arreglo donde se almacenará el código máquina

    // Obtener el opcode que corresponde al registro
    int opcode = opcode_mov_inmediato(registro);

    // Verificar que el registro exista, si no termina la funcion
    if (opcode == -1){
        return -1;
    }

    // Convertir el inmediato a un numero
    uint32_t valor = (uint32_t)convertir_inmediato(inmediato);

    // Guardar el opcode
    bytes[0] = opcode;

    // Guardar el inmediato en Little Endian
    escribir_little_endian(valor, bytes + 1);

    // Devuelve 5, cantidad de bytes generados
    return 5;
}
/*
Obtener opcode (funcion 4):           BB
Convertir inmediato a # (funcion 2):  0000000F
Little Endian (funcion 3):            0F 00 00 00

Codigo maquina completo:

    BB       0F       00       00       00
 bytes[0] bytes[1] bytes[2] bytes[3] bytes[4]
 |------| |-------------------------------|
  Opcode        Inmediato (32 bits)
*/

// FUNCION 7: Codificar MOV registro, registro
                                            // Recibe:
int codificar_mov_reg_reg(const char *destino, // Nombre del regisstro de destino
                         const char *fuente,   // Nombre de registro de origen
                         uint8_t *bytes){      // Arreglo donde se almacenara cod. maq. 

    // Obtener los codigos numericos de los registros - Funcion 1
    int rd = codigo_registro(destino);
    int rs = codigo_registro(fuente);

    // Validar los registros
    if (rd == -1 || rs == -1){
        return -1;
    }

    // Guardar el opcode
    bytes[0] = 0x89;

    // Construir y guardar el ModR/M
    bytes[1] = construir_modrm(3, rs, rd);

    // Cantidad de bytes generados
    return 2;
}
/*
Registro destino EAX (funcion 1): 0
Registro origen EBX (funcion 1):  3
Opcode:                          89

Construir ModR/M (funcion 5):

 MOD     REG     R/M
  11     011     000

ModR/M = 11011000 = D8

Codigo maquina completo:

    89       D8
 bytes[0] bytes[1]
 |------| |------|
  Opcode   ModR/M
*/

// FUNCION 8: Codificar ADD, SUB y CMP
// Variante: registro, registro
int codificar_operacion_reg_reg(const char *mnemonico, // mnemonico
                               const char *destino, // registro de destino
                               const char *fuente, // registro de origen
                               uint8_t *bytes){ // arreglo donde sse guardara cod.maq.

    int rd = codigo_registro(destino);
    int rs = codigo_registro(fuente);

    // Validar registros
    if (rd == -1 || rs == -1){
        return -1;
    }

    // Seleccionar opcode
    if (strcmp(mnemonico, "ADD") == 0){
        bytes[0] = 0x01;
    }
    else if (strcmp(mnemonico, "SUB") == 0){
        bytes[0] = 0x29;
    }
    else if (strcmp(mnemonico, "CMP") == 0){
        bytes[0] = 0x39;
    }
    else{
        return -1;
    }

    // Construir ModR/M
    bytes[1] = construir_modrm(3, rs, rd); // Indica que ambos operandos son registros mediante MOD = 3

    // Cantidad de bytes generados
    return 2;
}

/*
Registro destino EAX (funcion 1): 0
Registro origen EBX (funcion 1):  3
Opcode de ADD:                   01

Construir ModR/M (funcion 5):

 MOD     REG     R/M
  11     011     000

ModR/M = 11011000 = D8

Codigo maquina completo:

    01       D8
 bytes[0] bytes[1]
 |------| |------|
  Opcode   ModR/M
*/

// FUNCION 9: Codificar ADD, SUB y CMP
// Variante: registro, inmediato

int codificar_operacion_reg_imm(const char *mnemonico,
                               const char *destino,
                               const char *inmediato,
                               uint8_t *bytes){

    int rd = codigo_registro(destino);

    // Validar registro
    if (rd == -1){
        return -1;
    }

    int extension; // Aqui las tres instrucciones utilizan el mismo opcode 0x81, 
                   // necesitamos otra forma de diferenciarlas. Tons utilizamos la variable extension

    // Determinar extension del opcode
    if (strcmp(mnemonico, "ADD") == 0){
        extension = 0;
    }
    else if (strcmp(mnemonico, "SUB") == 0){
        extension = 5;
    }
    else if (strcmp(mnemonico, "CMP") == 0){
        extension = 7;
    }
    else{
        return -1;
    }

    // Convertir inmediato
    uint32_t valor = (uint32_t)convertir_inmediato(inmediato);

    // Guardar opcode
    bytes[0] = 0x81;

    // Construir ModR/M
    bytes[1] = construir_modrm(3, extension, rd);

    // Guardar inmediato
    escribir_little_endian(valor, bytes + 2);

    // Cantidad de bytes generados
    return 6;
}

/*
Registro destino EAX (funcion 1): 0
Opcode:                          81
Extension de ADD:                0

Construir ModR/M (funcion 5):

 MOD     REG     R/M
  11     000     000

ModR/M = 11000000 = C0

Convertir inmediato (funcion 2): 00000014
Little Endian (funcion 3):       14 00 00 00

Codigo maquina completo:

    81       C0       14       00       00       00
 bytes[0] bytes[1] bytes[2] bytes[3] bytes[4] bytes[5]
 |------| |------| |-------------------------------|
  Opcode   ModR/M        Inmediato (32 bits)
*/

// FUNCION 10: Codificar PUSH y POP

int codificar_push_pop(const char *mnemonico,
                       const char *registro,
                       uint8_t *bytes){

    // Obtener codigo del registro
    int rd = codigo_registro(registro);

    // Validar registro
    if (rd == -1){
        return -1;
    }

    // Seleccionar instruccion
    if (strcmp(mnemonico, "PUSH") == 0){

        bytes[0] = 0x50 + rd;

    /*
    Registro EBP (funcion 1): 5
    Opcode base de PUSH:     50
    Opcode resultante:       50 + 5 = 55

    Codigo maquina completo:

        55
    bytes[0]
    |------|
    Opcode
    */

    }
    else if (strcmp(mnemonico, "POP") == 0){

        bytes[0] = 0x58 + rd;
    
    /*
    Registro EBX (funcion 1): 3
    Opcode base de POP:      58
    Opcode resultante:       58 + 3 = 5B

    Codigo maquina completo:

        5B
    bytes[0]
    |------|
    Opcode
    */

    }
    else{
        return -1;
    }

    // Cantidad de bytes generados
    return 1;
}


// FUNCION 11: Codificar RET

int codificar_ret(uint8_t *bytes){

    // Opcode fijo de RET
    bytes[0] = 0xC3;

    // Cantidad de bytes generados
    return 1;
}
/*
Instruccion: RET
Opcode:      C3

Codigo maquina completo:

    C3
 bytes[0]
 |------|
  Opcode
*/


// FUNCION 12: Codificar MOV registro, memoria
// Ejemplo: MOV EAX, [EBX]

int codificar_mov_reg_mem(const char *destino,
                         const char *base,
                         uint8_t *bytes){

    // Obtener codigos de los registros
    int rd = codigo_registro(destino);
    int rb = codigo_registro(base);

    // Validar registros
    if (rd == -1 || rb == -1){
        return -1;
    }

    // Comprueba si el registro base es ESP O EBP. Tratamiento especial tons regresa -1. 
    if (rb == 4 || rb == 5){
        return -1;
    }

    // Opcode MOV registro, memoria
    bytes[0] = 0x8B;

    // Construir ModR/M
    bytes[1] = construir_modrm(0, rd, rb);

    // Cantidad de bytes generados
    return 2;
}

/*
Registro destino EAX (funcion 1): 0
Registro base EBX (funcion 1):    3
Opcode:                          8B

Construir ModR/M (funcion 5):

 MOD     REG     R/M
  00     000     011

ModR/M = 00000011 = 03

Codigo maquina completo:

    8B       03
 bytes[0] bytes[1]
 |------| |------|
  Opcode   ModR/M
*/


// FUNCION 13: Codificar MOV memoria, registro
// Ejemplo: MOV [EBX], EAX

int codificar_mov_mem_reg(const char *base, // registro base-contiene la direccion de memoria
                         const char *fuente,
                         uint8_t *bytes){

    int rb = codigo_registro(base);
    int rs = codigo_registro(fuente);

    // Validar registros
    if (rb == -1 || rs == -1){
        return -1;
    }

    // Casos especiales ESP P EBP
    if (rb == 4 || rb == 5){
        return -1;
    }

    // Opcode MOV memoria, registro
    bytes[0] = 0x89;

    // Construir ModR/M
    bytes[1] = construir_modrm(0, rs, rb);

    return 2;
}
/*
Registro base EBX (funcion 1):   3
Registro origen EAX (funcion 1): 0
Opcode:                         89

Construir ModR/M (funcion 5):

 MOD     REG     R/M
  00     000     011

ModR/M = 00000011 = 03

Codigo maquina completo:

    89       03
 bytes[0] bytes[1]
 |------| |------|
  Opcode   ModR/M
*/

// FUNCION 14: MOV registro, memoria con desplazamiento

int codificar_mov_reg_mem_disp(const char *destino,
                              const char *base,
                              int32_t desplazamiento,
                              uint8_t *bytes){

    // Obtener codigos de los registros
    int rd = codigo_registro(destino);
    int rb = codigo_registro(base);

    // Validar registros
    if (rd == -1 || rb == -1){
        return -1;
    }

    // ESP requiere SIB (pendiente)
    if (rb == 4){
        return -1;
    }

    // Guardar opcode
    bytes[0] = 0x8B;

    // Después comprueba el tamaño del desplazamiento
    // Desplazamiento de 8 bits
    if (desplazamiento >= -128 &&  // Esta entre -128 y 127
        desplazamiento <= 127){

        bytes[1] = construir_modrm(1, rd, rb); // Construye el byte ModR/M utilizando MOD = 1

        bytes[2] = (uint8_t)desplazamiento; // Almacena el desplazamiento directamente en bytes[2]

        return 3;
    }

    // Desplazamiento de 32 bits
    else{

        bytes[1] = construir_modrm(2, rd, rb); // Construye el byte ModR/M utilizando MOD = 2.

        escribir_little_endian(
            (uint32_t)desplazamiento, bytes + 2);// Utiliza la función 3 para almacenar el desplazamiento en Little Endian,
                                                              // comenzando desde bytes[2]
        return 6;
    }
}

/*
Registro destino EAX (funcion 1): 0
Registro base EBP (funcion 1):    5
Desplazamiento:                  -4
Opcode:                          8B

Construir ModR/M (funcion 5):

 MOD     REG     R/M
  01     000     101

ModR/M = 01000101 = 45

Desplazamiento de 8 bits:
-4 = 11111100 = FC (complemento a 2)

Codigo maquina completo:

    8B       45       FC
 bytes[0] bytes[1] bytes[2]
 |------| |------| |------|
  Opcode   ModR/M   Desp.
*/

// FUNCION 15: MOV memoria con desplazamiento, registro
// MOV [EBP-8], EBX
int codificar_mov_mem_disp_reg(const char *base,
                              int32_t desplazamiento,
                              const char *fuente,
                              uint8_t *bytes){

    int rb = codigo_registro(base);
    int rs = codigo_registro(fuente);

    // Validar registros
    if (rb == -1 || rs == -1){
        return -1;
    }

    // ESP requiere SIB
    if (rb == 4){
        return -1;
    }

    // Opcode
    bytes[0] = 0x89;

    // Desplazamiento de 8 bits
    if (desplazamiento >= -128 &&
        desplazamiento <= 127){

        bytes[1] = construir_modrm(1, rs, rb);

        bytes[2] = (uint8_t)desplazamiento;

        return 3;
    }

    // Desplazamiento de 32 bits
    else{

        bytes[1] = construir_modrm(2, rs, rb);

        escribir_little_endian(
            (uint32_t)desplazamiento, bytes + 2
        );

        return 6;
    }
}

// FUNCION 16: Construir el byte SIB
// MOV EAX, [EBX + ECX*4]
uint8_t construir_sib(uint8_t ss,
                      uint8_t index,
                      uint8_t base){

    return (ss << 6) | (index << 3) | base; // SIB DIVIDIDO EN 3

// Funcion parecida a construir_modrm
}
/*
Expresion: [EBX + ECX*4]

Escala 4:                        2
Registro indice ECX (funcion 1): 1
Registro base EBX (funcion 1):   3

Construir SIB:

 SCALE   INDEX   BASE
   10     001     011

Desplazamiento de bits:

ss << 6:     10000000
index << 3:  00001000
base:        00000011
             --------
Resultado:   10001011

Byte SIB = 10001011 = 8B
*/

// FUNCION 17: MOV registro, memoria con SIB
// MOV EAX, [EBX + ECX*4 + 8]

int codificar_mov_reg_mem_sib(const char *destino,
                             const char *base,
                             const char *indice,
                             int escala,
                             int32_t desplazamiento,
                             uint8_t *bytes){

    int rd = codigo_registro(destino);
    int rb = codigo_registro(base);

    // Validar destino y base
    if (rd == -1 || rb == -1){
        return -1;
    }

    // Por defecto, no existe indice
    int ri = 4;

    if (indice != NULL){

        ri = codigo_registro(indice);

        // ESP no puede utilizarse como indice
        if (ri == -1 || ri == 4){
            return -1;
        }
    }

    // Convertir escala real a codigo SS
    int ss;

    switch (escala){

        case 1: ss = 0; break;
        case 2: ss = 1; break;
        case 4: ss = 2; break;
        case 8: ss = 3; break;

        default: return -1;
    }

    // Sin indice, utilizar escala 1
    if (indice == NULL){
        ss = 0;
    }

    // Determinar MOD
    int mod;

    if (desplazamiento == 0 && rb != 5){

        mod = 0;

    }
    else if (desplazamiento >= -128 &&
             desplazamiento <= 127){

        mod = 1;

    }
    else{

        mod = 2;
    }

    // Opcode
    bytes[0] = 0x8B;

    // ModR/M: R/M = 4 indica que existe SIB
    bytes[1] = construir_modrm(mod, rd, 4);

    // Byte SIB
    bytes[2] = construir_sib(ss, ri, rb);

    // Sin desplazamiento
    if (mod == 0){
        return 3;
    }

    // Desplazamiento de 8 bits
    if (mod == 1){

        bytes[3] = (uint8_t)desplazamiento;

        return 4;
    }

    // Desplazamiento de 32 bits
    escribir_little_endian(
        (uint32_t)desplazamiento, bytes + 3
    );

    return 7;
}

// FUNCION 18: MOV memoria con SIB, registro
// MOV [EBX + ECX*4 + 8], EAX // SOLO CAMBIA EL OPCODE
int codificar_mov_mem_sib_reg(const char *base,
                             const char *indice,
                             int escala,
                             int32_t desplazamiento,
                             const char *fuente,
                             uint8_t *bytes){

    // Reutilizar la funcion anterior
    int cantidad = codificar_mov_reg_mem_sib(
        fuente,
        base,
        indice,
        escala,
        desplazamiento,
        bytes
    );

    // Verificar que la codificacion sea valida
    if (cantidad == -1){
        return -1;
    }

    // Cambiar el opcode para escribir en memoria
    bytes[0] = 0x89;

    return cantidad;
}
/*
Registro origen EAX (funcion 1): 0
Registro base EBX (funcion 1):   3
Registro indice ECX (funcion 1): 1
Escala:                         4
Codigo de escala:               2
Desplazamiento:                 8

Construir ModR/M (funcion 5):

 MOD     REG     R/M
  01     000     100

ModR/M = 01000100 = 44

Construir SIB (funcion 16):

 SCALE   INDEX   BASE
   10     001     011

SIB = 10001011 = 8B

Codigo obtenido de la funcion 17:
8B 44 8B 08

Reemplazar opcode:
89 44 8B 08

Codigo maquina completo:

    89       44       8B       08
 bytes[0] bytes[1] bytes[2] bytes[3]
 |------| |------| |------| |------|
  Opcode   ModR/M    SIB      Desp.
*/

// AQui no se qpd literal fue copy paste, ahorita lo checo, necesito checar teoria
// FUNCION 19: Interpretar operandos de memoria
int interpretar_memoria(const char *expresion,
                        Memoria *memoria){

    // Inicializar estructura
    memoria->base[0] = '\0';
    memoria->indice[0] = '\0';
    memoria->escala = 1;
    memoria->desplazamiento = 0;

    int i = 0;

    // 1. Obtener registro base
    while (isalpha((unsigned char)expresion[i])){

        if (i >= 3){
            return -1;
        }

        memoria->base[i] = toupper(
            (unsigned char)expresion[i]
        );

        i++;
    }

    memoria->base[i] = '\0';

    // Validar registro base
    if (codigo_registro(memoria->base) == -1){
        return -1;
    }

    // Si solo existe registro base
    if (expresion[i] == '\0'){
        return 1;
    }

    // 2. Obtener registro indice (si existe)
    if (expresion[i] == '+' &&
        isalpha((unsigned char)expresion[i + 1])){

        i++;

        int j = 0;

        while (isalpha((unsigned char)expresion[i])){

            if (j >= 3){
                return -1;
            }

            memoria->indice[j] = toupper(
                (unsigned char)expresion[i]
            );

            i++;
            j++;
        }

        memoria->indice[j] = '\0';

        // Validar registro indice
        int ri = codigo_registro(memoria->indice);

        if (ri == -1 || ri == 4){
            return -1;
        }

        // 3. Obtener escala (si existe)
        if (expresion[i] == '*'){

            i++;

            switch (expresion[i]){

                case '1': memoria->escala = 1; break;
                case '2': memoria->escala = 2; break;
                case '4': memoria->escala = 4; break;
                case '8': memoria->escala = 8; break;

                default: return -1;
            }

            i++;
        }
    }

    // Si no existe desplazamiento
    if (expresion[i] == '\0'){
        return 1;
    }

    // 4. Obtener signo del desplazamiento
    int signo;

    if (expresion[i] == '+'){
        signo = 1;
    }
    else if (expresion[i] == '-'){
        signo = -1;
    }
    else{
        return -1;
    }

    i++;

    // Validar inicio del numero
    if (!isdigit((unsigned char)expresion[i])){
        return -1;
    }

    // Convertir desplazamiento
    memoria->desplazamiento =
        signo * convertir_inmediato(expresion + i);

    return 1;
}

// FUNCION 20: Codificar automaticamente MOV registro, memoria

int codificar_mov_reg_mem_auto(const char *destino,
                              const char *expresion,
                              uint8_t *bytes){

    Memoria memoria;

    // Interpretar operando de memoria
    if (interpretar_memoria(expresion, &memoria) == -1){
        return -1;
    }

    // Obtener codigo del registro base
    int rb = codigo_registro(memoria.base);

    // Caso 1: Requiere SIB
    if (memoria.indice[0] != '\0' || rb == 4){

        const char *indice = NULL;

        if (memoria.indice[0] != '\0'){
            indice = memoria.indice;
        }

        return codificar_mov_reg_mem_sib(
            destino,
            memoria.base,
            indice,
            memoria.escala,
            memoria.desplazamiento,
            bytes
        );
    }

    // Caso 2: Requiere desplazamiento
    if (memoria.desplazamiento != 0 || rb == 5){

        return codificar_mov_reg_mem_disp(
            destino,
            memoria.base,
            memoria.desplazamiento,
            bytes
        );
    }

    // Caso 3: Solo registro base
    return codificar_mov_reg_mem(
        destino,
        memoria.base,
        bytes
    );
}

// FUNCION 21: Codificar automaticamente MOV memoria, registro

int codificar_mov_mem_reg_auto(const char *expresion,
                              const char *fuente,
                              uint8_t *bytes){

    Memoria memoria;

    // Interpretar operando de memoria
    if (interpretar_memoria(expresion, &memoria) == -1){
        return -1;
    }

    // Obtener codigo del registro base
    int rb = codigo_registro(memoria.base);

    // Caso 1: Requiere SIB
    if (memoria.indice[0] != '\0' || rb == 4){

        const char *indice = NULL;

        if (memoria.indice[0] != '\0'){
            indice = memoria.indice;
        }

        return codificar_mov_mem_sib_reg(
            memoria.base,
            indice,
            memoria.escala,
            memoria.desplazamiento,
            fuente,
            bytes
        );
    }

    // Caso 2: Requiere desplazamiento
    if (memoria.desplazamiento != 0 || rb == 5){

        return codificar_mov_mem_disp_reg(
            memoria.base,
            memoria.desplazamiento,
            fuente,
            bytes
        );
    }

    // Caso 3: Solo registro base
    return codificar_mov_mem_reg(
        memoria.base,
        fuente,
        bytes
    );
}

bool codificar_instruccion(const Instruccion *inst, CodigoMaquina *codigo) {
    if (inst == NULL || codigo == NULL) return false;

    memset(codigo, 0, sizeof(CodigoMaquina));

    // Líneas vacías, comentarios, etiquetas solas o directivas (ej. BITS 32) no generan bytes
    if (inst->esVacia || inst->esDirectiva) {
        codigo->longitud = 0;
        return true;
    }

    int bytes_generados = -1;

    // 1. Instrucciones de 0 operandos (ej. RET)
    if (inst->cantidadOperandos == 0) {
        if (strcmp(inst->mnemonico, "RET") == 0) {
            bytes_generados = codificar_ret(codigo->bytes);
        }
    }
    // 2. Instrucciones de 1 operando (ej. PUSH EAX, POP EBX)
    else if (inst->cantidadOperandos == 1) {
        const Operando *op0 = &inst->operandos[0];

        if ((strcmp(inst->mnemonico, "PUSH") == 0 || strcmp(inst->mnemonico, "POP") == 0) &&
            op0->tipo == OPERANDO_REGISTRO) {
            bytes_generados = codificar_push_pop(inst->mnemonico, op0->valor, codigo->bytes);
        }
        else if (op0->tipo == OPERANDO_ETIQUETA) {
            size_t offset = 0;
            bytes_generados = codificar_salto(inst->mnemonico, codigo->bytes, &offset);
            if (bytes_generados > 0) {
                codigo->requiereParchado = true;
                codigo->offsetDesplazamiento = offset;
                snprintf(codigo->etiquetaDestino, sizeof(codigo->etiquetaDestino), "%s", op0->valor);
            }
        }
    }
    // 3. Instrucciones de 2 operandos (Destino = operandos[0], Fuente = operandos[1])
    else if (inst->cantidadOperandos == 2) {
        const Operando *dst = &inst->operandos[0];
        const Operando *src = &inst->operandos[1];

        if (strcmp(inst->mnemonico, "MOV") == 0) {
            if (dst->tipo == OPERANDO_REGISTRO && src->tipo == OPERANDO_INMEDIATO) {
                bytes_generados = codificar_mov_reg_imm(dst->valor, src->valor, codigo->bytes);
            }
            else if (dst->tipo == OPERANDO_REGISTRO && src->tipo == OPERANDO_REGISTRO) {
                bytes_generados = codificar_mov_reg_reg(dst->valor, src->valor, codigo->bytes);
            }
            else if (dst->tipo == OPERANDO_REGISTRO && src->tipo == OPERANDO_MEMORIA) {
                bytes_generados = codificar_mov_reg_mem_auto(dst->valor, src->valor, codigo->bytes);
            }
            else if (dst->tipo == OPERANDO_MEMORIA && src->tipo == OPERANDO_REGISTRO) {
                bytes_generados = codificar_mov_mem_reg_auto(dst->valor, src->valor, codigo->bytes);
            }
        }
        else if (strcmp(inst->mnemonico, "ADD") == 0 ||
                 strcmp(inst->mnemonico, "SUB") == 0 ||
                 strcmp(inst->mnemonico, "CMP") == 0) {
            if (dst->tipo == OPERANDO_REGISTRO && src->tipo == OPERANDO_REGISTRO) {
                bytes_generados = codificar_operacion_reg_reg(inst->mnemonico, dst->valor, src->valor, codigo->bytes);
            }
            else if (dst->tipo == OPERANDO_REGISTRO && src->tipo == OPERANDO_INMEDIATO) {
                bytes_generados = codificar_operacion_reg_imm(inst->mnemonico, dst->valor, src->valor, codigo->bytes);
            }
        }
    }

    if (bytes_generados < 0) {
        printf("Error de codificacion (Linea %zu): instruccion '%s' o combinacion de operandos no soportada.\n",
               inst->numeroLinea, inst->mnemonico);
        return false;
    }

    codigo->longitud = (size_t)bytes_generados;
    return true;
}

/* Codifica JMP rel32 (5 bytes) y saltos condicionales Jcc rel32 (6 bytes)
 * dejando el campo de desplazamiento en 0x00 0x00 0x00 0x00 para backpatching. */
int codificar_salto(const char *mnemonico, uint8_t *bytes, size_t *offset_disp) {
    if (strcmp(mnemonico, "JMP") == 0) {
        bytes[0] = 0xE9;
        escribir_little_endian(0, bytes + 1);
        *offset_disp = 1;
        return 5;
    }

    uint8_t opcode_cc = 0;
    if      (strcmp(mnemonico, "JE")  == 0 || strcmp(mnemonico, "JZ")  == 0) opcode_cc = 0x84;
    else if (strcmp(mnemonico, "JNE") == 0 || strcmp(mnemonico, "JNZ") == 0) opcode_cc = 0x85;
    else if (strcmp(mnemonico, "JL")  == 0)                                  opcode_cc = 0x8C;
    else if (strcmp(mnemonico, "JGE") == 0)                                  opcode_cc = 0x8D;
    else if (strcmp(mnemonico, "JLE") == 0)                                  opcode_cc = 0x8E;
    else if (strcmp(mnemonico, "JG")  == 0)                                  opcode_cc = 0x8F;
    else return -1;

    bytes[0] = 0x0F;
    bytes[1] = opcode_cc;
    escribir_little_endian(0, bytes + 2);
    *offset_disp = 2;
    return 6;
}

void imprimir_codigo_hexadecimal(const CodigoMaquina *codigo) {
    for (size_t i = 0; i < codigo->longitud; i++) {
        printf("%02X ", codigo->bytes[i]);
    }
    printf("\n");
}