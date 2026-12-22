# 13. El editor de datos

[Italiano](../../it/guide/13-data-editor.md) · [English](../../en/guide/13-data-editor.md) · [Français](../../fr/guide/13-data-editor.md) · [Índice](../00-index.md)

`pokelib_editor` es una herramienta de escritorio en Qt para modificar los datos del juego sin tocar el JSON. Está en `tools/editor/` y no forma parte de la biblioteca: un juego nunca la enlaza.

## Compilar y arrancar

Requiere Qt 6 (o Qt 5) Widgets, por ejemplo `qt6-qtbase-devel` en Fedora. Sin Qt, CMake lo omite y todo lo demás se compila como siempre. `-DPOKELIB_BUILD_TOOLS=OFF` excluye toda la carpeta `tools`.

```
build/Debug/tools/editor/pokelib_editor data/
```

Pasa una carpeta de datos cualquiera: `data/` (la base, sin contenidos de juego), `tests/data/` (el mundo de prueba completo, útil para ver cómo es un juego) o la carpeta de override de tu juego (`GameOptions::dataOverrideDirectory`). Para crear tu juego parte de `data/` y añade mapas, edificios, tiendas, entrenadores y misiones con las páginas del editor. Sin argumento usa **File > Open data folder...**.

## Una página por categoría

La barra lateral agrupa los datos como razonas sobre un juego. Cada categoría tiene su propio formulario, construido para lo que contiene.

| Grupo | Categoría | Qué ofrece la página |
|--------|-----------|----------------------|
| Pokémon | **Pokémon** | Tipos, habilidades y habilidades ocultas como menús desplegables, seis estadísticas base, curva de crecimiento, EV cedidos, tabla de los movimientos aprendidos (nivel + movimiento), evoluciones (nivel u objeto) y dónde vive (mapa, terreno, niveles, peso, hora del día) |
| | **Moves** | Tipo, categoría, potencia, precisión, PP, prioridad, objetivo y una lista de efectos donde cada tipo muestra solo sus propios campos |
| | **Abilities** | Los efectos (bonus con pocos PS, estado al contacto, inmunidad a un tipo, inmunidad a un estado) con sus campos |
| | **Items** | Categoría, precio, pila, efectos al usarlo y qué hace si se lleva equipado |
| Personas | **Trainers** | Clase, sexo, IA, premio, un equipo de fichas (especie, nivel, naturaleza, habilidad, objeto equipado, movimientos, IV), la mochila y las frases |
| Mundo | **Quests** | Condiciones, hitos y recompensas |
| | **Shops** | Una tabla de mercancía: objeto y precio opcional |
| | **Buildings** | Tipo, tienda, servicios, interior; una cuadrícula **Footprint and door** y una ficha **Interior** con el mapa interno como cuadrícula de tiles |
| | **Maps** | El editor de cuadrícula (mira más abajo) |
| Reglas y ajustes | **World** | Posición inicial, tipos de tile, momentos del día, flags de historia, tipos de edificio, porcentaje de venta |
| | **Game limits**, **Battle rules**, **Natures**, **Growth rates** | Los números del juego, cada uno con etiqueta e intervalo válido |
| | **Types** | La tabla de eficacias como matriz coloreada: haz clic en una celda para rotar x1, x2, x1/2, 0 |
| Textos | **Texts and languages** | Cada texto en paralelo en todos los idiomas, con filtro e interruptor «solo los que faltan» |
| Avanzado | **Raw JSON files** | Un editor en árbol para cualquier archivo, para lo que los formularios no cubren |

Todo lo que remite a otra cosa es un **menú desplegable** relleno con tus datos: la lista de movimientos muestra tus movimientos, la de mapas tus mapas, los flags llegan de los ajustes del mundo. Un movimiento nuevo aparece en cada menú en cuanto lo guardas.

## Nuevo, duplicar, eliminar

Cada lista tiene **New Pokémon** (o move, item, trainer...), **Duplicate** y **Delete**.

- **New** pide un id, crea el archivo con valores iniciales válidos y pone el id como nombre provisional en cada idioma, así los textos existen enseguida. Después rellenas los detalles y pulsas **Save**.
- **Duplicate** copia la entidad y sus textos con un id nuevo.
- **Delete** elimina el archivo y sus textos. La confirmación enumera los demás archivos que citan el id. No se tocan; **Tools > Validate data** (`F5`) los enumera.

El id de una entidad existente es fijo: para renombrarla, duplica y elimina.

## Los nombres junto a los datos

Cada formulario termina con **Names and texts**: un campo por idioma para el nombre, la descripción de la habilidad, las frases del entrenador y así sucesivamente. Se guardan en `locales/*.json` junto con la entidad, así que nunca modificas a mano un archivo de idioma.

## Mapas y edificios

El editor de mapas es una cuadrícula con una celda por tile.

- **Tile**: elige uno en la paleta (coloreada por tipo) y haz clic o arrastra para pintar.
- **Edificios, entrenadores, salidas**: arrastra un id desde la paleta a la cuadrícula. El edificio se dibuja a su tamaño real con la puerta oscurecida. Las posiciones fuera del mapa o superpuestas a otro edificio o marcador se rechazan.
- **Mueve** un elemento colocado arrastrándolo. **Edit selected...** abre un formulario con menús para mapa, entrenador, edificio y flag. **Add event marker...** coloca un id de evento; los eventos se escriben en tu juego.
- **Map size...** redimensiona la cuadrícula. **New map** crea un mapa con una cuadrícula transitable.

Un edificio no tiene un mapa propio en el mundo; la ficha **Footprint and door** fija su tamaño en tiles y dónde está la puerta (haz clic en una celda). Con la herramienta **Paint the facade** arrastras los tiles sobre la huella para dibujar cómo es el edificio visto desde fuera (`facade` en su archivo); **Clear facade** la quita. La fachada se dibuja también en la cuadrícula del mapa. La ficha **Interior** es el mapa interno como cuadrícula que pintas con los tiles, exactamente como cualquier otro mapa. **Create interior map** crea `maps/<edificio>_inside.json` y lo conecta.

## Guardar y validar

**Edit > Undo** (`Ctrl+Z`) y **Redo** (`Ctrl+Shift+Z`) recorren los cambios de la entidad abierta (campos del formulario, cuadrícula del mapa, huella y fachada), hasta 200 pasos, hasta que abres otra entidad. Los textos escritos en los campos de los nombres se quedan como están cuando deshaces. Dentro de un campo de texto, mientras escribes, queda su propio deshacer.

**Save** escribe la entidad y sus textos. La barra lateral marca con `*` las páginas con cambios sin guardar, y cambiar de entidad o cerrar pide antes confirmación para descartarlos. **Tools > Validate data** (`F5`) guarda y carga toda la carpeta con el cargador de la biblioteca, así que señala los mismos errores, indicando el archivo. Los archivos mantienen el orden de las claves, así que guardar lo que no has cambiado lo deja idéntico. Se guarda con `Ctrl+S` (`Ctrl+Shift+S` guarda todas las páginas).
