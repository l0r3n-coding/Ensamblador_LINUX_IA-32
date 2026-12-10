#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <stdint.h>
#include "backpatching.h"
#include "encoder.h"

void inicializar_buffer(BufferCodigo *buf) {
    buf->bytes = NULL;
    buf->longitud = 0;
    buf->capacidad = 0;
}

bool agregar_bytes_buffer(BufferCodigo *buf, const uint8_t *nuevos, size_t cantidad) {
    if (cantidad == 0) return true;

    if (buf->longitud + cantidad > buf->capacidad) {
        size_t nueva_cap = (buf->capacidad == 0) ? 64 : buf->capacidad * 2;
        while (nueva_cap < buf->longitud + cantidad) {
            nueva_cap *= 2;
        }
        uint8_t *temp = realloc(buf->bytes, nueva_cap * sizeof(uint8_t));
        if (temp == NULL) {
            perror("Error en REALLOC al expandir bufer de codigo maquina");
            return false;
        }
        buf->bytes = temp;
        buf->capacidad = nueva_cap;
    }

    memcpy(buf->bytes + buf->longitud, nuevos, cantidad);
    buf->longitud += cantidad;
    return true;
}

void imprimir_buffer_hex(const BufferCodigo *buf) {
    printf("\n.-.-.- CODIGO MAQUINA FINAL (%zu bytes) -.-.-.\n", buf->longitud);
    for (size_t i = 0; i < buf->longitud; i++) {
        printf("%02X ", buf->bytes[i]);
        if ((i + 1) % 16 == 0) printf("\n");
    }
    if (buf->longitud % 16 != 0) printf("\n");
}

bool guardar_binario(const char *ruta, const BufferCodigo *buf) {
    FILE *f = fopen(ruta, "wb");
    if (f == NULL) {
        perror("Error al crear archivo binario de salida");
        return false;
    }
    if (buf->longitud > 0) {
        fwrite(buf->bytes, sizeof(uint8_t), buf->longitud, f);
    }
    fclose(f);
    return true;
}

void liberar_buffer(BufferCodigo *buf) {
    free(buf->bytes);
    buf->bytes = NULL;
    buf->longitud = 0;
    buf->capacidad = 0;
}

void inicializar_referencias(ListaReferencias *lista) {
    lista->items = NULL;
    lista->cantidad = 0;
    lista->capacidad = 0;
}

bool agregar_referencia(ListaReferencias *lista, ReferenciaPendiente ref) {
    if (lista->cantidad >= lista->capacidad) {
        size_t nueva_cap = (lista->capacidad == 0) ? 8 : lista->capacidad * 2;
        ReferenciaPendiente *temp = realloc(lista->items, nueva_cap * sizeof(ReferenciaPendiente));
        if (temp == NULL) {
            perror("Error en REALLOC al expandir lista de referencias");
            return false;
        }
        lista->items = temp;
        lista->capacidad = nueva_cap;
    }

    lista->items[lista->cantidad] = ref;
    lista->cantidad++;
    return true;
}

void imprimir_referencias(const ListaReferencias *lista) {
    printf("\n.-.-.- TABLA DE REFERENCIAS CRUZADAS -.-.-.\n");
    printf("%-16s | %-10s | %-12s | %-6s | %-6s | %-10s\n",
           "Etiqueta", "Pos. Bufer", "Dir. Sig.", "Tam.", "Linea", "Estado");
    printf("------------------------------------------------------------------------\n");
    for (size_t i = 0; i < lista->cantidad; i++) {
        ReferenciaPendiente *r = &lista->items[i];
        printf("%-16s | %-10u | 0x%08X   | %-6u | %-6zu | %-10s\n",
               r->nombreEtiqueta,
               r->posicionDesplazamiento,
               r->direccionSiguienteInstruccion,
               r->tamanoDesplazamiento,
               r->numeroLinea,
               r->resuelta ? "Resuelta" : "Pendiente");
    }
}

bool resolver_referencias(BufferCodigo *codigo, TablaSimbolos *tabla,
                          ListaReferencias *referencias, ErrorEnsamblado *error) {
    memset(error, 0, sizeof(ErrorEnsamblado));

    for (size_t i = 0; i < referencias->cantidad; i++) {
        ReferenciaPendiente *ref = &referencias->items[i];
        if (ref->resuelta) continue;

        Simbolo *sim = buscar_simbolo(tabla, ref->nombreEtiqueta);
        if (sim == NULL || !sim->definida) {
            error->huboError = true;
            error->numeroLinea = ref->numeroLinea;
            snprintf(error->mensaje, sizeof(error->mensaje),
                     "Error de referencia (Linea %zu): etiqueta no definida '%s'.",
                     ref->numeroLinea, ref->nombreEtiqueta);
            printf("%s\n", error->mensaje);
            return false;
        }

        sim->usada = true;

        // desplazamiento = direccion_destino - direccion_siguiente_instruccion
        int64_t desplazamiento = (int64_t)sim->direccion - (int64_t)ref->direccionSiguienteInstruccion;

        if (ref->tamanoDesplazamiento == 1) {
            if (desplazamiento < -128 || desplazamiento > 127) {
                error->huboError = true;
                error->numeroLinea = ref->numeroLinea;
                snprintf(error->mensaje, sizeof(error->mensaje),
                         "Error de rango (Linea %zu): desplazamiento %lld fuera de rango rel8 [-128, 127].",
                         ref->numeroLinea, (long long)desplazamiento);
                printf("%s\n", error->mensaje);
                return false;
            }
            codigo->bytes[ref->posicionDesplazamiento] = (uint8_t)((int8_t)desplazamiento);
        }
        else if (ref->tamanoDesplazamiento == 4) {
            if (desplazamiento < INT32_MIN || desplazamiento > INT32_MAX) {
                error->huboError = true;
                error->numeroLinea = ref->numeroLinea;
                snprintf(error->mensaje, sizeof(error->mensaje),
                         "Error de rango (Linea %zu): desplazamiento %lld fuera de rango rel32.",
                         ref->numeroLinea, (long long)desplazamiento);
                printf("%s\n", error->mensaje);
                return false;
            }
            escribir_little_endian((uint32_t)((int32_t)desplazamiento),
                                   &codigo->bytes[ref->posicionDesplazamiento]);
        }

        ref->resuelta = true;
    }

    return true;
}

void liberar_referencias(ListaReferencias *lista) {
    free(lista->items);
    lista->items = NULL;
    lista->cantidad = 0;
    lista->capacidad = 0;
}