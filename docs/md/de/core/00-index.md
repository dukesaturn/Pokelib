# core

[Italiano](../../it/core/00-index.md) · [English](../../en/core/00-index.md) · [Français](../../fr/core/00-index.md) · [Español](../../es/core/00-index.md) · [Index](../00-index.md)

`core` ist das Low-Level-Fundament unter Pokélib: Target `pokelib_core`, Namespace `pokelib::core`, Header in `core/include/pokelib/core/`. Es weiß nichts über Pokémon und hängt nie von `pokelib` ab.

**Ein Spiel benutzt es nicht.** Die Header von `core` liegen nicht im Include-Pfad eines Spiels, und kein öffentlicher Header von Pokélib nennt sie. Wenn du glaubst, im Spielcode etwas aus `core` zu brauchen, fehlt Pokélib eine Funktion auf Anwendungsebene: Füge sie zu `pokelib` hinzu. Dieser Abschnitt ist für alle, die an der Bibliothek selbst arbeiten.

| Teil | Was er tut | Seite |
|---|---|---|
| `IJsonService`, `IJsonNode`, `JsonValue` | liest JSON in einen typisierten Baum, schreibt JSON aus einem Wertebaum; versteckt `nlohmann_json` | [JSON](01-json.md) |
| `IResourceProvider` | liest Datendateien über relative Pfade aus Speicher, Festplatte oder Schichten | [Resource Provider](03-resources.md) |
| `Registry`, `TurnOrder`, `applyBounded` | generische Header-only-Bausteine, die die Kampf-Engine benutzt | [Primitive](02-primitives.md) |

## Regeln

- Alles wird mit den Factory-Funktionen aus `pokelib/core/CoreServices.hpp` erzeugt.
- Der einzige Ort, der `nlohmann/json.hpp` inkludiert, ist `core/src/NlohmannJsonService.cpp`.
- Die eingebetteten Daten (`data/**/*.json`) werden beim Build mit `cmake/embed_data.cmake` zu Bytes und in `pokelib_core` kompiliert.
- Jeder Teil hat einen Test in `tests/core/` und ein Beispiel in `examples/core/`.
- Entscheide bei jeder neuen Klasse, ob sie zu `core` gehört (technisch, ohne Spielwissen) oder zur Anwendung (Spielkonzept). Im Zweifel gehört sie zur Anwendungsebene.

Siehe die [Architektur](../01-architecture.md), um zu erfahren, wie `pokelib` `core` benutzt.
