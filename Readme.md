
# (Nuestro) Ensamblador IA-32 
Nuestro ensamblador sigue un diseño tipo Pipeline donde cada etapa transforma los datos, etapa por etapa, cada vez más cercana al código máquina, sin que los módulos dependan de los otros. Para la explicación de este vamos a abstraer cada módulo y únicamente mostrar como se conectan entre sí y qué datos se intercambian entre sí.






ESTO ES LO QUE YA SE TIENE BIEN ESTRUCTURADO
# Main:
Contiene los includes de todos los módulos y es el coordinador de los mismos.

De primeras comprueba que haya al menos un argumento (o archivo). En el futuro debemos limitar que acaben en .asm, de otra manera también es error.

Manda a llamar al modulo de lectura de archivo y después al lexer y regresa los tokens y se imprimen para corroborar que estén bien

# Módulos:
## Archivo
### (archivador.h)
No tiene mucha ciencia, solo son prototipos para utilizarse en main
### (archivador.c)
La primera parte es básicamente el código de la profesora que abre archivos, y si se le pasan argumentos incorrectos entonces retorna en -1. No tiene límite de archivos. **(IMPORTANTE QUE EN EL FUTURO SE HAGAN TANTOS ARCHIVOS DE SALIDAS COMO SE DEN** o en su defecto limitarlo a solo uno lol).

Hay una explicación más a fondo dentro del código en sí.
Se utiliza una función `getline` (propia de stdio.h) que recorre un archivo y regresa cada línea hasta encontrar el fin del archivo. Por cosa de la función mantiene '\n' el cual se quita ahí mismo (mediante strcspn que también está explicado en el documento). Cada línea se va guardando en memoria dinámica, un doble apuntador que guarda cada linea. Posteriormente se cierra el archivo.

Más explicación a fondo en el archivo en sí :3

## Léxico
### (lexer.h)
No tiene mucha ciencia, se declaran los tipos de token mediante enum y la estructura de cada token. Ademas de los pertinentes prototipos para usarse en main.