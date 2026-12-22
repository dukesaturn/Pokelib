# 3. Pokémon

[Italiano](../../it/guide/03-pokemon.md) · [English](../../en/guide/03-pokemon.md) · [Français](../../fr/guide/03-pokemon.md) · [Español](../../es/guide/03-pokemon.md) · [Index](../00-index.md)

Ein `Pokemon` ist ein vollständiges Objekt: Es hat Werte, Attacken, Erfahrung und einen Gesundheitszustand. Die Factory erzeugt es, danach sprichst du direkt mit ihm.

## Kurz gesagt

| Ich will... | Ich benutze |
|---|---|
| ein Pokémon erzeugen | `pokemonFactory().create("pikachu", 12)` |
| die Details festlegen | `pokemonFactory().create(spec)` |
| es entwickeln lassen | `evolutions().evolve(player, 0)` |
| die Freundschaft erhöhen | `friendship().change(player, 0, 5)` |
| es heilen | `pokemon.restoreFully()` |

- **Events, die ausgelöst werden:** `level_up`, `evolution`, `friendship_changed`
- **Das kannst du ändern:** die Effekte von Leveln und Entwicklungen mit den [Events](02-events.md); die Limits in `game.json`
- **Alle Details:** [Services](../reference/02-pokemon-trainers.md), [Modell `Pokemon`](../reference/06-models.md)

## Eines erzeugen

```cpp
auto& factory = game->pokemonFactory();
pokelib::Pokemon einfach = factory.create("charmander", 5);
```

Wenn du die Details festlegen willst (ein Legendäres, ein Geschenk, der Starter des Rivalen), fülle eine `PokemonSpec` aus. Alles, was du nicht schreibst, wird für dich gewählt.

```cpp
pokelib::PokemonSpec spec;
spec.speciesId = "pikachu";
spec.level = 12;
spec.nickname = "Funke";
spec.natureId = "jolly";
spec.gender = pokelib::Gender::Female;
spec.shiny = true;
spec.heldItemId = "oran_berry";
spec.moves = std::vector<std::string>{"thunder_shock", "quick_attack"};
pokelib::Pokemon funke = game->pokemonFactory().create(spec);
```

Du kannst auch `ivs` und `abilityId` festlegen. Ohne `moves` kennt es die letzten vier Attacken, die die Art bis zu diesem Level lernt.

## Es lesen (für die Bildschirme)

| Du willst zeigen | Rufe auf |
|---|---|
| Name und Art | `nickname()`, `species().id` |
| Level und Erfahrung | `level()`, `experience()`, `experienceForNextLevel()` |
| Gesundheit | `hp()`, `maxHp()`, `isFainted()`, `status()` |
| Werte | `stat(pokelib::Stat::Attack)`, `ivs()`, `evs()` |
| Wesen | `nature()`, `gender()`, `abilityId()`, `shiny()` |
| Attacken | `moves()` (Id, aktuelle und maximale AP) |
| der Rest | `heldItemId()`, `friendship()`, `originalTrainerId()` |

Denk daran, dass es **Ids** sind: Den Text bekommst du über die [Lokalisierung](07-text-and-random.md).

## Gesundheit und Status

```cpp
pokemon.takeDamage(10);   // gibt den tatsächlich zugefügten Schaden zurück
pokemon.heal(20);
pokemon.setStatus(pokelib::Status::Poison);   // false, wenn es ihn nicht bekommen kann
pokemon.restoreFully();                       // KP, Status und AP
```

- Ein Pokémon hat immer nur einen Status: Verbrennung, Einfrieren, Paralyse, Gift, schweres Gift oder Schlaf.
- Manche Typen sind immun (ein Feuer-Typ verbrennt nicht). Die Liste steht in den Daten.
- Bei 0 KP ist es erschöpft; `revive(kp)` belebt es wieder.

## Erfahrung, Level und neue Attacken

Im Kampf kommt die Erfahrung von selbst. Außerhalb gibst du sie selbst:

```cpp
pokelib::LevelUpResult su = pokemon.gainExperience(5000);
for (const std::string& attacke : su.learnedMoves) {
    /* verkünde: hat ... gelernt */
}
```

Sind die vier Plätze voll, bleibt die neue Attacke **ausstehend**: Frage den Spieler, was er tun will.

```cpp
while (!pokemon.pendingMoves().empty()) {
    const std::string attacke = pokemon.pendingMoves().front();
    if (pokemon.canForgetMove(0))
        pokemon.learnPendingMove(attacke, 0);   // anstelle der ersten
    else
        pokemon.discardPendingMove(attacke);    // oder verzichte
}
```

VM-Attacken lassen sich nicht vergessen: Dafür gibt es `canForgetMove`.

**Attacken-Erinnerer:** `relearnableMoves()` listet die Attacken auf, die das Pokémon wiederbekommen könnte. Mach daraus eine Figur in deinem Spiel und benutze dann `learnMove` (freier Platz) oder `replaceMove(platz, attacke)`.

## Entwicklung

Für die Pokémon des Teams benutze den Service `evolutions()`: Er entwickelt, trägt die Art im Pokédex ein und führt das Event `evolution` aus.

```cpp
auto& entwicklungen = game->evolutions();
if (auto neue = entwicklungen.pending(player, 0)) {   // kann es sich per Level entwickeln?
    // zeige die Animation, lass Abbrechen zu
    entwicklungen.evolve(player, 0);
}
entwicklungen.evolveTo(player, 0, "raichu");   // die Art bestimmst du
```

Für Steine benutze das [Item](05-items.md). Mit dem Pokémon in der Hand kannst du auch die anderen Auslöser abfragen: `itemEvolution("fire_stone")` und `friendshipEvolution("night")`. Die Entwicklung durch Tausch wendet der [Tausch-Service](04-trainers.md#tausch) an.

**Achtung:** Nach einem gut beendeten Kampf (Trainer, Wildes, Fang, Flucht) lassen die Standard-Events alle, die bereit sind, von selbst sich entwickeln. Wenn du den Spieler um Bestätigung bitten willst, ersetze `victory`, `wild_victory`, `caught` und `fled` ([so geht es](11-places-and-people.md#die-fertigen-events)).

## Zuneigung

`friendship()` geht von 0 bis 255. Sie steigt von selbst mit jedem gewonnenen Level, sinkt um 1, wenn das Pokémon besiegt wird, und ein frisch geschlüpftes Pokémon beginnt bei mindestens 120. Das sind [Standard-Events](11-places-and-people.md#die-fertigen-events): Du kannst sie ersetzen.

Um sie mit eigenen Dingen zu erhöhen (Massagen, Beeren, Spaziergänge), geh über den Service:

```cpp
game->friendship().change(player, 0, 5);
```

## Andere Formen

Eine regionale oder alternative Form ist einfach eine andere Art mit ihrer eigenen Datei. Die Formen, die nur im Kampf erscheinen (bei Regen, mit einem Mega-Stein, bei wenigen KP), werden [hier](09-your-content.md#kampfformen) erklärt.

Beispiele: `pokemon_factory_example`, `collection_example`.

Weiter: [4. Trainer](04-trainers.md)
