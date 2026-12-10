////////////////////////////////////////////////////////
//			MÓDULO DE ARCHIVO
////////////////////////////////////////////////////////


// ESTE ARCHIVO (Y los otros) están pensados para verse a lo ancho de la pantalla
//   Pues, es forma mía (Christian) de documentar, en mi opinión es más facil de
//   Leer a lo ancho, mantiene el codigo aparte de los comentarios para no abrumar al que leé
//		(Tampoco es perfecto eh, a veces hay lineas muy largas y se requiere documentar más)
//		(También puedo estar pendejo y decir que comento de la verga, también es valido .w.)

#include <stdio.h>
#include <stdlib.h>
#include <string.h>					// Faltaba este jaja

#include "archivador.h"				// Para realizar la conexión a main

char **leer_archivo(const char *nombre_archivo, int *total_lineas) {
	*total_lineas = -1;				/* Ya que no se da un total, decimos que es -1
										Util por si no se pudo leer, -1 es error*/

	// Estructura de apertura de archivo sacada de clase :D
	// 		Dividida en dos, la parte de if (argc<2) está en main

	FILE *archivo = fopen(nombre_archivo,"r");		// Abrimos archivo en lectura

	if(archivo == NULL){ perror("No se pudo abrir el archivo"); return NULL; }
					// Invitado especial perro

	////////// PARTE QUE GUARDA LAS LINEAS LEIDAS ///////////////

	char **lineas = NULL;			// Doble apuntador, almacena la direccion de cada cadena
	char *linea_actual = NULL;		// Apuntador a la línea que se está leyendo
	int n = 0;						// Contador del numero de linea
	size_t len = 0;					// Tamaño de la cadena (NOTA 1* PARA SIZE_T)

	
	// Función de string.h (NOTA 2* PARA ENTENDER :P)
	while(getline(&linea_actual, &len, archivo)!= -1){			// No, no hay manera más sencilla, ESTA es la manera sencilla xd

		linea_actual[strcspn(linea_actual, "\n")] = '\0';		// (NOTA 3* PARA ESTRUCTURA) Es necesario quitarle el salto por cosa de getline

		char **temp = realloc(lineas, (n+1)*sizeof(char*));		// [NOTA 4*] Nueva línea que es identica, pero utilizando un doble apuntador temporal
		if (temp == NULL){										// Si de alguna manera llega a fallar en asignar memoria:
			perror("Error en REALLOC al asignar memoria!!");
			free(linea_actual);
			liberar_lineas(lineas, n);							// Liberamos y cerramos el archivo de manera correcta
			fclose(archivo);
			return NULL;										// No regresa nada PERO total_lineas sigue siendo -1, por lo q es error
		}
		lineas = temp;											// Si no hubo error, ahora si, se pasa la linea al doble apuntador

		lineas[n] = linea_actual;								// Se copia la dirección de memoria donde getline guardó la linea leída, en la
		linea_actual = NULL;									//   posición actual del arreglo (por ejemplo, 0)
		len = 0;												// Y reiniciamos todo
		n++;
	}

	free(linea_actual);											// Aparentemente getline deja una linea actual demás entonces se limpia
	fclose(archivo);											// Ya que ya se leyó, se cierra :]

	*total_lineas = n;											// GUARDAMOS el total de lineas en la variable de main
	return lineas;												// Y claramente regresamos las líneas en sí
}

void liberar_lineas(char **lineas, int total_lineas) {
	if (lineas == NULL) return;							// Si ya están liberadas no se hace nada

	for (int i = 0; i < total_lineas; i++) {			// Se libera cada linea y el arreglo principal
		free(lineas[i]);
	}
	free(lineas);
}


/* NOTAS (Para no llenar de comentarios, especie de documentación)

	1. 	size_t es REQUERIDO por el getline de abajo, el cual es básicamente un int de puros 
		positivos. Se pensaba dejar int pero daba errores y pues.

	2. 	¿Como funciona getline? Este, a grandes razgos, pide memoria nueva mediante malloc: 
		&linea_actual (la cual es NULL) y len (el cual es 0), getline pide memoria mediante 
		malloc automaticamente del tamaño exacto para leer la linea. Además, la lee hasta 
		que encuentra un \n (incluido por defecto), y cuando se queda sin lineas, arroja un -1.

			Por eso, se compara hasta que arroje un '-1', y se le quita el '\n' despues. Este
			no se puede quitar de manera más eficiente por cosa de la función en sí

	3. 	' linea_actual[strcspn(linea_actual, "\n")] = '\0'; '
		strcspn (string complimentary span) es una función de string.h que cuenta cuantos
		cuantos caracteres hay antes de encontrar un caracter o cadena en especifico (en
		este caso "\n"), por ejemplo en "MOV EAX, 1\n" devuelve un 10 y se reemplaza en la linea.

			Por ende, es como decir linea_actual[10] = '\0', reemplazando el salto por un nulo
			pero en cada linea, obviamente

	4. 	' lineas = realloc(lineas, (n+1)*sizeof(char*)); ' <-- LINEA ORIGINAL
		Originalmente, esta era la linea, pero se tiene que preever que
		realloc falle y llegue a devolver NULL, para eso se usa una variable temporal.

			Realloc reajusta el arreglo de lineas (Como se dijo antes, arreglo de direcciones)
			añadiendo otro espacio de dirección (char*). Además de que es multiplicado por el
			numero de lineas hasta ahora, para aumentarlo de uno en uno

			En terminos sencillos, agrega una celda por cada linea que lee y la guarda ahi

*/
////////////////////////////////////////////////////////
//			MÓDULO DE ARCHIVO
////////////////////////////////////////////////////////


// ESTE ARCHIVO (Y los otros) están pensados para verse a lo ancho de la pantalla
//   Pues, es forma mía (Christian) de documentar, en mi opinión es más facil de
//   Leer a lo ancho, mantiene el codigo aparte de los comentarios para no abrumar al que leé
//		(Tampoco es perfecto eh, a veces hay lineas muy largas y se requiere documentar más)
//		(También puedo estar pendejo y decir que comento de la verga, también es valido .w.)

#include <stdio.h>
#include <stdlib.h>
#include <string.h>					// Faltaba este jaja

#include "archivador.h"				// Para realizar la conexión a main

char **leer_archivo(const char *nombre_archivo, int *total_lineas) {
	*total_lineas = -1;				/* Ya que no se da un total, decimos que es -1
										Util por si no se pudo leer, -1 es error*/

	// Estructura de apertura de archivo sacada de clase :D
	// 		Dividida en dos, la parte de if (argc<2) está en main

	FILE *archivo = fopen(nombre_archivo,"r");		// Abrimos archivo en lectura

	if(archivo == NULL){ perror("No se pudo abrir el archivo"); return NULL; }
					// Invitado especial perro

	////////// PARTE QUE GUARDA LAS LINEAS LEIDAS ///////////////

	char **lineas = NULL;			// Doble apuntador, almacena la direccion de cada cadena
	char *linea_actual = NULL;		// Apuntador a la línea que se está leyendo
	int n = 0;						// Contador del numero de linea
	size_t len = 0;					// Tamaño de la cadena (NOTA 1* PARA SIZE_T)

	
	// Función de string.h (NOTA 2* PARA ENTENDER :P)
	while(getline(&linea_actual, &len, archivo)!= -1){			// No, no hay manera más sencilla, ESTA es la manera sencilla xd

		linea_actual[strcspn(linea_actual, "\n")] = '\0';		// (NOTA 3* PARA ESTRUCTURA) Es necesario quitarle el salto por cosa de getline

		char **temp = realloc(lineas, (n+1)*sizeof(char*));		// [NOTA 4*] Nueva línea que es identica, pero utilizando un doble apuntador temporal
		if (temp == NULL){										// Si de alguna manera llega a fallar en asignar memoria:
			perror("Error en REALLOC al asignar memoria!!");
			free(linea_actual);
			liberar_lineas(lineas, n);							// Liberamos y cerramos el archivo de manera correcta
			fclose(archivo);
			return NULL;										// No regresa nada PERO total_lineas sigue siendo -1, por lo q es error
		}
		lineas = temp;											// Si no hubo error, ahora si, se pasa la linea al doble apuntador

		lineas[n] = linea_actual;								// Se copia la dirección de memoria donde getline guardó la linea leída, en la
		linea_actual = NULL;									//   posición actual del arreglo (por ejemplo, 0)
		len = 0;												// Y reiniciamos todo
		n++;
	}

	free(linea_actual);											// Aparentemente getline deja una linea actual demás entonces se limpia
	fclose(archivo);											// Ya que ya se leyó, se cierra :]

	*total_lineas = n;											// GUARDAMOS el total de lineas en la variable de main
	return lineas;												// Y claramente regresamos las líneas en sí
}

void liberar_lineas(char **lineas, int total_lineas) {
	if (lineas == NULL) return;							// Si ya están liberadas no se hace nada

	for (int i = 0; i < total_lineas; i++) {			// Se libera cada linea y el arreglo principal
		free(lineas[i]);
	}
	free(lineas);
}


/* NOTAS (Para no llenar de comentarios, especie de documentación)

	1. 	size_t es REQUERIDO por el getline de abajo, el cual es básicamente un int de puros 
		positivos. Se pensaba dejar int pero daba errores y pues.

	2. 	¿Como funciona getline? Este, a grandes razgos, pide memoria nueva mediante malloc: 
		&linea_actual (la cual es NULL) y len (el cual es 0), getline pide memoria mediante 
		malloc automaticamente del tamaño exacto para leer la linea. Además, la lee hasta 
		que encuentra un \n (incluido por defecto), y cuando se queda sin lineas, arroja un -1.

			Por eso, se compara hasta que arroje un '-1', y se le quita el '\n' despues. Este
			no se puede quitar de manera más eficiente por cosa de la función en sí

	3. 	' linea_actual[strcspn(linea_actual, "\n")] = '\0'; '
		strcspn (string complimentary span) es una función de string.h que cuenta cuantos
		cuantos caracteres hay antes de encontrar un caracter o cadena en especifico (en
		este caso "\n"), por ejemplo en "MOV EAX, 1\n" devuelve un 10 y se reemplaza en la linea.

			Por ende, es como decir linea_actual[10] = '\0', reemplazando el salto por un nulo
			pero en cada linea, obviamente

	4. 	' lineas = realloc(lineas, (n+1)*sizeof(char*)); ' <-- LINEA ORIGINAL
		Originalmente, esta era la linea, pero se tiene que preever que
		realloc falle y llegue a devolver NULL, para eso se usa una variable temporal.

			Realloc reajusta el arreglo de lineas (Como se dijo antes, arreglo de direcciones)
			añadiendo otro espacio de dirección (char*). Además de que es multiplicado por el
			numero de lineas hasta ahora, para aumentarlo de uno en uno

			En terminos sencillos, agrega una celda por cada linea que lee y la guarda ahi

*/
