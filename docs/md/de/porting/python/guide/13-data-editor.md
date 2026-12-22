# 13. Der Daten-Editor

[Italiano](../../../../it/porting/python/guide/13-data-editor.md) · [English](../../../../en/porting/python/guide/13-data-editor.md) · [Français](../../../../fr/porting/python/guide/13-data-editor.md) · [Español](../../../../es/porting/python/guide/13-data-editor.md) · [Index](../00-index.md)

`pokelib_editor` ist ein Desktop-Werkzeug in Qt, um die Spieldaten zu bearbeiten, ohne das JSON anzufassen. Es liegt in `tools/editor/` und gehört nicht zur Bibliothek: Ein Spiel linkt es nie.

## Kompilieren und starten

Es braucht Qt 6 (oder Qt 5) Widgets, zum Beispiel `qt6-qtbase-devel` unter Fedora. Ohne Qt überspringt CMake es, und alles andere wird wie gewohnt kompiliert. `-DPOKELIB_BUILD_TOOLS=OFF` schließt den ganzen Ordner `tools` aus.

```
build/Debug/tools/editor/pokelib_editor data/
```

Übergib einen beliebigen Datenordner: `data/` (die Basis, ohne Spielinhalte), `tests/data/` (die vollständige Testwelt, nützlich, um zu sehen, wie ein Spiel aufgebaut ist) oder den Override-Ordner deines Spiels (`data_override_directory`). Um dein eigenes Spiel zu erstellen, gehst du von `data/` aus und fügst Karten, Gebäude, Läden, Trainer und Quests mit den Seiten des Editors hinzu. Ohne Argument benutze **File > Open data folder...**.

## Eine Seite pro Kategorie

Die Seitenleiste gruppiert die Daten so, wie du über ein Spiel nachdenkst. Jede Kategorie hat ihr eigenes Formular, gebaut für das, was sie enthält.

| Gruppe | Kategorie | Was die Seite bietet |
|--------|-----------|----------------------|
| Pokémon | **Pokémon** | Typen, Fähigkeiten und versteckte Fähigkeiten als Dropdown-Menüs, sechs Basiswerte, Wachstumskurve, vergebene EVs, Tabelle der gelernten Attacken (Level + Attacke), Entwicklungen (Level oder Item) und wo es lebt (Karte, Gelände, Level, Gewicht, Tageszeit) |
| | **Moves** | Typ, Kategorie, Stärke, Genauigkeit, AP, Priorität, Ziel und eine Liste von Effekten, bei der jeder Typ nur seine eigenen Felder zeigt |
| | **Abilities** | Die Effekte (Bonus bei wenigen KP, Status bei Kontakt, Immunität gegen einen Typ, Immunität gegen einen Status) mit ihren Feldern |
| | **Items** | Kategorie, Preis, Stapel, Effekte bei Benutzung und was es tut, wenn es getragen wird |
| Personen | **Trainers** | Klasse, Geschlecht, KI, Belohnung, ein Team aus Karten (Art, Level, Wesen, Fähigkeit, getragenes Item, Attacken, IVs), der Beutel und die Sprüche |
| Welt | **Quests** | Bedingungen, Ziele und Belohnungen |
| | **Shops** | Eine Warentabelle: Item und optionaler Preis |
| | **Buildings** | Art, Laden, Dienste, Innenraum; ein Raster **Footprint and door** und ein Reiter **Interior** mit der Innenkarte als Tile-Raster |
| | **Maps** | Der Raster-Editor (siehe unten) |
| Regeln und Einstellungen | **World** | Startposition, Tile-Typen, Tageszeiten, Story-Flags, Gebäudearten, Verkaufsprozentsatz |
| | **Game limits**, **Battle rules**, **Natures**, **Growth rates** | Die Zahlen des Spiels, jeweils mit Beschriftung und gültigem Bereich |
| | **Types** | Die Wirksamkeitstabelle als farbige Matrix: Klicke auf eine Zelle, um x1, x2, x1/2, 0 durchzuschalten |
| Texte | **Texts and languages** | Jeder Text nebeneinander in allen Sprachen, mit Filter und Schalter „nur fehlende“ |
| Erweitert | **Raw JSON files** | Ein Baum-Editor für jede beliebige Datei, für das, was die Formulare nicht abdecken |

Alles, was auf etwas anderes verweist, ist ein **Dropdown-Menü**, das mit deinen Daten gefüllt wird: Die Liste der Attacken zeigt deine Attacken, die der Karten deine Karten, die Flags kommen aus den Welteinstellungen. Eine neue Attacke erscheint in jedem Menü, sobald du sie speicherst.

## Neu, duplizieren, löschen

Jede Liste hat **New Pokémon** (oder move, item, trainer...), **Duplicate** und **Delete**.

- **New** fragt nach einer Id, erzeugt die Datei mit gültigen Anfangswerten und setzt die Id als vorläufigen Namen in jeder Sprache ein, sodass die Texte sofort existieren. Danach füllst du die Details aus und drückst **Save**.
- **Duplicate** kopiert die Entität und ihre Texte unter einer neuen Id.
- **Delete** löscht die Datei und ihre Texte. Die Bestätigung listet die anderen Dateien auf, die die Id nennen. Sie werden nicht angefasst; **Tools > Validate data** (`F5`) listet sie auf.

Die Id einer bestehenden Entität ist fest: Um sie umzubenennen, dupliziere und lösche.

## Die Namen neben den Daten

Jedes Formular endet mit **Names and texts**: ein Feld pro Sprache für den Namen, die Beschreibung der Fähigkeit, die Sprüche des Trainers und so weiter. Sie werden zusammen mit der Entität in `locales/*.json` gespeichert, du bearbeitest also nie von Hand eine Sprachdatei.

## Karten und Gebäude

Der Karten-Editor ist ein Raster mit einer Zelle pro Tile.

- **Tile**: Wähle eines in der Palette (nach Typ eingefärbt) und klicke oder ziehe, um zu malen.
- **Gebäude, Trainer, Ausgänge**: Ziehe eine Id aus der Palette auf das Raster. Das Gebäude wird in realer Größe mit abgedunkelter Tür gezeichnet. Positionen außerhalb der Karte oder überlappend mit einem anderen Gebäude oder Platzhalter werden abgelehnt.
- **Verschiebe** ein platziertes Element, indem du es ziehst. **Edit selected...** öffnet ein Formular mit Menüs für Karte, Trainer, Gebäude und Flags. **Add event marker...** setzt eine Event-Id; die Events schreibst du in deinem Spiel.
- **Map size...** ändert die Größe des Rasters. **New map** erzeugt eine Karte mit einem begehbaren Raster.

Ein Gebäude hat in der Welt keine eigene Karte; der Reiter **Footprint and door** legt seine Größe in Tiles fest und wo die Tür liegt (klicke auf eine Zelle). Mit dem Werkzeug **Paint the facade** ziehst du Tiles auf den Grundriss, um zu zeichnen, wie das Gebäude von außen aussieht (`facade` in seiner Datei); **Clear facade** entfernt sie. Die Fassade wird auch auf dem Raster der Karte gezeichnet. Der Reiter **Interior** ist die Innenkarte als Raster, das du mit Tiles bemalst, genau wie jede andere Karte. **Create interior map** erzeugt `maps/<gebäude>_inside.json` und verknüpft es.

## Speichern und validieren

**Edit > Undo** (`Ctrl+Z`) und **Redo** (`Ctrl+Shift+Z`) gehen die Änderungen der geöffneten Entität durch (Formularfelder, Kartenraster, Grundriss und Fassade), bis zu 200 Schritte, bis du eine andere Entität öffnest. Die in die Namensfelder geschriebenen Texte bleiben beim Rückgängigmachen, wie sie sind. In einem Textfeld bleibt beim Schreiben sein eigenes Rückgängig erhalten.

**Save** schreibt die Entität und ihre Texte. Die Seitenleiste markiert Seiten mit ungespeicherten Änderungen mit `*`, und das Wechseln der Entität oder das Schließen fragt vorher, ob sie verworfen werden sollen. **Tools > Validate data** (`F5`) speichert und lädt den gesamten Ordner mit dem Lader der Bibliothek und meldet daher dieselben Fehler, mit Angabe der Datei. Die Dateien behalten die Reihenfolge der Schlüssel, daher lässt das Speichern von etwas, das du nicht geändert hast, es unverändert.
