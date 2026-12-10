#ifndef SIMBOLOS_H
#define SIMBOLOS_H

#include <stdint.h>
#include <stdbool.h>
#include <stddef.h>

typedef struct {
    char nombre[64];
    uint32_t direccion;
    bool definida;
    bool usada;
} Simbolo;

typedef struct {
    Simbolo *items;
    size_t cantidad;
    size_t capacidad;
} TablaSimbolos;

void inicializar_tabla(TablaSimbolos *tabla);
bool registrar_simbolo(TablaSimbolos *tabla, const char *nombre, uint32_t direccion, size_t numeroLinea);
Simbolo *buscar_simbolo(TablaSimbolos *tabla, const char *nombre);
void verificar_etiquetas_sin_usar(const TablaSimbolos *tabla);
void imprimir_tabla_simbolos(const TablaSimbolos *tabla);
void liberar_tabla(TablaSimbolos *tabla);

#endif