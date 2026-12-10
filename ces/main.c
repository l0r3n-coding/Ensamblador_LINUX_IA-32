// Comandos de github pq luego se me olvida
// git add .
// git commit -m ""
// git push

// Comandos para correr
//		make
// 		./ensamblador [archivo].asm

// 1 para true, 0 para false | Mostrar la impresión cada vez
#define DEBUG_SWITCH 0

#include <stdio.h>

#include "archivador.h"		// MÓDULOS DE TERCERA ETAPA
#include "lexer.h"

#include "parser.h"			// MÓDULOS DE LA CUARTA ETAPA

int main(int argc, char *argv[])
{
	////////////////////////////////////////////
	bool DEBUG = DEBUG_SWITCH;	// ¿Mostrar mensajes de debug? (Cambiar al inicio del codigo)
	////////////////////////////////////////////

	if (argc<2){
		printf("Error, faltan argumentos.\nUso: %s <archivo.asm>\n", argv[0]);
		/* Explicación intuitiva de como utilizar bien el programa mostrando lo que
			el usuario escribió y lo que le falta :3 */
		return -1; 
	}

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
// 		Paso 3: Análisis sintáctico
//
    if(DEBUG) printf("\n.-.-.- ANALISIS SINTACTICO -.-.-.\n");
    int inicio_linea = 0;
    bool codigo_valido = true;		// Asumimos que el código es válido hasta encontrar un error

    for (int i = 0; i < total_tokens; i++) {
        if (tokens[i].tipo == TOKEN_FIN_LINEA) {
            size_t cant_tokens_linea = (size_t)(i - inicio_linea);
            Instruccion inst;

            // Si analizar_instrucción devuelve falso, ya imprimió el error y solo marcamos el archivo como no válido
            if (!analizar_instruccion(&tokens[inicio_linea], cant_tokens_linea, &inst)) {	// bool
                codigo_valido = false;
            } else {
            	if(DEBUG) imprimir_instruccion(&inst);			// Solo en debug se imprimen
            }

            inicio_linea = i + 1;
        }
    }
    // Si hubo al menos un error sintáctico se libera la memoria y regresamos error
    if(!codigo_valido) {
    	perror("\nEnsamblado cancelado: Error sintáctico.\n");
    	liberar_tokens(tokens, total_tokens);
		liberar_lineas(lineas, total_lineas);
		return -1;
    }
//
/////////////////////////////////////////////////////////////////////////

    /// AQUÍ VA EL CODIFICADOR Y BACKPATCHER

	// Liberamos lo utilizado (Puede ser entre modulos o al final, se debe de ver después)
    liberar_tokens(tokens, total_tokens);
    liberar_lineas(lineas, total_lineas);

	return 0;
}
