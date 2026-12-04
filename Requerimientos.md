
Esto lo redacto como voy pudiendo jaja, así como van las entregas:

# TERCERA ETAPA

Infraestructura inicial del ensamblador IA-32 en C. Implementar
- Módulo de lectura del archivo fuente
- Analizador léxico capaz de identificar los elementos que componen el código fuente

%%Sirve de que quito algunos comentarios para no saturar los códigos%%
### 1. Módulo de lectura del archivo fuente
- [ ] Abre un archivo fuente
- [ ] Lo lee línea por línea
- [ ] Almacena las líneas en memoria dinámica
- [ ] Conserva el número de línea
- [ ] No interpreta el contenido del archivo

### 2. Módulo de análisis léxico
A partir de las líneas entregadas por el módulo de lectura, implementar un analizador que identifique y clasifique los elementos léxicos.
- Mnemonicos
- Registros
- Identificadores y etiquetas
- Números décimales y hexadecimales.
- Comas
- Corchetes
- Signos aritméticos
- Directivas
- Comentarios
- Fin de línea

### 3. Estructura de datos para los tokens
Estructura sugerida 
```c
typedef enum {
	TOKEN_MNEMONICO,
	TOKEN_REGISTRO,
	TOKEN_IDENTIFICADOR,
	TOKEN_NUMERO,
	TOKEN_COMA,
	TOKEN_CORCHETE_ABRE,
	TOKEN_CORCHETE_CIERRA,
	TOKEN_OPERADOR,
	TOKEN_DIRECTIVA,
	TOKEN_COMENTARIO,
	TOKEN_FIN_LINEA,
	TOKEN_DESCONOCIDO
} TipoToken;
typedef struct {
TipoToken tipo;
char *lexema;
size_t numeroLinea;
size_t columna;
} Token;
```

## ENTREGABLES (Pruebas en este caso) DE 3A ETAPA

- Proyecto organizado y compilable
- Módulo de lectura implementado
- Estructuras de datos para los tokens
- *Archivo de ejemplo con instrucciones IA-32*
- *Evidencias de pruebas*
- *README con instrucciones de compilación y explicación de los módulos*

