#ifndef BACKPATCHING_H
#define BACKPATCHING_H

#include <stdint.h>
#include <stddef.h>
#include <stdbool.h>
#include "simbolos.h"

/* Búfer dinámico que almacena el código máquina completo del programa */
typedef struct {
    uint8_t *bytes;
    size_t longitud;
    size_t capacidad;
} BufferCodigo;

/* Registro de salto pendiente (Tabla de referencias cruzadas) */
typedef struct {
    char nombreEtiqueta[64];
    uint32_t posicionDesplazamiento;
    uint32_t direccionSiguienteInstruccion;
    uint8_t tamanoDesplazamiento;
    size_t numeroLinea;
    bool resuelta;
} ReferenciaPendiente;

typedef struct {
    ReferenciaPendiente *items;
    size_t cantidad;
    size_t capacidad;
} ListaReferencias;

typedef struct {
    bool huboError;
    size_t numeroLinea;
    char mensaje[128];
} ErrorEnsamblado;

void inicializar_buffer(BufferCodigo *buf);
bool agregar_bytes_buffer(BufferCodigo *buf, const uint8_t *nuevos, size_t cantidad);
void imprimir_buffer_hex(const BufferCodigo *buf);
bool guardar_binario(const char *ruta, const BufferCodigo *buf);
void liberar_buffer(BufferCodigo *buf);

void inicializar_referencias(ListaReferencias *lista);
bool agregar_referencia(ListaReferencias *lista, ReferenciaPendiente ref);
void imprimir_referencias(const ListaReferencias *lista);
bool resolver_referencias(BufferCodigo *codigo, TablaSimbolos *tabla,
                          ListaReferencias *referencias, ErrorEnsamblado *error);
void liberar_referencias(ListaReferencias *lista);

#endif