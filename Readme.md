<img width="2172" height="724" alt="image" src="https://github.com/user-attachments/assets/aa61a129-cfd5-46a7-b2d6-c44bf638e08a" />
# (Nuestro) Ensamblador IA-32 
## Arquitectura general:
Nuestro ensamblador sigue un diseño tipo Pipeline donde cada etapa transforma los datos, etapa por etapa, cada vez más cercana al código máquina, sin que los módulos dependan de los otros. Para la explicación de este vamos a abstraer cada módulo y únicamente mostrar como se conectan entre sí y qué datos se intercambian entre sí.

<img width="2172" height="724" alt="Diagrama del flujo del compilador y memoria" src="https://github.com/user-attachments/assets/78110db9-3f4a-4f71-b995-2c27e1bd1050" />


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
Traduce las instrucciones a sus _opcodes_ binarios de IA-32. Calcula los bytes **ModR/M** y **SIB** mediante operaciones a nivel de bits, selecciona automáticamente desplazamientos de 8 o 32 bits, convierte valores inmediatos a formato _Little-Endian_ y deja ceros temporales (`0x00000000`) en las instrucciones de salto (`JMP`, `JE`, ... ) para su posterior resolución.

### Tabla de símbolos y Backpatching
#### (símbolos.h/.c y backpatching.h/.c)
- **Entrada:** Etiquetas declaradas, referencias de salto pendientes y el búfer dinámico acumulado del programa (`BufferCodigo`).
- **Salida:** Archivo binario crudo `salida.bin` con todas las direcciones relativas resueltas.
- **Responsabilidad:**
    - **`simbolos`:** Almacena cada etiqueta junto con su dirección de memoria (contador de localidad), detecta etiquetas duplicadas y emite advertencias si alguna etiqueta declarada nunca fue utilizada.
    - **`backpatching`:** Resuelve los saltos hacia atrás de inmediato y guarda los saltos hacia adelante en una tabla de referencias cruzadas. Al finalizar la primera pasada, calcula cada desplazamiento relativo, verifica que quepa en rango con signo y sobrescribe los bytes reservados en el búfer final.

## Compilación y Ejecución
### Requisitos:
- `gcc` y utilidad `make` en LINUX
- (opcional) `objdump` y `nasm` para desensamblar y verificar el binario generado

```
# 1. Compilar todo el proyecto
make

# 2. Ensamblar un archivo fuente (debe terminar en .asm o .ASM)
#     (También cuenta con error si no es así)
./ensamblador prueba.asm

# 3. Inspeccionar el código máquina generado (salida.bin)
hexdump -C salida.bin
objdump -D -b binary -m i386 -M intel salida.bin

# 4. Limpiar archivos objeto y ejecutable
make clean
```

**NOTA:** Dentro de **main.c** definimos una macro `#define DEBUG_SWITCH 1` que permite activar o desactivar las tablas detalladas de tokens, instrucciones, referencias y símbolos en consola (Todo lo de depuración). En un caso normal, lo único que le interesa al usuario es el código generado y si hubieron errores, entonces estos se desactivan con `#define DEBUG_SWITCH 0`. Gracias :D
