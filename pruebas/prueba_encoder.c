#include <stdio.h>
#include "encoder.h"

int main(){

    // PRUEBA 1: Obtener el codigo de los registros

    printf("=== PRUEBA 1 ===\n");

    printf("EAX: %d\n", codigo_registro("EAX"));
    printf("ECX: %d\n", codigo_registro("ECX"));
    printf("EDX: %d\n", codigo_registro("EDX"));
    printf("EBX: %d\n", codigo_registro("EBX"));
    printf("ESP: %d\n", codigo_registro("ESP"));
    printf("EBP: %d\n", codigo_registro("EBP"));
    printf("ESI: %d\n", codigo_registro("ESI"));
    printf("EDI: %d\n", codigo_registro("EDI"));

    // Prueba con un registro inexistente
    printf("EXX: %d\n", codigo_registro("EXX"));


    // PRUEBA 2: Visualizar el codigo en binario

    printf("\n=== PRUEBA 2 ===\n");

    int codigo = codigo_registro("EBX");

    printf("Registro: EBX\n");
    printf("Decimal: %d\n", codigo);
    printf("Hexadecimal: %X\n", codigo);

    printf("Binario: ");

    for (int i = 2; i >= 0; i--){
        printf("%d", (codigo >> i) & 1);
    }

    printf("\n");

    // PRUEBA 3: Conversion de operandos inmediatos

    printf("\n=== PRUEBA 3 ===\n");

    printf("15: %ld\n", convertir_inmediato("15"));
    printf("0xFF: %ld\n", convertir_inmediato("0xFF"));
    printf("0x10: %ld\n", convertir_inmediato("0x10"));
    printf("0b1010: %ld\n", convertir_inmediato("0b1010"));
    printf("0b1111: %ld\n", convertir_inmediato("0b1111"));

    // PRUEBA 4: Numeros con sufijos

    printf("\n=== PRUEBA 4 ===\n");

    printf("0FFh: %ld\n", convertir_inmediato("0FFh"));
    printf("20h: %ld\n", convertir_inmediato("20h"));
    printf("0FFH: %ld\n", convertir_inmediato("0FFH"));
    printf("1010b: %ld\n", convertir_inmediato("1010b"));
    printf("1111b: %ld\n", convertir_inmediato("1111b"));
    printf("1010B: %ld\n", convertir_inmediato("1010B"));

    // PRUEBA 5: Little Endian

    printf("\n=== PRUEBA 5 ===\n");

    uint32_t numero = 0x12345678;

    uint8_t bytes[4];

    escribir_little_endian(numero, bytes);

    printf("Numero original: %08X\n", (unsigned int)numero);

    printf("Little Endian: ");

    for (int i = 0; i < 4; i++){

        printf("%02X ", (unsigned int)bytes[i]);

    }

    printf("\n");

    // PRUEBA 6: Obtener opcodes

    printf("\n=== PRUEBA 6 ===\n");

    printf("MOV EAX: %02X\n", opcode_mov_inmediato("EAX"));
    printf("MOV ECX: %02X\n", opcode_mov_inmediato("ECX"));
    printf("MOV EDX: %02X\n", opcode_mov_inmediato("EDX"));
    printf("MOV EBX: %02X\n", opcode_mov_inmediato("EBX"));
    printf("MOV ESP: %02X\n", opcode_mov_inmediato("ESP"));
    printf("MOV EBP: %02X\n", opcode_mov_inmediato("EBP"));
    printf("MOV ESI: %02X\n", opcode_mov_inmediato("ESI"));
    printf("MOV EDI: %02X\n", opcode_mov_inmediato("EDI"));
    printf("MOV EXX: %d\n", opcode_mov_inmediato("EXX"));

    // PRUEBA 7: Construccion del byte ModR/M

    printf("\n=== PRUEBA 7 ===\n");

    // MOV EAX, EBX
    uint8_t modrm1 = construir_modrm(
        3,
        codigo_registro("EBX"),
        codigo_registro("EAX")
    );

    printf("MOV EAX, EBX: 89 %02X\n", modrm1);

    // MOV EBX, EAX
    uint8_t modrm2 = construir_modrm(
        3,
        codigo_registro("EAX"),
        codigo_registro("EBX")
    );

    printf("MOV EBX, EAX: 89 %02X\n", modrm2);

    // MOV EAX, ECX
    uint8_t modrm3 = construir_modrm(
        3,
        codigo_registro("ECX"),
        codigo_registro("EAX")
    );

    printf("MOV EAX, ECX: 89 %02X\n", modrm3);

    // PRUEBA 8: MOV registro, inmediato

    printf("\n=== PRUEBA 8 ===\n");

    uint8_t codigo_mov[5];

    int cantidad_mov = codificar_mov_reg_imm(
        "EBX", "15", codigo_mov
    );

    printf("MOV EBX, 15: ");

    for (int i = 0; i < cantidad_mov; i++){
        printf("%02X ", (unsigned int)codigo_mov[i]);
    }

    printf("\n");
    printf("Cantidad de bytes: %d\n", cantidad_mov);

    // PRUEBA 9: MOV registro, registro

    printf("\n=== PRUEBA 9 ===\n");

    uint8_t codigo_mov2[2];

    int cantidad_mov2 = codificar_mov_reg_reg(
        "EAX", "EBX", codigo_mov2
    );

    printf("MOV EAX, EBX: ");

    for (int i = 0; i < cantidad_mov2; i++){
        printf("%02X ", (unsigned int)codigo_mov2[i]);
    }

    printf("\n");
    printf("Cantidad de bytes: %d\n", cantidad_mov2);

    // PRUEBA 10: Operaciones entre registros

    printf("\n=== PRUEBA 10 ===\n");

    uint8_t codigo_operacion[2];
    int cantidad_operacion;

    // ADD
    cantidad_operacion = codificar_operacion_reg_reg(
        "ADD", "EAX", "EBX", codigo_operacion
    );

    printf("ADD EAX, EBX: ");

    for (int i = 0; i < cantidad_operacion; i++){
        printf("%02X ", (unsigned int)codigo_operacion[i]);
    }

    printf("\n");

    // SUB
    cantidad_operacion = codificar_operacion_reg_reg(
        "SUB", "EAX", "EBX", codigo_operacion
    );

    printf("SUB EAX, EBX: ");

    for (int i = 0; i < cantidad_operacion; i++){
        printf("%02X ", (unsigned int)codigo_operacion[i]);
    }

    printf("\n");

    // CMP
    cantidad_operacion = codificar_operacion_reg_reg(
        "CMP", "EAX", "EBX", codigo_operacion
    );

    printf("CMP EAX, EBX: ");

    for (int i = 0; i < cantidad_operacion; i++){
        printf("%02X ", (unsigned int)codigo_operacion[i]);
    }

    printf("\n");

    // PRUEBA 11: Operaciones con inmediatos

    printf("\n=== PRUEBA 11 ===\n");

    uint8_t codigo_imm[6];
    int cantidad_imm;

    // ADD
    cantidad_imm = codificar_operacion_reg_imm(
        "ADD", "EAX", "20", codigo_imm
    );

    printf("ADD EAX, 20: ");

    for (int i = 0; i < cantidad_imm; i++){
        printf("%02X ", (unsigned int)codigo_imm[i]);
    }

    printf("\n");

    // SUB
    cantidad_imm = codificar_operacion_reg_imm(
        "SUB", "EBX", "0xFF", codigo_imm
    );

    printf("SUB EBX, 0xFF: ");

    for (int i = 0; i < cantidad_imm; i++){
        printf("%02X ", (unsigned int)codigo_imm[i]);
    }

    printf("\n");

    // CMP
    cantidad_imm = codificar_operacion_reg_imm(
        "CMP", "ECX", "10", codigo_imm
    );

    printf("CMP ECX, 10: ");

    for (int i = 0; i < cantidad_imm; i++){
        printf("%02X ", (unsigned int)codigo_imm[i]);
    }

    printf("\n");

    // PRUEBA 12: PUSH y POP

    printf("\n=== PRUEBA 12 ===\n");

    uint8_t codigo_pila[1];
    int cantidad_pila;

    // PUSH EAX
    cantidad_pila = codificar_push_pop(
        "PUSH", "EAX", codigo_pila
    );

    printf("PUSH EAX: %02X\n", codigo_pila[0]);
    printf("Cantidad de bytes: %d\n", cantidad_pila);

    // PUSH EBP
    cantidad_pila = codificar_push_pop(
        "PUSH", "EBP", codigo_pila
    );

    printf("PUSH EBP: %02X\n", codigo_pila[0]);

    // POP EBX
    cantidad_pila = codificar_push_pop(
        "POP", "EBX", codigo_pila
    );

    printf("POP EBX: %02X\n", codigo_pila[0]);

    // POP EDI
    cantidad_pila = codificar_push_pop(
        "POP", "EDI", codigo_pila
    );

    printf("POP EDI: %02X\n", codigo_pila[0]);

    // PRUEBA 13: RET

    printf("\n=== PRUEBA 13 ===\n");

    uint8_t codigo_ret[1];

    int cantidad_ret = codificar_ret(codigo_ret);

    printf("RET: %02X\n", codigo_ret[0]);

    printf("Cantidad de bytes: %d\n", cantidad_ret);

    // PRUEBA 14: MOV registro, memoria

    printf("\n=== PRUEBA 14 ===\n");

    uint8_t codigo_memoria[2];
    int cantidad_memoria;

    // MOV EAX, [EBX]
    cantidad_memoria = codificar_mov_reg_mem(
        "EAX", "EBX", codigo_memoria
    );

    printf("MOV EAX, [EBX]: ");

    for (int i = 0; i < cantidad_memoria; i++){
        printf("%02X ", (unsigned int)codigo_memoria[i]);
    }

    printf("\n");

    // MOV ECX, [ESI]
    cantidad_memoria = codificar_mov_reg_mem(
        "ECX", "ESI", codigo_memoria
    );

    printf("MOV ECX, [ESI]: ");

    for (int i = 0; i < cantidad_memoria; i++){
        printf("%02X ", (unsigned int)codigo_memoria[i]);
    }

    printf("\n");

    // Caso especial
    cantidad_memoria = codificar_mov_reg_mem(
        "EAX", "ESP", codigo_memoria
    );

    printf("MOV EAX, [ESP]: %d\n", cantidad_memoria);

    // PRUEBA 15: MOV memoria, registro

    printf("\n=== PRUEBA 15 ===\n");

    uint8_t codigo_memoria2[2];
    int cantidad_memoria2;

    // MOV [EBX], EAX
    cantidad_memoria2 = codificar_mov_mem_reg(
        "EBX", "EAX", codigo_memoria2
    );

    printf("MOV [EBX], EAX: ");

    for (int i = 0; i < cantidad_memoria2; i++){
        printf("%02X ", (unsigned int)codigo_memoria2[i]);
    }

    printf("\n");

    // MOV [ESI], ECX
    cantidad_memoria2 = codificar_mov_mem_reg(
        "ESI", "ECX", codigo_memoria2
    );

    printf("MOV [ESI], ECX: ");

    for (int i = 0; i < cantidad_memoria2; i++){
        printf("%02X ", (unsigned int)codigo_memoria2[i]);
    }

    printf("\n");

    // PRUEBA 16: Memoria con desplazamiento

    printf("\n=== PRUEBA 16 ===\n");

    uint8_t codigo_disp[6];
    int cantidad_disp;

    // Desplazamiento negativo de 8 bits
    cantidad_disp = codificar_mov_reg_mem_disp(
        "EAX", "EBP", -4, codigo_disp
    );

    printf("MOV EAX, [EBP-4]: ");

    for (int i = 0; i < cantidad_disp; i++){
        printf("%02X ", (unsigned int)codigo_disp[i]);
    }

    printf("\n");

    // Desplazamiento positivo de 8 bits
    cantidad_disp = codificar_mov_reg_mem_disp(
        "EAX", "EBX", 20, codigo_disp
    );

    printf("MOV EAX, [EBX+20]: ");

    for (int i = 0; i < cantidad_disp; i++){
        printf("%02X ", (unsigned int)codigo_disp[i]);
    }

    printf("\n");

    // Desplazamiento de 32 bits
    cantidad_disp = codificar_mov_reg_mem_disp(
        "EAX", "EBX", 200, codigo_disp
    );

    printf("MOV EAX, [EBX+200]: ");

    for (int i = 0; i < cantidad_disp; i++){
        printf("%02X ", (unsigned int)codigo_disp[i]);
    }

    printf("\n");

    // PRUEBA 17: Escribir en memoria con desplazamiento

    printf("\n=== PRUEBA 17 ===\n");

    uint8_t codigo_disp2[6];
    int cantidad_disp2;

    cantidad_disp2 = codificar_mov_mem_disp_reg(
        "EBP", -8, "EBX", codigo_disp2
    );

    printf("MOV [EBP-8], EBX: ");

    for (int i = 0; i < cantidad_disp2; i++){
        printf("%02X ", (unsigned int)codigo_disp2[i]);
    }

    printf("\n");

    cantidad_disp2 = codificar_mov_mem_disp_reg(
        "EBX", 200, "EAX", codigo_disp2
    );

    printf("MOV [EBX+200], EAX: ");

    for (int i = 0; i < cantidad_disp2; i++){
        printf("%02X ", (unsigned int)codigo_disp2[i]);
    }

    printf("\n");
    // PRUEBA 18: Construccion del byte SIB

    printf("\n=== PRUEBA 18 ===\n");

    uint8_t sib1 = construir_sib(2, 1, 3);

    printf("[EBX+ECX*4]: %02X\n", sib1);

    uint8_t sib2 = construir_sib(1, 2, 0);

    printf("[EAX+EDX*2]: %02X\n", sib2);

    uint8_t sib3 = construir_sib(0, 4, 4);

    printf("[ESP]: %02X\n", sib3);

    // PRUEBA 19: MOV con SIB

    printf("\n=== PRUEBA 19 ===\n");

    uint8_t codigo_sib[7];
    int cantidad_sib;

    // MOV EAX, [ESP]
    cantidad_sib = codificar_mov_reg_mem_sib(
        "EAX", "ESP", NULL, 1, 0, codigo_sib
    );

    printf("MOV EAX, [ESP]: ");

    for (int i = 0; i < cantidad_sib; i++){
        printf("%02X ", (unsigned int)codigo_sib[i]);
    }

    printf("\n");

    // MOV EAX, [ESP+4]
    cantidad_sib = codificar_mov_reg_mem_sib(
        "EAX", "ESP", NULL, 1, 4, codigo_sib
    );

    printf("MOV EAX, [ESP+4]: ");

    for (int i = 0; i < cantidad_sib; i++){
        printf("%02X ", (unsigned int)codigo_sib[i]);
    }

    printf("\n");

    // MOV EAX, [EBX+ECX*4+8]
    cantidad_sib = codificar_mov_reg_mem_sib(
        "EAX", "EBX", "ECX", 4, 8, codigo_sib
    );

    printf("MOV EAX, [EBX+ECX*4+8]: ");

    for (int i = 0; i < cantidad_sib; i++){
        printf("%02X ", (unsigned int)codigo_sib[i]);
    }

    printf("\n");

    // PRUEBA 20: Escritura en memoria con SIB

    printf("\n=== PRUEBA 20 ===\n");

    uint8_t codigo_sib2[7];
    int cantidad_sib2;

    // MOV [ESP], EAX
    cantidad_sib2 = codificar_mov_mem_sib_reg(
        "ESP", NULL, 1, 0, "EAX", codigo_sib2
    );

    printf("MOV [ESP], EAX: ");

    for (int i = 0; i < cantidad_sib2; i++){
        printf("%02X ", (unsigned int)codigo_sib2[i]);
    }

    printf("\n");

    // MOV [ESP+4], EBX
    cantidad_sib2 = codificar_mov_mem_sib_reg(
        "ESP", NULL, 1, 4, "EBX", codigo_sib2
    );

    printf("MOV [ESP+4], EBX: ");

    for (int i = 0; i < cantidad_sib2; i++){
        printf("%02X ", (unsigned int)codigo_sib2[i]);
    }

    printf("\n");

    // MOV [EBX+ECX*4+8], EAX
    cantidad_sib2 = codificar_mov_mem_sib_reg(
        "EBX", "ECX", 4, 8, "EAX", codigo_sib2
    );

    printf("MOV [EBX+ECX*4+8], EAX: ");

    for (int i = 0; i < cantidad_sib2; i++){
        printf("%02X ", (unsigned int)codigo_sib2[i]);
    }

    printf("\n");

    // PRUEBA 21: Estructura Memoria

    printf("\n=== PRUEBA 21 ===\n");

    Memoria memoria = {
        "EBX",
        "ECX",
        4,
        8
    };

    printf("Base: %s\n", memoria.base);
    printf("Indice: %s\n", memoria.indice);
    printf("Escala: %d\n", memoria.escala);
    printf("Desplazamiento: %d\n", memoria.desplazamiento);

    uint8_t codigo_estructura[7];

    int cantidad_estructura = codificar_mov_reg_mem_sib(
        "EAX",
        memoria.base,
        memoria.indice,
        memoria.escala,
        memoria.desplazamiento,
        codigo_estructura
    );

    printf("Codigo maquina: ");

    for (int i = 0; i < cantidad_estructura; i++){
        printf("%02X ", (unsigned int)codigo_estructura[i]);
    }

    printf("\n");

    // PRUEBA 23: Interpretar memoria con SIB

    printf("\n=== PRUEBA 23 ===\n");

    Memoria memoria23;

    const char *expresiones23[] = {
        "EBX+ECX*4+8",
        "EBX+ECX*2",
        "ESP+EDX*8-20",
        "EBX+ECX",
        "EBP-4",
        "ESP",
        "EBX+ESP*4",
        "EBX+ECX*3",
        "EBX+EXX*4"
    };

    for (int i = 0; i < 9; i++){

        printf("\nExpresion: %s\n", expresiones23[i]);

        int resultado = interpretar_memoria(
            expresiones23[i], &memoria23
        );

        if (resultado == 1){

            printf("Base: %s\n", memoria23.base);

            printf("Indice: %s\n", memoria23.indice);

            printf("Escala: %d\n", memoria23.escala);

            printf("Desplazamiento: %d\n",
                memoria23.desplazamiento);
        }
        else{
            printf("Expresion invalida\n");
        }
    }

    // PRUEBA 24: Codificacion automatica de memoria

    printf("\n=== PRUEBA 24 ===\n");

    uint8_t codigo_auto[7];

    const char *expresiones24[] = {
        "EBX",
        "EBP",
        "EBP-4",
        "EBX+200",
        "ESP",
        "ESP+4",
        "EBX+ECX*4+8",
        "ESP+EDX*8-20",
        "EBX+ESP*4"
    };

    for (int i = 0; i < 9; i++){

        printf("MOV EAX, [%s]: ", expresiones24[i]);

        int cantidad_auto = codificar_mov_reg_mem_auto(
            "EAX",
            expresiones24[i],
            codigo_auto
        );

        if (cantidad_auto == -1){

            printf("Error de codificacion");
        }
        else{

            for (int j = 0; j < cantidad_auto; j++){

                printf("%02X ",
                    (unsigned int)codigo_auto[j]);
            }
        }

        printf("\n");
    }

    // PRUEBA 25: Codificacion automatica de escritura en memoria

    printf("\n=== PRUEBA 25 ===\n");

    uint8_t codigo_auto2[7];

    const char *expresiones25[] = {
        "EBX",
        "EBP",
        "EBP-4",
        "EBX+200",
        "ESP",
        "ESP+4",
        "EBX+ECX*4+8",
        "ESP+EDX*8-20",
        "EBX+ESP*4"
    };

    for (int i = 0; i < 9; i++){

        printf("MOV [%s], EAX: ", expresiones25[i]);

        int cantidad_auto2 = codificar_mov_mem_reg_auto(
            expresiones25[i],
            "EAX",
            codigo_auto2
        );

        if (cantidad_auto2 == -1){

            printf("Error de codificacion");
        }
        else{

            for (int j = 0; j < cantidad_auto2; j++){

                printf("%02X ",
                    (unsigned int)codigo_auto2[j]);
            }
        }

        printf("\n");
    }
    return 0;
}

