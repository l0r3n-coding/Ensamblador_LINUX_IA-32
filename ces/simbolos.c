#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include "simbolos.h"

void inicializar_tabla(TablaSimbolos *tabla) {
    tabla->items = NULL;
    tabla->cantidad = 0;
    tabla->capacidad = 0;
}

Simbolo *buscar_simbolo(TablaSimbolos *tabla, const char *nombre) {
    if (tabla == NULL || nombre == NULL) return NULL;

    for (size_t i = 0; i < tabla->cantidad; i++) {
        if (strcmp(tabla->items[i].nombre, nombre) == 0) {
            return &tabla->items[i];
        }
    }
    return NULL;
}

bool registrar_simbolo(TablaSimbolos *tabla, const char *nombre, uint32_t direccion, size_t numeroLinea) {
    Simbolo *existente = buscar_simbolo(tabla, nombre);

    if (existente != NULL) {
        if (existente->definida) {
            printf("Error semantico (Linea %zu): etiqueta duplicada '%s'.\n", numeroLinea, nombre);
            return false;
        }
        existente->direccion = direccion;
        existente->definida = true;
        return true;
    }

    if (tabla->cantidad >= tabla->capacidad) {
        size_t nueva_cap = (tabla->capacidad == 0) ? 8 : tabla->capacidad * 2;
        Simbolo *temp = realloc(tabla->items, nueva_cap * sizeof(Simbolo));
        if (temp == NULL) {
            perror("Error en REALLOC al expandir tabla de simbolos");
            return false;
        }
        tabla->items = temp;
        tabla->capacidad = nueva_cap;
    }

    Simbolo *nuevo = &tabla->items[tabla->cantidad];
    snprintf(nuevo->nombre, sizeof(nuevo->nombre), "%s", nombre);
    nuevo->direccion = direccion;
    nuevo->definida = true;
    nuevo->usada = false;

    tabla->cantidad++;
    return true;
}

void verificar_etiquetas_sin_usar(const TablaSimbolos *tabla) {
    for (size_t i = 0; i < tabla->cantidad; i++) {
        if (tabla->items[i].definida && !tabla->items[i].usada) {
            printf("Advertencia: la etiqueta '%s' (Dir: 0x%04X) fue declarada pero nunca utilizada.\n",
                   tabla->items[i].nombre, tabla->items[i].direccion);
        }
    }
}

void imprimir_tabla_simbolos(const TablaSimbolos *tabla) {
    printf("\n.-.-.- TABLA DE SIMBOLOS -.-.-.\n");
    printf("%-20s | %-10s | %-10s | %-6s\n", "Etiqueta", "Direccion", "Estado", "Usada");
    printf("--------------------------------------------------------\n");
    for (size_t i = 0; i < tabla->cantidad; i++) {
        printf("%-20s | 0x%08X | %-10s | %-6s\n",
               tabla->items[i].nombre,
               tabla->items[i].direccion,
               tabla->items[i].definida ? "Definida" : "Pendiente",
               tabla->items[i].usada ? "Si" : "No");
    }
}

void liberar_tabla(TablaSimbolos *tabla) {
    free(tabla->items);
    tabla->items = NULL;
    tabla->cantidad = 0;
    tabla->capacidad = 0;
}