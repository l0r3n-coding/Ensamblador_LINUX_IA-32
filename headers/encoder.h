#ifndef ENCODER_H
#define ENCODER_H

#include <stdint.h>
#include <stdbool.h>
#include <stddef.h>

#include "parser.h"

// Estructura para representar un operando de memoria

typedef struct {

    char base[4];
    char indice[4];

    int escala;

    int32_t desplazamiento;

} Memoria;

int codigo_registro(const char *registro);

long convertir_inmediato(const char *numero);

void escribir_little_endian(uint32_t numero, uint8_t *bytes);

int opcode_mov_inmediato(const char *registro);

uint8_t construir_modrm(uint8_t mod, uint8_t reg, uint8_t rm);

int codificar_ret(uint8_t *bytes);

int codificar_mov_reg_imm(const char *registro,
                         const char *inmediato,
                         uint8_t *bytes);

int codificar_mov_reg_reg(const char *destino,
                         const char *fuente,
                         uint8_t *bytes);

int codificar_operacion_reg_reg(const char *mnemonico,
                               const char *destino,
                               const char *fuente,
                               uint8_t *bytes);    
int codificar_operacion_reg_imm(const char *mnemonico,
                               const char *destino,
                               const char *inmediato,
                               uint8_t *bytes);
int codificar_push_pop(const char *mnemonico,
                       const char *registro,
                       uint8_t *bytes);     
                       
int codificar_mov_reg_mem(const char *destino,
                         const char *base,
                         uint8_t *bytes);                       

int codificar_mov_mem_reg(const char *base,
                         const char *fuente,
                         uint8_t *bytes);

int codificar_mov_reg_mem_disp(const char *destino,
                              const char *base,
                              int32_t desplazamiento,
                              uint8_t *bytes);

int codificar_mov_mem_disp_reg(const char *base,
                              int32_t desplazamiento,
                              const char *fuente,
                              uint8_t *bytes);

uint8_t construir_sib(uint8_t ss,
                      uint8_t index,
                      uint8_t base);

int codificar_mov_reg_mem_sib(const char *destino,
                             const char *base,
                             const char *indice,
                             int escala,
                             int32_t desplazamiento,
                             uint8_t *bytes);   
int codificar_mov_mem_sib_reg(const char *base,
                             const char *indice,
                             int escala,
                             int32_t desplazamiento,
                             const char *fuente,
                             uint8_t *bytes);      

// FUNCION 19
int interpretar_memoria(const char *expresion,
                        Memoria *memoria);
int codificar_mov_reg_mem_auto(const char *destino,
                              const char *expresion,
                              uint8_t *bytes);

int codificar_mov_mem_reg_auto(const char *expresion,
                              const char *fuente,
                              uint8_t *bytes);

typedef struct {
    uint8_t bytes[16];
    size_t longitud;
    bool requiereParchado;          // true cuando el operando es una etiqueta
    size_t offsetDesplazamiento;    // 1 para JMP (E9 + disp32), 2 para Jcc (0F 8x + disp32)
    char etiquetaDestino[64];
} CodigoMaquina;

int codificar_salto(const char *mnemonico, uint8_t *bytes, size_t *offset_disp);

// Función puente: recibe una Instruccion del parser y la traduce a bytes
bool codificar_instruccion(const Instruccion *inst, CodigoMaquina *codigo);

// Imprime los bytes generados en formato hexadecimal
void imprimir_codigo_hexadecimal(const CodigoMaquina *codigo);
                                                            
#endif
