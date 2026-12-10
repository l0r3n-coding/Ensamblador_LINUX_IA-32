
# (Nuestro) Ensamblador IA-32 
## Arquitectura general:
Nuestro ensamblador sigue un diseño tipo Pipeline donde cada etapa transforma los datos, etapa por etapa, cada vez más cercana al código máquina, sin que los módulos dependan de los otros. Para la explicación de este vamos a abstraer cada módulo y únicamente mostrar como se conectan entre sí y qué datos se intercambian entre sí.

(Inserte la imagen que dibujé)

## Módulos:
### Coordinador (main.c)
- **Entrada:** `argv` (archivo asm a leer)
- **Salida:** `0` (éxito) o `-1` (error) en la terminal, además de coordinar la generación de salida.bin
Actúa como puente central conectando las entradas y salidas de todos los módulos. La responsabilidad del coordinador es validar los argumentos, el reporte de los errores  globales  y liberar la memoria utilizada. mediante un `goto limpiar`.
### Lectura de archivo
#### (archivador.h/.c)
- **Entrada:** `.asm` (Ruta del archivo)
- **Salida:** `.char **` (Arreglo dinámico con cada linea sin `\n`)
Lee lineas de longitud arbitraria sin interpretar su contenido
Más explicación a fondo en el archivo en sí :3
(Inserte imagen 2)
### Léxico 
#### (lexer.h/.c)
- **Entrada:** `.char **` (Líneas crudas)
- **Salida:** `Token *` (Arreglo dinámico  de tokens delimitado por `TOKEN_FIN_LINEA`)
Ignora espacios y comentarios, clasifica lexemas individuales (mnemónicos, registros, directivas, literales en decimal/hexadecimal/binario, símbolos e identificadores) mediante tablas y registra la línea y columna exacta de cada elemento.
### Sintáctico 
#### (parser.h/.c)
- **Entrada:** `Token` (Múltiples token por líneas)
- **Salida:** `Instruccion` (struct con etiqueta opcional, mnemómico y hasta 2 operandos)
Valida gramática de la línea y valida expresiones de direccionamiento de memoria entre corchetes.

### Codificador
#### (encoder.h/.c)
- **Entrada:** `Instruccion` (estructura validada por el parser).
- **Salida:** `CodigoMaquina` (`struct` con hasta 16 bytes generados, longitud y datos de salto).
-Traduce las instrucciones a sus _opcodes_ binarios de IA-32. Calcula los bytes **ModR/M** y **SIB** mediante operaciones a nivel de bits, selecciona automáticamente desplazamientos de 8 o 32 bits, convierte valores inmediatos a formato _Little-Endian_ y deja ceros temporales (`0x00000000`) en las instrucciones de salto (`JMP`, `JE`, ... ) para su posterior resolución.