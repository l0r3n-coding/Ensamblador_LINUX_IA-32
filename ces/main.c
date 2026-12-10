// Comandos de github pq luego se me olvida
// git add .
// git commit -m ""
// git push

// Comandos para correr
//		make
// 		./ensamblador [archivo].asm

// Comando en terminal para abrir el archivo generado
//		hexdump -C salida.bin
//		objdump -D -b binary -m i386 -M intel salida.bin      UTILIDAD DE GNU

// 1 para true, 0 para false | Mostrar la impresión de debug en cada etapa
#define DEBUG_SWITCH 0

#include <stdio.h>
#include <string.h>			// Para strlen y strcmp
#include <stdbool.h>

// MÓDULOS
#include "archivador.h"		// TERCERA ETAPA 	(Lectura)
#include "lexer.h"			//					(Léxico)

#include "parser.h"			// CUARTA ETAPA		(Sintático)
#include "encoder.h"		// 					(Codificador)

#include "simbolos.h"		// QUINTA ETAPA		(Tabla de símbolos)
#include "backpatching.h"	//					(Referencias y parchado)

int main(int argc, char *argv[])
{
	////////////////////////////////////////////
	bool DEBUG = DEBUG_SWITCH;	// ¿Mostrar mensajes de debug? (Cambiar al inicio del codigo)
	////////////////////////////////////////////

//////////////////////////////////////////////////////////////////////////
//		Paso 0. Verificar los argumentos al correr
//
	if (argc != 2){			// V Casos si faltan o hay demasiados argumentos
		printf("ERROR: Indica exactamente un archico '.asm'\n\n"
				"Uso: %s <archivo.asm>\n", argv[0]);
		/* Explicación intuitiva de como utilizar bien el programa mostrando lo que
			el usuario escribió y lo que le falta :3 */
		return -1; 
	}
	size_t len = strlen(argv[1]);	// Tamaño del nombre del archivo
	// TOMANDO en cuenta que un archivo es, por lo menos, x.asm (5 caracteres)
	if (len < 5 || (strcmp(argv[1]+len-4, ".asm") != 0 &&		// Si el final no es .asm
					strcmp(argv[1]+len-4, ".ASM") != 0)) {
		printf("Error: el archivo '%s' debe terminar en .asm\n", argv[1]);
		return -1;
	}
//
/////////////////////////////////////////////////////////////////////////


//////////////////////////////////////////////////////////////////////////
//		Paso 1. Modulo de LECTURA del archivo
//
	int total_lineas = 0;
	char **lineas = leer_archivo(argv[1], &total_lineas);		// Leemos las lineas del archivo
		if (lineas == NULL && total_lineas == -1) {				// Si no hubieron lineas a leer (Archivo vacío)
			perror("No hubieron líneas. Posible archivo vacío.");
			return -1;
		}	
// 		Para este punto tenemos las lineas y la cantidad a la mano. Se envian al lexer
//
/////////////////////////////////////////////////////////////////////////


/////////////////////////////////////////////////////////////////////////
// 		Paso 2. Modulo LÉXICO
//
	int total_tokens = 0;
    Token *tokens = analizar_lineas(lineas, total_lineas, &total_tokens);	// Se analizan las líneas con el lexer
    	if (tokens == NULL && total_tokens == -1) {							// Si no hubieron tokens
    		perror("Error en los tokens.");
        	liberar_lineas(lineas, total_lineas);							// Para esto se dejó el prototipo en el header
        	return -1;
    	}
	if(DEBUG) imprimir_tokens(tokens, total_tokens);			// DEBUG | Imprimimos tokens para corroborar
//
/////////////////////////////////////////////////////////////////////////


/////////////////////////////////////////////////////////////////////////
// 		Paso 3 y 4: Análisis sintáctico y CODIFICACIÓN
//
	TablaSimbolos tabla;					// Guarda etiquetas y sus direcciones reales
	ListaReferencias referencias;			// Guarda saltos pendientes hacia adelante
	BufferCodigo programa;					// Búfer dinámico con todos los bytes del programa

	inicializar_tabla(&tabla);
	inicializar_referencias(&referencias);
	inicializar_buffer(&programa);

    if(DEBUG) printf("\n.-.-.- ANALISIS SINTACTICO -.-.-.\n");

    int inicio_linea = 0;
    bool codigo_valido = true;		// Asumimos que el código es válido hasta encontrar un error
    uint32_t direccion_actual = 0;	// COntador de localidad (ENCODER)

    for (int i = 0; i < total_tokens; i++) {
        if (tokens[i].tipo == TOKEN_FIN_LINEA) {
            size_t cant_tokens_linea = (size_t)(i - inicio_linea);
            Instruccion inst;

            //////// 3. SINTATICO ///////////
            // Si analizar_instrucción devuelve falso, ya imprimió el error y solo marcamos el archivo como no válido
            if (!analizar_instruccion(&tokens[inicio_linea], cant_tokens_linea, &inst)) {	// bool
                codigo_valido = false;
            } else {
            	if(DEBUG) imprimir_instruccion(&inst);			// Solo en debug se imprimen

            	// Si la línea declara una etiqueta (ej. "INICIO:"), la guardamos con la dirección actual
				if (inst.tieneEtiqueta) {
					if (!registrar_simbolo(&tabla, inst.etiqueta, direccion_actual, inst.numeroLinea)) {
						codigo_valido = false;		// Fallará si la etiqueta ya estaba definida (duplicada)
					}
				}

				///////// 4. CODIFICACIÓN ////////////
				// Traducción de la instrucción a bytes
            	CodigoMaquina codigo;
				if (!codificar_instruccion(&inst, &codigo)) {
					codigo_valido = false;
				} else if (codigo.longitud > 0) {
					uint32_t dir_inicio = direccion_actual;

					// Guardamos los bytes generados en el búfer completo del programa
					if (!agregar_bytes_buffer(&programa, codigo.bytes, codigo.longitud)) {
						codigo_valido = false;
					}
					direccion_actual += (uint32_t)codigo.longitud;

					// 4.2 Si es salto a etiqueta: calcular si ya existe (salto atrás) o anotar pendiente (salto adelante)
					if (codigo.requiereParchado) {
						Simbolo *dest = buscar_simbolo(&tabla, codigo.etiquetaDestino);

						if (dest != NULL && dest->definida) {
							// Salto hacia atrás: ya conocemos la dirección destino
							dest->usada = true;
							int32_t disp = (int32_t)dest->direccion - (int32_t)direccion_actual;
							escribir_little_endian((uint32_t)disp,
												   &programa.bytes[dir_inicio + codigo.offsetDesplazamiento]);
						} else {
							// Salto hacia adelante: dejamos 0x00 y registramos para Fase 2 (Backpatching)
							ReferenciaPendiente ref;
							snprintf(ref.nombreEtiqueta, sizeof(ref.nombreEtiqueta), "%s", codigo.etiquetaDestino);
							ref.posicionDesplazamiento = dir_inicio + (uint32_t)codigo.offsetDesplazamiento;
							ref.direccionSiguienteInstruccion = direccion_actual;
							ref.tamanoDesplazamiento = 4;		// rel32 = 4 bytes
							ref.numeroLinea = inst.numeroLinea;
							ref.resuelta = false;

							if (!agregar_referencia(&referencias, ref)) {
								codigo_valido = false;
							}
						}
					}

					if (DEBUG) {
						printf("   [Dir: 0x%04X] Codigo preliminar: ", dir_inicio);
						imprimir_codigo_hexadecimal(&codigo);
					}
				}
			}

			inicio_linea = i + 1;
		}
	}

	int estado = 0;	// PARA AHORRAR LINEAS Y LIMPIAR TODO AL FINAL

	// Si hubo errores léxicos, sintácticos, de codificación o etiquetas duplicadas, abortamos aquí
	if (!codigo_valido) {
		perror("\nEnsamblado cancelado: se encontraron errores en el codigo fuente.\n");
		estado = -1;
		goto limpiar;
	}
//
/////////////////////////////////////////////////////////////////////////

/////////////////////////////////////////////////////////////////////////
// 		Paso 5. Resolución de referencias (BACKPATCHING) y salida final
//
	if (DEBUG) imprimir_referencias(&referencias);		// Muestra los saltos pendientes antes de parchar

	ErrorEnsamblado error;
	if (!resolver_referencias(&programa, &tabla, &referencias, &error)) {
		perror("\nEnsamblado cancelado: error al resolver etiquetas.\n");
		estado = -1;
		goto limpiar;
	}

	if (DEBUG) imprimir_tabla_simbolos(&tabla);			// Muestra direcciones finales y qué etiquetas se usaron
	verificar_etiquetas_sin_usar(&tabla);				// Emite advertencias si declaraste una etiqueta sin saltar a ella

	imprimir_buffer_hex(&programa);						// Imprime el código máquina final ya parchado
	if (guardar_binario("salida.bin", &programa)) {
		printf("\nArchivo binario generado exitosamente: salida.bin\n");
	}
//
/////////////////////////////////////////////////////////////////////////


	// Liberamos toda la memoria dinámica utilizada en todas las etapas
	limpiar:								// Jeje ensamblador
		liberar_referencias(&referencias);
		liberar_tabla(&tabla);
		liberar_buffer(&programa);
		liberar_tokens(tokens, total_tokens);
		liberar_lineas(lineas, total_lineas);

	return estado;		// VARIABLE USADA ANTERIORMENTE, 0 si es exitoso, -1 si hubo error
}
