// Básicamente solo son los prototipos del módulo de lectura de archivos para usarse en main

#ifndef archivador_h
#define archivador_h

// Abre el archivo fuente, lee cada linea en memoria dinamica y guarda
// la cantidad de lineas en total_lineas (Puede ser -1 por algún error)
char **leer_archivo(const char *nombre_archivo, int *total_lineas);

// Libera todas las lineas leidas y el arreglo principal de apuntadores
void liberar_lineas(char **lineas, int total_lineas);

#endif