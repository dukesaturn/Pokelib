# 13. L'editor dei dati

[English version](../../en/guide/13-data-editor.md) · [Indice](../00-index.md)

`pokelib_editor` è uno strumento desktop in Qt per modificare i dati del gioco senza toccare il JSON. Sta in `tools/editor/` e non fa parte della libreria: un gioco non lo collega mai.

## Compilare e avviare

Richiede Qt 6 (o Qt 5) Widgets, per esempio `qt6-qtbase-devel` su Fedora. Senza Qt, CMake lo salta e tutto il resto si compila come sempre. `-DPOKELIB_BUILD_TOOLS=OFF` esclude l'intera cartella `tools`.

```
build/Debug/tools/editor/pokelib_editor data/
```

Passa una cartella di dati qualsiasi: `data/` (la base, senza contenuti di gioco), `tests/data/` (il mondo di prova completo, utile per vedere come è fatto un gioco) oppure la cartella di override del tuo gioco (`GameOptions::dataOverrideDirectory`). Per creare il tuo gioco parti da `data/` e aggiungi mappe, edifici, negozi, allenatori e quest con le pagine dell'editor. Senza argomento usa **File > Open data folder...**.

## Una pagina per categoria

La barra laterale raggruppa i dati come ragioni su un gioco. Ogni categoria ha il suo modulo, costruito per ciò che contiene.

| Gruppo | Categoria | Cosa offre la pagina |
|--------|-----------|----------------------|
| Pokémon | **Pokémon** | Tipi, abilità e abilità nascoste come menu a tendina, sei statistiche base, curva di crescita, EV ceduti, tabella delle mosse apprese (livello + mossa), evoluzioni (livello o strumento) e dove vive (mappa, terreno, livelli, peso, ora del giorno) |
| | **Moves** | Tipo, categoria, potenza, precisione, PP, priorità, bersaglio e un elenco di effetti dove ogni tipo mostra solo i propri campi |
| | **Abilities** | Gli effetti (bonus a pochi PS, stato al contatto, immunità a un tipo, immunità a uno stato) con i loro campi |
| | **Items** | Categoria, prezzo, pila, effetti quando si usa e cosa fa se tenuto |
| Persone | **Trainers** | Classe, sesso, IA, premio, una squadra di schede (specie, livello, natura, abilità, strumento tenuto, mosse, IV), lo zaino e le battute |
| Mondo | **Quests** | Condizioni, traguardi e ricompense |
| | **Shops** | Una tabella di merce: strumento e prezzo facoltativo |
| | **Buildings** | Tipo, negozio, servizi, interno; una griglia **Footprint and door** e una scheda **Interior** con la mappa interna come griglia di tile |
| | **Maps** | L'editor a griglia (vedi sotto) |
| Regole e impostazioni | **World** | Posizione iniziale, tipi di tile, momenti della giornata, flag di storia, tipi di edificio, percentuale di vendita |
| | **Game limits**, **Battle rules**, **Natures**, **Growth rates** | I numeri del gioco, ciascuno con etichetta e intervallo valido |
| | **Types** | La tabella delle efficacie come matrice colorata: clicca una cella per ruotare x1, x2, x1/2, 0 |
| Testi | **Texts and languages** | Ogni testo affiancato in tutte le lingue, con filtro e interruttore "solo mancanti" |
| Avanzate | **Raw JSON files** | Un editor ad albero per qualsiasi file, per ciò che i moduli non coprono |

Tutto ciò che rimanda a qualcos'altro è un **menu a tendina** riempito dai tuoi dati: l'elenco delle mosse mostra le tue mosse, quello delle mappe le tue mappe, i flag arrivano dalle impostazioni del mondo. Una mossa nuova compare in ogni menu appena la salvi.

## Nuovo, duplica, elimina

Ogni elenco ha **New Pokémon** (o move, item, trainer...), **Duplicate** e **Delete**.

- **New** chiede un id, crea il file con valori iniziali validi e mette l'id come nome provvisorio in ogni lingua, così i testi esistono subito. Poi compili i dettagli e premi **Save**.
- **Duplicate** copia l'entità e i suoi testi con un nuovo id.
- **Delete** elimina il file e i suoi testi. La conferma elenca gli altri file che ne citano l'id. Non vengono toccati; **Tools > Validate data** (`F5`) li elenca.

L'id di un'entità esistente è fisso: per rinominarla, duplica ed elimina.

## I nomi accanto ai dati

Ogni modulo finisce con **Names and texts**: un campo per lingua per il nome, la descrizione dell'abilità, le battute dell'allenatore e così via. Si salvano in `locales/*.json` insieme all'entità, quindi non modifichi mai a mano un file di lingua.

## Mappe ed edifici

L'editor mappe è una griglia con una cella per tile.

- **Tile**: scegline uno nella palette (colorata per tipo) e clicca o trascina per dipingere.
- **Edifici, allenatori, uscite**: trascina un id dalla palette sulla griglia. L'edificio è disegnato alla dimensione reale con la porta scurita. Le posizioni fuori mappa o sovrapposte a un altro edificio o segnaposto sono rifiutate.
- **Sposta** un elemento posato trascinandolo. **Edit selected...** apre un modulo con menu per mappa, allenatore, edificio e flag. **Add event marker...** posa un id di evento; gli eventi si scrivono nel tuo gioco.
- **Map size...** ridimensiona la griglia. **New map** crea una mappa con una griglia camminabile.

Un edificio non ha una mappa propria nel mondo; la scheda **Footprint and door** imposta la sua dimensione in tile e dove sta la porta (clicca una cella). Con lo strumento **Paint the facade** trascini i tile sull'impronta per disegnare com'è l'edificio visto da fuori (`facade` nel suo file); **Clear facade** la rimuove. La facciata viene disegnata anche sulla griglia della mappa. La scheda **Interior** è la mappa interna come griglia che dipingi con i tile, esattamente come ogni altra mappa. **Create interior map** crea `maps/<edificio>_inside.json` e lo collega.

## Salvare e validare

**Edit > Undo** (`Ctrl+Z`) e **Redo** (`Ctrl+Shift+Z`) ripercorrono le modifiche dell'entità aperta (campi del modulo, griglia della mappa, impronta e facciata), fino a 200 passi, finché non apri un'altra entità. I testi scritti nei campi dei nomi restano come sono quando annulli. Dentro un campo di testo, mentre scrivi, resta il suo annulla.

**Save** scrive l'entità e i suoi testi. La barra laterale segna con `*` le pagine con modifiche non salvate, e cambiare entità o chiudere chiede prima di scartarle. **Tools > Validate data** (`F5`) salva e carica l'intera cartella con il caricatore della libreria, quindi segnala gli stessi errori, indicando il file. I file mantengono l'ordine delle chiavi, quindi salvare ciò che non hai cambiato lo lascia identico. Si salva con `Ctrl+S` (`Ctrl+Shift+S` salva tutte le pagine).
