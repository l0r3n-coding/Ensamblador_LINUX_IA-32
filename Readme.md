
# (Nuestro) Ensamblador IA-32 
## Arquitectura general:
Nuestro ensamblador sigue un diseño tipo Pipeline donde cada etapa transforma los datos, etapa por etapa, cada vez más cercana al código máquina, sin que los módulos dependan de los otros. Para la explicación de este vamos a abstraer cada módulo y únicamente mostrar como se conectan entre sí y qué datos se intercambian entre sí.

(Inserte la imagen que dibujé)

## Módulos:
### Coordinador (main.c)
- **Entrada:** `argv` (archivo asm a leer)
- **Salida:** `0` o `-1` en la terminal (Ejecución de los módulos exitosamente o no)
Su responsabilidad es conectar los módulos y ser el coordinador de los mismos. Además de errores globales y liberar la memoria utilizada.
### Lectura de archivo
#### (archivador.h/.c)
- **Entrada:** `.asm` (Ruta del archivo)
- **Salida:** `.char **` (Arreglo dinámico con cada linea)
Lee lineas de longitud arbitraria sin interpretar su contenido
Más explicación a fondo en el archivo en sí :3
(Inserte imagen 2)
### Léxico 
#### (lexer.h/.c)
- **Entrada:** `.char **` (Líneas)
- **Salida:** `Token *` (Arreglo dinámico de cada operando)
Clasifica los lexemas individuales y registra la línea y columna

### Sintáctico 
#### (parser.h)
- **Entrada:** `Token` (Múltiples token por líneas)
- **Salida:** `Instruccion` (struct de cada instrucción)
Valida gramática, clasifica los operandos y detecta errores estructurales.