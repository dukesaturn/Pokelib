# Pokélib-Dokumentation für Python

[Italiano](../../../it/porting/python/00-index.md) · [English](../../../en/porting/python/00-index.md) · [Français](../../../fr/porting/python/00-index.md) · [Español](../../../es/porting/python/00-index.md)

Pokélib ist die Regel-Engine eines Pokémon-Spiels. Sie weiß, wie Schaden berechnet wird, wann sich ein Pokémon entwickelt und was passiert, wenn du durch hohes Gras läufst oder einen Kampf verlierst. **Sie zeichnet nichts und liest keine Tastatur**: Das ist die Aufgabe deines Spiels.

Die Abmachung ist immer dieselbe:

```mermaid
flowchart LR
    giocatore["Der Spieler drückt eine Taste"] --> gioco["Dein Spiel"]
    gioco -- "fragt" --> lib["Pokélib"]
    lib -- "antwortet mit Daten" --> gioco
    gioco --> schermo["Grafik, Sound, Menüs"]
```

## Der Leitfaden

Die Kapitel folgen der Reihenfolge, in der ein Spiel Gestalt annimmt. Du kannst sie der Reihe nach lesen oder direkt zu dem springen, was du brauchst.

| # | Kapitel | Lies es, wenn du... |
|---|---|---|
| 0 | [Wie die Bibliothek denkt](guide/00-concepts.md) | Kontext, Daten, Modelle, Services, Events und `GameState` verstehen willst |
| 1 | [Erste Schritte](guide/01-first-steps.md) | die Bibliothek einbinden und verstehen willst, wie man sie benutzt |
| 2 | [Events: die Spielregeln](guide/02-events.md) | ändern willst, was passiert, ohne die Bibliothek anzufassen |
| 3 | [Pokémon](guide/03-pokemon.md) | Pokémon erzeugen, wachsen und sich entwickeln lassen willst |
| 4 | [Trainer, PC, Pokédex, Tausch und Eier](guide/04-trainers.md) | jemandem Pokémon geben willst |
| 5 | [Items und Beutel](guide/05-items.md) | Tränke, Bälle, TMs und getragene Items brauchst |
| 6 | [Kämpfe](guide/06-battles.md) | kämpfen lassen willst |
| 7 | [Text, Sprachen und Zufall](guide/07-text-and-random.md) | Text in der richtigen Sprache auf den Bildschirm schreiben willst |
| 8 | [Speichern und Laden](guide/08-saving.md) | den Fortschritt nicht verlieren willst |
| 9 | [Deine Inhalte](guide/09-your-content.md) | Arten, Attacken, Karten und alles Übrige selbst erfinden willst |
| 10 | [Die Welt](guide/10-world.md) | laufen, Häuser betreten und wilde Pokémon finden willst |
| 11 | [Menschen, Orte und Geschichte](guide/11-places-and-people.md) | Läden, Center, Trainer, Quests und Szenen brauchst |
| 12 | [Die Spielschleife](guide/12-game-loop.md) | alles zusammensetzen willst |
| 13 | [Der Daten-Editor](guide/13-data-editor.md) | Inhalte erstellen willst, ohne JSON zu schreiben |

Jedes Kapitel beginnt mit **Kurz gesagt**: die Aufrufe, die du brauchst, die Events, die ausgelöst werden, und was du ändern kannst. Wenn du es eilig hast, lies Kapitel 0, 2 und 12.

## Referenz

Die [Referenz](reference/00-index.md) listet Services, Modelle und Events auf: was sie tun, was du damit machen kannst und was du ersetzen kannst.

## „Ich möchte...“

| Ich möchte... | Gehe zu |
|---|---|
| reagieren, wenn etwas passiert | [Events](guide/02-events.md) |
| verstehen, warum ein Event nicht ausgelöst wird | [Liste](guide/02-events.md#warum-wird-mein-event-nicht-ausgelöst) |
| den Starter wählen lassen | [Events](guide/11-places-and-people.md#events) |
| einen Arenaleiter, der einen Orden gibt | [Trainer auf der Karte](guide/11-places-and-people.md#trainer-auf-der-karte) |
| eine Straße, die gesperrt bleibt, bis etwas passiert | [Story-Flags](guide/11-places-and-people.md#story-flags) |
| Doppelkämpfe | [mehrere Pokémon pro Seite](guide/06-battles.md#doppelkämpfe-und-mehr) |
| Kämpfe in einem Spiel mit Einzelbildern | [Kampfsitzungen](guide/06-battles.md#kämpfe-in-einem-spiel-mit-einzelbildern) |
| ein anderes Startteam | [neues Spiel](guide/12-game-loop.md#das-neue-spiel) |
| ändern, was bei einer Niederlage passiert | [Events](guide/02-events.md#dein-erstes-event) |
| eine ganz eigene KI | [KI](guide/06-battles.md#der-gegner-die-ki) |

## Weiteres

- [Python: Build, Namen und Unterschiede zu C++](01-python.md)
- Vollständige Tabellen der API, aus den Typ-Stubs erzeugt: [Services](03-python-api-services.md), [Modelle](04-python-api-model.md), [Daten und Enums](05-python-api-data.md)
- [Beispiele und Tests](06-python-examples.md)
- Dieselbe Dokumentation für C++: [Index](../../00-index.md)
