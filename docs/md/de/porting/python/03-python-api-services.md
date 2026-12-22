# Python-API: Services

zurück zum [Python-Leitfaden](01-python.md)

<!-- Erzeugt von scripts/build_python_api.py aus porting/Python/pokelib/_native.pyi. Nicht von Hand ändern. -->

Alle Services der Bibliothek, mit jedem Mitglied, das das Python-Paket bereitstellt. Die Spalte **C++** ist das Gegenstück in der Bibliothek; die Semantik ist in der [Referenz](reference/00-index.md) beschrieben, bei jedem Service verlinkt. Ein Strich bedeutet, dass das Mitglied nur in Python existiert (es passt ein C++-Idiom an).

**So liest du die Tabellen.** Die Typen sind Python-Typen; `X or None` bedeutet den Wert oder `None`. Die Parameter kannst du mit den angegebenen Namen per Name übergeben. Mitglieder vom Typ `Property` liest du ohne Klammern; `Property (l/s)` kannst du zuweisen. Die Listen und Strukturen, die Properties zurückgeben, sind Kopien.

## Klassen zum Erweitern

Sie sind in Python definiert (`pokelib/__init__.py`). Erweitere sie und übergib eine Instanz an den passenden Service. Methoden, die nicht als **abstrakt** markiert sind, haben ein Standardverhalten, das du behalten kannst.

### BattleController

| Mitglied | Art | Beschreibung |
|---|---|---|
| `choose_action(battle)` | abstrakt | Wird aufgerufen, wenn die Seite des Spielers handeln muss. Erhält die Ansicht `Battle` und gibt eine `BattleAction` zurück. |
| `choose_switch(battle)` | abstrakt | Wird nach einem besiegten Pokémon aufgerufen. Gibt den Team-Index zurück, der ins Feld geschickt wird. |

### BattleObserver

| Mitglied | Art | Beschreibung |
|---|---|---|
| `on_event(event)` | abstrakt | Wird für jedes `BattleEvent` aufgerufen. Benutze `describe_battle_event(event, game.localization)` für den Text. |

### BattleAI

| Mitglied | Art | Beschreibung |
|---|---|---|
| `choose_action(battle, side, slot)` | abstrakt | Wie beim Controller, für einen Platz einer Seite. |
| `choose_switch(battle, side)` | abstrakt | Wie beim Controller, für eine Seite. |

### GameEvent

| Mitglied | Art | Beschreibung |
|---|---|---|
| `id()` | abstrakt | Die Id des Events, das diese Klasse umsetzt (`"level_up"`, eines von dir, ...). |
| `run(context)` | abstrakt | Erhält einen `EventContext` mit `game`, `player`, `subject`, `index`, `amount`. |

### DescriptiveEvent

| Mitglied | Art | Beschreibung |
|---|---|---|
| `id()` | abstrakt | Die Id der Szene. |
| `prepare(context)` | Standard | Wird als Erstes ausgeführt: hält die Welt an, bereitet die Szene vor. |
| `run(context)` | abstrakt | Die eigentliche Szene. |
| `finish(context)` | Standard | Wird als Letztes ausgeführt: gibt die Kontrolle zurück. |

### StatusEffect

| Mitglied | Art | Beschreibung |
|---|---|---|
| `id()` | abstrakt | Die Id des Status, zu dem das Verhalten gehört (`"burn"`, einer von dir, ...). |
| `initial_counter(random, config)` | Standard | Der Zähler, wenn der Status angewendet wird (zum Beispiel die Schlafrunden). |
| `phase()` | Standard | `StatusPhase.BEFORE_FLINCH` oder `AFTER_FLINCH`: wann `before_action` läuft. |
| `before_action(counter, random, config)` | Standard | Läuft, bevor das Pokémon handelt. Ändert `counter.value` und gibt einen `StatusTurn` zurück. |
| `residual_damage(counter, max_hp, config)` | Standard | Am Rundenende verlorene KP. Kann `counter.value` ändern. |
| `modify_speed(speed)` | Standard | Gibt die zu benutzende Initiative zurück. |
| `physical_attack_multiplier(config)` | Standard | Multiplikator für physische Attacken. |
| `catch_bonus(config)` | Standard | Bonus auf die Fangwahrscheinlichkeit. |
| `cured_by(cure)` | Standard | Ob eine Heilung für `cure` diesen Status heilt. |

## GameContext

Das Objekt, das die ganze Bibliothek enthält. Jeder Service ist eine schreibgeschützte Property; die zwei Methoden erzeugen ein Spiel und öffnen einen Spielstand-Ordner.

**Zugriff:** `create_game_context()` · **C++-Klasse:** [`IGameContext`](reference/01-context-data.md#gamecontext)

| Mitglied | Art | C++ | Beschreibung |
|---|---|---|---|
| `battle_ais: BattleAIRegistry` | Property | `battleAis` | Die benannten gegnerischen KIs. Registriere deine mit einer Erzeugungsfunktion. |
| `battle_engine: BattleEngine` | Property | `battleEngine` | Führt einen ganzen Kampf aus einem `BattleSetup` aus und fragt deinen Controller, was zu tun ist. |
| `battle_sessions: BattleSessionService` | Property | `battleSessions` | Kämpfe für Spiele mit Einzelbildern: Sie laufen auf einem Hintergrund-Thread, und du rufst in jedem Einzelbild `poll()` und `answer()` auf. |
| `breeding: BreedingService` | Property | `breeding` | Die Pension: Kompatibilität, Eier, Schlüpfen. |
| `center: CenterService` | Property | `center` | Das Pokémon-Center: Heilung, PC und Item-Lager. |
| `clock: ClockService` | Property | `clock` | Die Spieluhr: Tag, Stunde, Minute, mit der Tageszeit. |
| `data: DataRepository` | Property | `data` | Schreibgeschützter Zugriff auf alle Spieldaten: Arten, Attacken, Items, Karten, Trainer, Quests, Läden und die Konfiguration. |
| `defeat: DefeatService` | Property | `defeat` | Was passiert, wenn der Spieler verliert: verlorenes Geld, wo er aufwacht. |
| `descriptive_events: DescriptiveEventService` | Property | `descriptiveEvents` | Szenen bei angehaltener Welt (Einleitung, Zeremonien): Vorbereitung, Ausführung, Verkettung. |
| `encounters: EncounterService` | Property | `encounters` | Die wilden Pokémon: Tabellen, Würfe im hohen Gras, Angeln und Schutz-Items. |
| `events: EventService` | Property | `events` | Die Spielregeln als Events: hinzufügen, ersetzen, auslösen und beobachten. |
| `evolutions: EvolutionService` | Property | `evolutions` | Prüft und führt die Entwicklungen eines Teammitglieds aus und löst das Event `evolution` aus. |
| `exploration: ExplorationService` | Property | `exploration` | Ein Aufruf pro gedrückter Taste: `step` geht, `confirm` spricht, sammelt auf oder betritt; `view` sagt, was zu zeichnen ist. |
| `friendship: FriendshipService` | Property | `friendship` | Ändert die Freundschaft eines Teammitglieds und löst `friendship_changed` aus. |
| `gifts: GiftService` | Property | `gifts` | Gibt dem Spieler ein Pokémon (Team, danach PC) oder registriert die Wahl eines Starters, mit den richtigen Events. |
| `interactions: InteractionService` | Property | `interactions` | Was passiert, wenn der Spieler die Aktionstaste vor etwas drückt. |
| `item_service: ItemService` | Property | `itemService` | Benutzt die Items an den Pokémon: Tränke, Entwicklungssteine, TMs, AP und so weiter. |
| `localization: LocalizationService` | Property | `localization` | Die Texte in der aktuellen Sprache: `text(schluessel, **parameter)` füllt die `{platzhalter}`. |
| `obedience: ObedienceService` | Property | `obedience` | Legt fest, bis zu welchem Level die Pokémon des Spielers gehorchen und ob eines davon gehorcht. |
| `pokedex: PokedexService` | Property | `pokedex` | Registriert die Pokémon als gesehen oder gefangen und zählt sie. |
| `pokemon_factory: PokemonFactory` | Property | `pokemonFactory` | Erzeugt Pokémon aus einer Art und einem Level, aus einer vollständigen `PokemonSpec` oder aus einem gespeicherten `PokemonState`. |
| `pokemon_trade: PokemonTradeService` | Property | `pokemonTrade` | Tauscht zwei Pokémon zwischen zwei Spielern, mit den Entwicklungen durch Tausch. |
| `quests: QuestService` | Property | `quests` | Die Quests: Status, Ziele, Beginn, Abschluss und automatischer Fortschritt. |
| `random: Random` | Property | `random` | Der Zufallszahlengenerator des Kontexts. Mit `random_seed` sind die Spiele wiederholbar. |
| `save_service: SaveService` | Property | `saveService` | Verwandelt einen `Player` oder einen `GameState` in JSON-Text oder in eine Datei und umgekehrt. |
| `shops: ShopService` | Property | `shops` | Kauf und Verkauf in dem Laden, in dem der Spieler steht. |
| `status_effects: StatusRegistry` | Property | `statusEffects` | Das Verhalten jeder Statusveränderung. Füge eines hinzu oder ersetze eines mit einer Unterklasse von `StatusEffect`. |
| `story: StoryService` | Property | `story` | Die Flags der Geschichte: setzen, entfernen, prüfen und Listen von Bedingungen kontrollieren. |
| `time_of_day: TimeOfDayService` | Property | `timeOfDay` | Die Tageszeiten (Morgen, Tag, Nacht...) und zu welcher eine Uhrzeit gehört. |
| `trainer_encounters: TrainerEncounterService` | Property | `trainerEncounters` | Die Trainer auf der Karte: wer den Spieler sieht, ob die Herausforderung möglich ist und der Kampf selbst. |
| `trainer_factory: TrainerFactory` | Property | `trainerFactory` | Erzeugt den Spieler und die in den Daten beschriebenen NPC-Trainer. |
| `world: WorldService` | Property | `world` | Die niedrige Ebene der Welt: wo du bist, ob du gehen, hineingehen, hinausgehen, fliegen, einen Felsen zertrümmern kannst. |
| `new_game(id: str, name: str) -> GameState` | Methode | `newGame` |  |
| `save_slots(directory: str or PathLike) -> SaveSlotService` | Methode | `saveSlots` |  |

## DataRepository

Schreibgeschützter Zugriff auf alle Spieldaten: Arten, Attacken, Items, Karten, Trainer, Quests, Läden und die Konfiguration.

**Zugriff:** `game.data` · **C++-Klasse:** [`IDataRepository`](reference/01-context-data.md#datarepository-data)

| Mitglied | Art | C++ |
|---|---|---|
| `ability(id: str) -> AbilityData` | Methode | `ability` |
| `all_abilities() -> list[AbilityData]` | Methode | `allAbilities` |
| `all_buildings() -> list[BuildingData]` | Methode | `allBuildings` |
| `all_items() -> list[ItemData]` | Methode | `allItems` |
| `all_maps() -> list[MapData]` | Methode | `allMaps` |
| `all_moves() -> list[MoveData]` | Methode | `allMoves` |
| `all_quests() -> list[QuestData]` | Methode | `allQuests` |
| `all_shops() -> list[ShopData]` | Methode | `allShops` |
| `all_species() -> list[SpeciesData]` | Methode | `allSpecies` |
| `all_trainers() -> list[TrainerData]` | Methode | `allTrainers` |
| `battle_config() -> BattleConfig` | Methode | `battleConfig` |
| `building(id: str) -> BuildingData` | Methode | `building` |
| `find_ability(id: str) -> AbilityData or None` | Methode | `findAbility` |
| `find_building(id: str) -> BuildingData or None` | Methode | `findBuilding` |
| `find_growth_rate(id: str) -> GrowthRate or None` | Methode | `findGrowthRate` |
| `find_item(id: str) -> ItemData or None` | Methode | `findItem` |
| `find_map(id: str) -> MapData or None` | Methode | `findMap` |
| `find_move(id: str) -> MoveData or None` | Methode | `findMove` |
| `find_nature(id: str) -> Nature or None` | Methode | `findNature` |
| `find_quest(id: str) -> QuestData or None` | Methode | `findQuest` |
| `find_shop(id: str) -> ShopData or None` | Methode | `findShop` |
| `find_species(id: str) -> SpeciesData or None` | Methode | `findSpecies` |
| `find_species_by_dex(number: int) -> SpeciesData or None` | Methode | `findSpeciesByDex` |
| `find_trainer(id: str) -> TrainerData or None` | Methode | `findTrainer` |
| `game_config() -> GameConfig` | Methode | `gameConfig` |
| `growth_rate(id: str) -> GrowthRate` | Methode | `growthRate` |
| `growth_rates() -> list[GrowthRate]` | Methode | `growthRates` |
| `is_known_flag(flag: str) -> bool` | Methode | `isKnownFlag` |
| `item(id: str) -> ItemData` | Methode | `item` |
| `map(id: str) -> MapData` | Methode | `map` |
| `move(id: str) -> MoveData` | Methode | `move` |
| `nature(id: str) -> Nature` | Methode | `nature` |
| `natures() -> list[Nature]` | Methode | `natures` |
| `new_game_config() -> NewGameConfig` | Methode | `newGameConfig` |
| `quest(id: str) -> QuestData` | Methode | `quest` |
| `shop(id: str) -> ShopData` | Methode | `shop` |
| `species(id: str) -> SpeciesData` | Methode | `species` |
| `status_effects() -> StatusRegistry` | Methode | `statusEffects` |
| `trainer(id: str) -> TrainerData` | Methode | `trainer` |
| `types() -> TypeChart` | Methode | `types` |
| `world_config() -> WorldConfig` | Methode | `worldConfig` |

## LocalizationService

Die Texte in der aktuellen Sprache: `text(schluessel, **parameter)` füllt die `{platzhalter}`.

**Zugriff:** `game.localization` · **C++-Klasse:** [`ILocalizationService`](reference/01-context-data.md#localizationservice-localization)

| Mitglied | Art | C++ |
|---|---|---|
| `default_language: str` | Property | `defaultLanguage` |
| `has(key: str) -> bool` | Methode | `has` |
| `language_name(language: str) -> str` | Methode | `languageName` |
| `languages() -> list[str]` | Methode | `languages` |
| `text(arg0: str) -> str` | Methode | `text` |
| `language: str` | Konstante | — |

## Random

Der Zufallszahlengenerator des Kontexts. Mit `random_seed` sind die Spiele wiederholbar.

**Zugriff:** `game.random` · **C++-Klasse:** [`IRandom`](reference/01-context-data.md#random-random)

| Mitglied | Art | C++ |
|---|---|---|
| `chance(percent: int) -> bool` | Methode | `chance` |
| `next_double() -> float` | Methode | `nextDouble` |
| `next_int(min_inclusive: int, max_inclusive: int) -> int` | Methode | `nextInt` |

## SaveService

Verwandelt einen `Player` oder einen `GameState` in JSON-Text oder in eine Datei und umgekehrt.

**Zugriff:** `game.save_service` · **C++-Klasse:** [`ISaveService`](reference/01-context-data.md#saveservice-save_service)

| Mitglied | Art | C++ |
|---|---|---|
| `describe(file: str or PathLike) -> SaveSummary` | Methode | `describe` |
| `deserialize(text: str) -> Player` | Methode | `deserialize` |
| `deserialize_state(text: str) -> GameState` | Methode | `deserializeState` |
| `load(file: str or PathLike) -> Player` | Methode | `load` |
| `load_state(file: str or PathLike) -> GameState` | Methode | `loadState` |
| `save(player: Player, file: str or PathLike) -> None` | Methode | `save` |
| `save(state: GameState, file: str or PathLike) -> None` | Methode | `save` |
| `save_game(state: GameState, file: str or PathLike) -> None` | Methode | `saveGame` |
| `serialize(player: Player) -> str` | Methode | `serialize` |
| `serialize(state: GameState) -> str` | Methode | `serialize` |

## SaveSlotService

Benannte Spielstand-Slots in einem Ordner: auflisten, speichern, laden, löschen.

**Zugriff:** `game.save_slots(directory)` · **C++-Klasse:** [`ISaveSlotService`](reference/01-context-data.md#saveslotservice-save_slotsordner)

| Mitglied | Art | C++ |
|---|---|---|
| `directory: Path` | Property | `directory` |
| `exists(slot: str) -> bool` | Methode | `exists` |
| `list() -> list[SaveSlotInfo]` | Methode | `list` |
| `load(slot: str) -> GameState` | Methode | `load` |
| `path(slot: str) -> Path` | Methode | `path` |
| `remove(slot: str) -> bool` | Methode | `remove` |
| `save(slot: str, state: GameState) -> None` | Methode | `save` |

## PokemonFactory

Erzeugt Pokémon aus einer Art und einem Level, aus einer vollständigen `PokemonSpec` oder aus einem gespeicherten `PokemonState`.

**Zugriff:** `game.pokemon_factory` · **C++-Klasse:** [`IPokemonFactory`](reference/02-pokemon-trainers.md#pokemonfactory-pokemon_factory)

| Mitglied | Art | C++ |
|---|---|---|
| `create(spec: PokemonSpec) -> Pokemon` | Methode | `create` |
| `create(species: str, level: int) -> Pokemon` | Methode | `create` |
| `restore(state: PokemonState) -> Pokemon` | Methode | `restore` |

## TrainerFactory

Erzeugt den Spieler und die in den Daten beschriebenen NPC-Trainer.

**Zugriff:** `game.trainer_factory` · **C++-Klasse:** [`ITrainerFactory`](reference/02-pokemon-trainers.md#trainerfactory-trainer_factory)

| Mitglied | Art | C++ |
|---|---|---|
| `create_npc(id: str) -> Npc` | Methode | `createNpc` |
| `create_player(id: str, name: str) -> Player` | Methode | `createPlayer` |

## EvolutionService

Prüft und führt die Entwicklungen eines Teammitglieds aus und löst das Event `evolution` aus.

**Zugriff:** `game.evolutions` · **C++-Klasse:** [`IEvolutionService`](reference/02-pokemon-trainers.md#evolutionservice-evolutions)

| Mitglied | Art | C++ |
|---|---|---|
| `evolve(player: Player, party_index: int) -> str or None` | Methode | `evolve` |
| `evolve_to(player: Player, index: int, species: str) -> None` | Methode | `evolveTo` |
| `pending(player: Player, party_index: int) -> str or None` | Methode | `pending` |

## FriendshipService

Ändert die Freundschaft eines Teammitglieds und löst `friendship_changed` aus.

**Zugriff:** `game.friendship` · **C++-Klasse:** [`IFriendshipService`](reference/02-pokemon-trainers.md#friendshipservice-friendship)

| Mitglied | Art | C++ |
|---|---|---|
| `change(player: Player, party_index: int, delta: int) -> int` | Methode | `change` |

## GiftService

Gibt dem Spieler ein Pokémon (Team, danach PC) oder registriert die Wahl eines Starters, mit den richtigen Events.

**Zugriff:** `game.gifts` · **C++-Klasse:** [`IGiftService`](reference/02-pokemon-trainers.md#giftservice-gifts)

| Mitglied | Art | C++ |
|---|---|---|
| `choose_starter(player: Player, pokemon: Pokemon) -> ReceiveDestination` | Methode | `chooseStarter` |
| `give(player: Player, pokemon: Pokemon) -> ReceiveDestination` | Methode | `give` |

## ItemService

Benutzt die Items an den Pokémon: Tränke, Entwicklungssteine, TMs, AP und so weiter.

**Zugriff:** `game.item_service` · **C++-Klasse:** [`IItemService`](reference/02-pokemon-trainers.md#itemservice-item_service)

| Mitglied | Art | C++ |
|---|---|---|
| `can_use(item: ItemData, target: Pokemon, context: ItemUseContext or None = None) -> bool` | Methode | `canUse` |
| `use(item: ItemData, target: Pokemon, context: ItemUseContext or None = None) -> ItemUseResult` | Methode | `use` |
| `use_from_bag(bag: Bag, item_id: str, target: Pokemon, context: ItemUseContext or None = None) -> ItemUseResult` | Methode | `useFromBag` |
| `use_on_party(player: Player, item_id: str, party_index: int, context: ItemUseContext or None = None) -> ItemUseResult` | Methode | `useOnParty` |

## PokedexService

Registriert die Pokémon als gesehen oder gefangen und zählt sie.

**Zugriff:** `game.pokedex` · **C++-Klasse:** [`IPokedexService`](reference/02-pokemon-trainers.md#pokedexservice-pokedex)

| Mitglied | Art | C++ |
|---|---|---|
| `caught_count(player: Player) -> int` | Methode | `caughtCount` |
| `register_caught(player: Player, species: str) -> None` | Methode | `registerCaught` |
| `register_seen(player: Player, species: str) -> None` | Methode | `registerSeen` |
| `seen_count(player: Player) -> int` | Methode | `seenCount` |

## ObedienceService

Legt fest, bis zu welchem Level die Pokémon des Spielers gehorchen und ob eines davon gehorcht.

**Zugriff:** `game.obedience` · **C++-Klasse:** [`IObedienceService`](reference/02-pokemon-trainers.md#obedienceservice-obedience)

| Mitglied | Art | C++ |
|---|---|---|
| `level(player: Player) -> int` | Methode | `level` |
| `obeys(player: Player, pokemon: Pokemon) -> bool` | Methode | `obeys` |
| `raise_level(player: Player, level: int) -> None` | Methode | — |

## BreedingService

Die Pension: Kompatibilität, Eier, Schlüpfen.

**Zugriff:** `game.breeding` · **C++-Klasse:** [`IBreedingService`](reference/02-pokemon-trainers.md#breedingservice-breeding)

| Mitglied | Art | C++ |
|---|---|---|
| `collect_egg(player: Player) -> bool` | Methode | `collectEgg` |
| `compatible(a: Pokemon, b: Pokemon) -> bool` | Methode | `compatible` |
| `deposit(player: Player, party_index: int) -> bool` | Methode | `deposit` |
| `egg_chance_percent(a: Pokemon, b: Pokemon) -> int` | Methode | `eggChancePercent` |
| `has_egg(player: Player) -> bool` | Methode | `hasEgg` |
| `make_egg(player: Player, a: Pokemon, b: Pokemon) -> Pokemon` | Methode | `makeEgg` |
| `step(player: Player, steps: int) -> None` | Methode | `step` |
| `step_eggs(player: Player, steps: int) -> list[int]` | Methode | `stepEggs` |
| `withdraw(player: Player, slot: int) -> bool` | Methode | `withdraw` |

## PokemonTradeService

Tauscht zwei Pokémon zwischen zwei Spielern, mit den Entwicklungen durch Tausch.

**Zugriff:** `game.pokemon_trade` · **C++-Klasse:** [`IPokemonTradeService`](reference/02-pokemon-trainers.md#pokemontradeservice-pokemon_trade)

| Mitglied | Art | C++ |
|---|---|---|
| `can_trade(first: Player, first_index: int, second: Player, second_index: int) -> bool` | Methode | `canTrade` |
| `trade(first: Player, first_index: int, second: Player, second_index: int) -> PokemonTradeResult` | Methode | `trade` |

## BattleEngine

Führt einen ganzen Kampf aus einem `BattleSetup` aus und fragt deinen Controller, was zu tun ist.

**Zugriff:** `game.battle_engine` · **C++-Klasse:** [`IBattleEngine`](reference/03-battle.md#battleengine-battle_engine)

| Mitglied | Art | C++ |
|---|---|---|
| `run(setup: BattleSetup, controller: BattleController or NativeBattleController, observer: BattleObserver or NativeBattleObserver or None = None) -> BattleOutcome` | Methode | `run` |

## StatusRegistry

Das Verhalten jeder Statusveränderung. Füge eines hinzu oder ersetze eines mit einer Unterklasse von `StatusEffect`.

**Zugriff:** `game.status_effects` · **C++-Klasse:** [`IStatusRegistry`](reference/03-battle.md#statusregistry-status_effects)

| Mitglied | Art | C++ |
|---|---|---|
| `add(effect: StatusEffect) -> None` | Methode | `add` |
| `has(id: str) -> bool` | Methode | `has` |
| `missing() -> list[str]` | Methode | `missing` |
| `replace(effect: StatusEffect) -> None` | Methode | `replace` |

## BattleAIRegistry

Die benannten gegnerischen KIs. Registriere deine mit einer Erzeugungsfunktion.

**Zugriff:** `game.battle_ais` · **C++-Klasse:** [`IBattleAIRegistry`](reference/03-battle.md#battleairegistry-battle_ais)

| Mitglied | Art | C++ |
|---|---|---|
| `add(id: str, factory: Callable) -> None` | Methode | `add` |
| `create(id: str) -> NativeBattleAI` | Methode | `create` |
| `create_controller(id: str) -> NativeBattleController` | Methode | — |
| `has(id: str) -> bool` | Methode | `has` |
| `ids() -> list[str]` | Methode | `ids` |

## BattleSessionService

Kämpfe für Spiele mit Einzelbildern: Sie laufen auf einem Hintergrund-Thread, und du rufst in jedem Einzelbild `poll()` und `answer()` auf.

**Zugriff:** `game.battle_sessions` · **C++-Klasse:** [`IBattleSessionService`](reference/03-battle.md#battlesessionservice-battle_sessions)

| Mitglied | Art | C++ |
|---|---|---|
| `menu(battle: Battle, slot: int = 0, forced_switch: bool = False) -> BattleMenu` | Methode | `menu` |
| `start(player: Player, foes: Sequence[Pokemon], fight: Callable[[NativeBattleController, NativeBattleObserver], BattleOutcome]) -> BattleSession` | Methode | `start` |
| `trainer(player: Player, trainer_id: str) -> BattleSession` | Methode | `trainer` |
| `wild(player: Player, wild: Pokemon or Sequence[Pokemon]) -> BattleSession` | Methode | `wild` |

## BattleSession

Ein laufender Kampf: `poll()` gibt den nächsten `BattleStep`, `BattlePrompt` oder `BattleFinished` zurück, oder `None`.

**C++-Klasse:** `IBattleSession`

| Mitglied | Art | C++ |
|---|---|---|
| `answer(action: BattleAction) -> None` | Methode | `answer` |
| `poll() -> BattleStep or BattlePrompt or BattleFinished or None` | Methode | `poll` |

## ExplorationService

Ein Aufruf pro gedrückter Taste: `step` geht, `confirm` spricht, sammelt auf oder betritt; `view` sagt, was zu zeichnen ist.

**Zugriff:** `game.exploration` · **C++-Klasse:** [`IExplorationService`](reference/04-world.md#explorationservice-exploration)

| Mitglied | Art | C++ |
|---|---|---|
| `confirm(state: GameState) -> ConfirmResult` | Methode | `confirm` |
| `finish_wild(player: Player, outcome: BattleOutcome, foes: Sequence[Pokemon]) -> None` | Methode | `finishWild` |
| `fly_to(player: Player, map: str) -> None` | Methode | `flyTo` |
| `step(state: GameState, direction: Direction) -> StepResult` | Methode | `step` |
| `view(player: Player) -> WorldView` | Methode | `view` |
| `wild_battle(player: Player, wild: Pokemon or Sequence[Pokemon]) -> BattleSetup` | Methode | `wildBattle` |

## WorldService

Die niedrige Ebene der Welt: wo du bist, ob du gehen, hineingehen, hinausgehen, fliegen, einen Felsen zertrümmern kannst.

**Zugriff:** `game.world` · **C++-Klasse:** [`IWorldService`](reference/04-world.md#worldservice-world)

| Mitglied | Art | C++ |
|---|---|---|
| `can_destroy(player: Player, direction: Direction or None = None) -> bool` | Methode | `canDestroy` |
| `can_enter(player: Player) -> bool` | Methode | `canEnter` |
| `can_fly(player: Player) -> bool` | Methode | `canFly` |
| `can_leave(player: Player) -> bool` | Methode | `canLeave` |
| `check(player: Player, direction: Direction or None = None) -> MoveCheck` | Methode | `check` |
| `current_building(player: Player) -> BuildingData or None` | Methode | `currentBuilding` |
| `current_map(player: Player) -> MapData` | Methode | `currentMap` |
| `destroy(player: Player, direction: Direction or None = None) -> None` | Methode | `destroy` |
| `enter(player: Player) -> None` | Methode | `enter` |
| `fly_destinations(player: Player) -> list[str]` | Methode | `flyDestinations` |
| `fly_to(player: Player, map: str) -> None` | Methode | `flyTo` |
| `leave(player: Player) -> None` | Methode | `leave` |
| `location_exists(player: Player) -> bool` | Methode | `locationExists` |
| `move(player: Player, direction: Direction) -> MoveCheck` | Methode | `move` |
| `move_to_start(player: Player) -> None` | Methode | `moveToStart` |
| `tile_at(player: Player, position: Position) -> TileData` | Methode | `tileAt` |

## EncounterService

Die wilden Pokémon: Tabellen, Würfe im hohen Gras, Angeln und Schutz-Items.

**Zugriff:** `game.encounters` · **C++-Klasse:** [`IEncounterService`](reference/04-world.md#encounterservice-encounters)

| Mitglied | Art | C++ |
|---|---|---|
| `can_fish(player: Player, rod: str) -> bool` | Methode | `canFish` |
| `fish(player: Player, rod: str, hour: int) -> Pokemon or None` | Methode | `fish` |
| `fish(state: GameState, rod: str) -> Pokemon or None` | Methode | `fish` |
| `on_step(player: Player, hour: int) -> Pokemon or None` | Methode | `onStep` |
| `on_step(state: GameState) -> Pokemon or None` | Methode | `onStep` |
| `roll(map: str, kind: str, hour: int) -> Pokemon or None` | Methode | `roll` |
| `table(map: str, kind: str, hour: int) -> list[EncounterEntry]` | Methode | `table` |
| `use_repel(player: Player, item: str) -> bool` | Methode | `useRepel` |

## InteractionService

Was passiert, wenn der Spieler die Aktionstaste vor etwas drückt.

**Zugriff:** `game.interactions` · **C++-Klasse:** [`IInteractionService`](reference/04-world.md#interactionservice-interactions)

| Mitglied | Art | C++ |
|---|---|---|
| `interact(player: Player, direction: Direction or None = None) -> InteractionResult` | Methode | `interact` |

## ClockService

Die Spieluhr: Tag, Stunde, Minute, mit der Tageszeit.

**Zugriff:** `game.clock` · **C++-Klasse:** [`IClockService`](reference/04-world.md#clockservice-clock)

| Mitglied | Art | C++ |
|---|---|---|
| `advance(state: GameState, real_seconds: int) -> None` | Methode | `advance` |
| `day(state: GameState) -> int` | Methode | `day` |
| `hour(state: GameState) -> int` | Methode | `hour` |
| `minute(state: GameState) -> int` | Methode | `minute` |
| `period(state: GameState) -> TimePeriod` | Methode | `period` |
| `set_time(state: GameState, hour: int, minute: int = 0) -> None` | Methode | `setTime` |
| `skip_minutes(state: GameState, game_minutes: int) -> None` | Methode | `skipMinutes` |

## TimeOfDayService

Die Tageszeiten (Morgen, Tag, Nacht...) und zu welcher eine Uhrzeit gehört.

**Zugriff:** `game.time_of_day` · **C++-Klasse:** [`ITimeOfDayService`](reference/04-world.md#timeofdayservice-time_of_day)

| Mitglied | Art | C++ |
|---|---|---|
| `matches(period_ids: Sequence[str], hour: int) -> bool` | Methode | `matches` |
| `period_at(hour: int) -> TimePeriod` | Methode | `periodAt` |
| `periods() -> list[TimePeriod]` | Methode | `periods` |

## StoryService

Die Flags der Geschichte: setzen, entfernen, prüfen und Listen von Bedingungen kontrollieren.

**Zugriff:** `game.story` · **C++-Klasse:** [`IStoryService`](reference/05-story-places.md#storyservice-story)

| Mitglied | Art | C++ |
|---|---|---|
| `clear(player: Player, flag: str) -> None` | Methode | `clear` |
| `defeated_flag(id: str) -> str` | Methode | `defeatedFlag` |
| `has(player: Player, flag: str) -> bool` | Methode | `has` |
| `satisfied(player: Player, requirements: Sequence[str]) -> bool` | Methode | `satisfied` |
| `set(player: Player, flag: str) -> None` | Methode | `set` |

## QuestService

Die Quests: Status, Ziele, Beginn, Abschluss und automatischer Fortschritt.

**Zugriff:** `game.quests` · **C++-Klasse:** [`IQuestService`](reference/05-story-places.md#questservice-quests)

| Mitglied | Art | C++ |
|---|---|---|
| `active(player: Player) -> list[str]` | Methode | `active` |
| `advance(player: Player) -> QuestProgress` | Methode | `advance` |
| `available(player: Player) -> list[str]` | Methode | `available` |
| `complete(player: Player, id: str) -> QuestReward` | Methode | `complete` |
| `completed(player: Player) -> list[str]` | Methode | `completed` |
| `grant_rewards(player: Player, id: str) -> None` | Methode | `grantRewards` |
| `mark_started(player: Player, id: str) -> None` | Methode | `markStarted` |
| `objectives(player: Player, id: str) -> list[ObjectiveState]` | Methode | `objectives` |
| `start(player: Player, id: str) -> None` | Methode | `start` |
| `status(player: Player, id: str) -> QuestStatus` | Methode | `status` |

## EventService

Die Spielregeln als Events: hinzufügen, ersetzen, auslösen und beobachten.

**Zugriff:** `game.events` · **C++-Klasse:** [`IEventService`](reference/05-story-places.md#eventservice-events)

| Mitglied | Art | C++ |
|---|---|---|
| `add(event: GameEvent) -> None` | Methode | `add` |
| `add_observer(callback: Callable) -> int` | Methode | `addObserver` |
| `has(id: str) -> bool` | Methode | `has` |
| `has_run(player: Player, id: str) -> bool` | Methode | `hasRun` |
| `missing() -> list[str]` | Methode | `missing` |
| `on_interact(player: Player, direction: Direction or None = None) -> str or None` | Methode | `onInteract` |
| `on_step(player: Player) -> str or None` | Methode | `onStep` |
| `remove_observer(handle: int) -> None` | Methode | `removeObserver` |
| `replace(event: GameEvent) -> None` | Methode | `replace` |
| `run(player: Player, event_id: str, subject: str = '', index: int or None = None, amount: int = 0) -> None` | Methode | `run` |
| `text_key(id: str) -> str` | Methode | `textKey` |

## DescriptiveEventService

Szenen bei angehaltener Welt (Einleitung, Zeremonien): Vorbereitung, Ausführung, Verkettung.

**Zugriff:** `game.descriptive_events` · **C++-Klasse:** [`IDescriptiveEventService`](reference/05-story-places.md#descriptiveeventservice-descriptive_events)

| Mitglied | Art | C++ |
|---|---|---|
| `active: str or None` | Property | `active` |
| `frozen: bool` | Property | `frozen` |
| `phase: DescriptivePhase` | Property | `phase` |
| `add(event: DescriptiveEvent) -> None` | Methode | `add` |
| `cancel() -> None` | Methode | `cancel` |
| `execute(player: Player) -> None` | Methode | `execute` |
| `has(id: str) -> bool` | Methode | `has` |
| `has_next() -> bool` | Methode | `hasNext` |
| `has_run(player: Player, id: str) -> bool` | Methode | `hasRun` |
| `start(player: Player, id: str) -> None` | Methode | `start` |
| `start_next(player: Player) -> None` | Methode | `startNext` |
| `then(id: str) -> None` | Methode | `then` |

## ShopService

Kauf und Verkauf in dem Laden, in dem der Spieler steht.

**Zugriff:** `game.shops` · **C++-Klasse:** [`IShopService`](reference/05-story-places.md#shopservice-shops)

| Mitglied | Art | C++ |
|---|---|---|
| `buy(player: Player, item: str, quantity: int) -> TradeResult` | Methode | `buy` |
| `can_buy(player: Player, item: str, quantity: int) -> TradeResult` | Methode | `canBuy` |
| `can_sell(player: Player, item: str, quantity: int) -> TradeResult` | Methode | `canSell` |
| `sell(player: Player, item: str, quantity: int) -> TradeResult` | Methode | `sell` |
| `sell_price(item: str) -> int` | Methode | `sellPrice` |
| `settle_purchase(player: Player, item: str, quantity: int) -> None` | Methode | `settlePurchase` |
| `settle_sale(player: Player, item: str, quantity: int) -> None` | Methode | `settleSale` |
| `shop_here(player: Player) -> ShopData or None` | Methode | `shopHere` |

## CenterService

Das Pokémon-Center: Heilung, PC und Item-Lager.

**Zugriff:** `game.center` · **C++-Klasse:** [`ICenterService`](reference/05-story-places.md#centerservice-center)

| Mitglied | Art | C++ |
|---|---|---|
| `box_contents(player: Player, box: int) -> list[PcSlotView]` | Methode | `boxContents` |
| `can_heal(player: Player) -> bool` | Methode | `canHeal` |
| `can_use_pc(player: Player) -> bool` | Methode | `canUsePc` |
| `current_box(player: Player) -> int` | Methode | `currentBox` |
| `deposit(player: Player, party_index: int) -> bool` | Methode | `deposit` |
| `fetch(player: Player, box: int, slot: int) -> bool` | Methode | `fetch` |
| `heal(player: Player) -> None` | Methode | `heal` |
| `open_pc(player: Player) -> None` | Methode | `openPc` |
| `open_storage(player: Player) -> None` | Methode | `openStorage` |
| `receive_item(player: Player, item_id: str, quantity: int = 1) -> ItemDestination` | Methode | `receiveItem` |
| `restore(player: Player) -> None` | Methode | `restore` |
| `select_box(player: Player, box: int) -> None` | Methode | `selectBox` |
| `store(player: Player, party_index: int) -> bool` | Methode | `store` |
| `withdraw(player: Player, box: int, slot: int) -> bool` | Methode | `withdraw` |

## DefeatService

Was passiert, wenn der Spieler verliert: verlorenes Geld, wo er aufwacht.

**Zugriff:** `game.defeat` · **C++-Klasse:** [`IDefeatService`](reference/05-story-places.md#defeatservice-defeat)

| Mitglied | Art | C++ |
|---|---|---|
| `handle_defeat(player: Player) -> DefeatResult` | Methode | `handleDefeat` |
| `resolve(player: Player, outcome: BattleOutcome) -> DefeatResult or None` | Methode | `resolve` |

## TrainerEncounterService

Die Trainer auf der Karte: wer den Spieler sieht, ob die Herausforderung möglich ist und der Kampf selbst.

**Zugriff:** `game.trainer_encounters` · **C++-Klasse:** [`ITrainerEncounterService`](reference/05-story-places.md#trainerencounterservice-trainer_encounters)

| Mitglied | Art | C++ |
|---|---|---|
| `can_challenge(player: Player, id: str) -> bool` | Methode | `canChallenge` |
| `challenge(player: Player, trainer_id: str, controller: BattleController or NativeBattleController, observer: BattleObserver or NativeBattleObserver or None = None) -> BattleOutcome` | Methode | `challenge` |
| `defeated(player: Player, id: str) -> bool` | Methode | `defeated` |
| `is_active(player: Player, placement: TrainerPlacement) -> bool` | Methode | `isActive` |
| `spotter(player: Player) -> str or None` | Methode | `spotter` |
