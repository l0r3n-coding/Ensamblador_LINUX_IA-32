
Aquí se documentan todos los cambios realizados a los códigos :D

---
# Versión 1.0 (10 Dic)
## General:
DEMASIADOS cambios. involucrando:
- YA COMPILA AHSASJJJDKFKKFKNDNMXKKCLSL
- **main.c:** la conexión a absolutamente todo, además de unos cuantos cambios a como abrir archivos. Además, se metió un salto para no limpiar todo varias veces con una variable de ESTADO. Básicamente el return 0/-1 que solo cambia depende de si fué exitoso o no. Entonces, se vuelve `return estado;`
- **lexer.c:** las 3 funciones (es_registro/mnemonico/directiva) hacian lo mismo, por lo que se cambió a una sola `en_lista`
- `encoder.c/h`, `simbolos.c/h`, `backpatching.c/h` añadidos
- Cambiado el makefile, por supuesto
# Versión 0.2 (9 Dic)
## General:
- Mejorado el main.c con herramienta de debug y separación de los módulos además de añadir el parser
- Agregado el parser.c y parser.h que ya compilan
- Agregado el Makefile que compila todo a la vez
- Los códigos de clase se añadieron al repositorio
- Limpiado el lexer de los comentarios de pruebas que utilizaban el formato anterior
- Borré los requerimientos por que creo no se necesitan 

# Versión 0.1 (4 Dic)
### Básicamente la primera versión antes de rediseñar el github
## General:
- Añadidos los archivos de la 3a etapa (Módulo de archivos, lexer.h y lexer.c)
- SE HIZO MAIN.C para separar el de archivos del coordinador principal
- SE HIZO UN ARCHIVADOR.H PARA SEPARAR DE MAIN
## Archivador.c
No quiero re escribir lo que puse, asi que ahi van mis comentarios del código
```c
/* 
	26-Nov ESTOY REALIZANDO CAMBIOS		VER. 0.1
		- Añadidos string.h y lexer.h
		- 29-Nov se mejoró la documentación y legibilidad
*/
```
- Soy imbecil (Chris) y traté al modulo de archivo como main entonces estuve cambiando su estructura para mantenerlo separado de main :]
	- Todo es básicamente hasta la conexión con el lexer que la dejé en main (obviamente)
	- Por lo tanto, la chamba de este modulo es unicamente abrir el archivo, separarlo en lineas y cerrarse
	- En lo del 26-Nov puse que quitamos `liberar_lineas`, pues está MAAAAAAAAAAAAAAAAAAAAAAAAAAAL por que eso se tiene que hacer en main, entonces lo volví a poner aqui y en el header de archivador para que se utilice en main hasta el final que ya no se requieran las lineas y se hayan pasado a los módulos pertinentes
## Lexer (header)
- Incluido stddef
- Añadido token de fin de linea
- Se añadió "columna" en Token (No lo tenía xd)
- Se añadieron los prototipos de las funciones para la conexión en el modulo de archivo
## Lexer
- **PRINCIPAL CAMBIO:** Al final cambié los interminables ifs con "tablas" (Un maldito array con todos los posibles lexemas)
- Cambiadas las funciones que buscan si son registros mnemonicos o directivas que buscan en las tablas anteriores
	- Solo cambié la explicaciones de decimal hexadecimal binario, no moví otra cosa
	- Lo mismo en TipoToken, solo que cambié la visibilidad de los ifs del final para que se vea mejor
- Cambiada dos lineas en analizar lineas que se podia hacer más chicas
- Cambiadas las lineas que requieren columna en agregar token
- Añadida una funcion que devuelve el nombre del token
- Además, cambié el orden de la impresión de los tokens
- La ultima cosa es que cambié la legibilidad de una pare para comas y corchetes jaja
---