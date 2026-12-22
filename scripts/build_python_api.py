#!/usr/bin/env python3
import argparse
import ast
import re
from pathlib import Path

ROOT = Path(__file__).resolve().parents[1]

SERVICES = [
    "GameContext", "DataRepository", "LocalizationService", "Random", "SaveService", "SaveSlotService",
    "PokemonFactory", "TrainerFactory", "EvolutionService", "FriendshipService", "GiftService", "ItemService",
    "PokedexService", "ObedienceService", "BreedingService", "PokemonTradeService",
    "BattleEngine", "StatusRegistry", "BattleAIRegistry", "BattleSessionService", "BattleSession",
    "ExplorationService", "WorldService", "EncounterService", "InteractionService", "ClockService",
    "TimeOfDayService", "StoryService", "QuestService", "EventService", "DescriptiveEventService",
    "ShopService", "CenterService", "DefeatService", "TrainerEncounterService",
]

MODEL = [
    "Pokemon", "Trainer", "Player", "Npc", "Bag", "PcStorage", "DayCare", "Pokedex", "GameState",
    "Battle", "BattleHistory", "BattleSetup", "BattleAction", "BattleEvent", "BattlePosition",
    "MoveSlot", "PokemonState", "TransformState", "LevelUpResult", "PokemonSpec", "Position", "Location",
    "TileChange", "BagEntry", "TypeChart", "GrowthRate",
]

REFERENCE = {
    "GameContext": "reference/01-context-data.md#igamecontext",
    "DataRepository": "reference/01-context-data.md#idatarepository-data",
    "LocalizationService": "reference/01-context-data.md#ilocalizationservice-localization",
    "Random": "reference/01-context-data.md#irandom-random",
    "SaveService": "reference/01-context-data.md#isaveservice-saveservice",
    "SaveSlotService": "reference/01-context-data.md#isaveslotservice-saveslotsdir",
    "PokemonFactory": "reference/02-pokemon-trainers.md#ipokemonfactory-pokemonfactory",
    "TrainerFactory": "reference/02-pokemon-trainers.md#itrainerfactory-trainerfactory",
    "EvolutionService": "reference/02-pokemon-trainers.md#ievolutionservice-evolutions",
    "FriendshipService": "reference/02-pokemon-trainers.md#ifriendshipservice-friendship",
    "GiftService": "reference/02-pokemon-trainers.md#igiftservice-gifts",
    "ItemService": "reference/02-pokemon-trainers.md#iitemservice-itemservice",
    "PokedexService": "reference/02-pokemon-trainers.md#ipokedexservice-pokedex",
    "ObedienceService": "reference/02-pokemon-trainers.md#iobedienceservice-obedience",
    "BreedingService": "reference/02-pokemon-trainers.md#ibreedingservice-breeding",
    "PokemonTradeService": "reference/02-pokemon-trainers.md#ipokemontradeservice-pokemontrade",
    "BattleEngine": "reference/03-battle.md#ibattleengine-battleengine",
    "StatusRegistry": "reference/03-battle.md#istatusregistry-statuseffects",
    "BattleAIRegistry": "reference/03-battle.md#ibattleairegistry-battleais",
    "BattleSessionService": "reference/03-battle.md#ibattlesessionservice-battlesessions",
    "ExplorationService": "reference/04-world.md#iexplorationservice-exploration",
    "WorldService": "reference/04-world.md#iworldservice-world",
    "EncounterService": "reference/04-world.md#iencounterservice-encounters",
    "InteractionService": "reference/04-world.md#iinteractionservice-interactions",
    "ClockService": "reference/04-world.md#iclockservice-clock",
    "TimeOfDayService": "reference/04-world.md#itimeofdayservice-timeofday",
    "StoryService": "reference/05-story-places.md#istoryservice-story",
    "QuestService": "reference/05-story-places.md#iquestservice-quests",
    "EventService": "reference/05-story-places.md#ieventservice-events",
    "DescriptiveEventService": "reference/05-story-places.md#idescriptiveeventservice-descriptiveevents",
    "ShopService": "reference/05-story-places.md#ishopservice-shops",
    "CenterService": "reference/05-story-places.md#icenterservice-center",
    "DefeatService": "reference/05-story-places.md#idefeatservice-defeat",
    "TrainerEncounterService": "reference/05-story-places.md#itrainerencounterservice-trainerencounters",
    "Pokemon": "reference/06-models.md#pokemon",
    "Trainer": "reference/06-models.md#trainer-player-npc",
    "Player": "reference/06-models.md#trainer-player-npc",
    "Npc": "reference/06-models.md#trainer-player-npc",
    "Bag": "reference/06-models.md#bag-pcstorage-daycare-pokedex",
    "PcStorage": "reference/06-models.md#bag-pcstorage-daycare-pokedex",
    "DayCare": "reference/06-models.md#bag-pcstorage-daycare-pokedex",
    "Pokedex": "reference/06-models.md#bag-pcstorage-daycare-pokedex",
    "GameState": "reference/06-models.md#gamestate",
}

ACCESS = {
    "DataRepository": "game.data", "LocalizationService": "game.localization", "Random": "game.random",
    "SaveService": "game.save_service", "PokemonFactory": "game.pokemon_factory",
    "TrainerFactory": "game.trainer_factory", "EvolutionService": "game.evolutions",
    "FriendshipService": "game.friendship", "GiftService": "game.gifts", "ItemService": "game.item_service",
    "PokedexService": "game.pokedex", "ObedienceService": "game.obedience", "BreedingService": "game.breeding",
    "PokemonTradeService": "game.pokemon_trade", "BattleEngine": "game.battle_engine",
    "StatusRegistry": "game.status_effects", "BattleAIRegistry": "game.battle_ais",
    "BattleSessionService": "game.battle_sessions", "ExplorationService": "game.exploration",
    "WorldService": "game.world", "EncounterService": "game.encounters",
    "InteractionService": "game.interactions", "ClockService": "game.clock", "TimeOfDayService": "game.time_of_day",
    "StoryService": "game.story", "QuestService": "game.quests", "EventService": "game.events",
    "DescriptiveEventService": "game.descriptive_events", "ShopService": "game.shops",
    "CenterService": "game.center", "DefeatService": "game.defeat",
    "TrainerEncounterService": "game.trainer_encounters", "SaveSlotService": "game.save_slots(directory)",
    "GameContext": "create_game_context()",
}

DESCRIPTIONS = {
    "GameContext": (
        "The object that holds the whole library. Every service is a read-only property; the two methods create a game and open a save folder.",
        "L'oggetto che contiene tutta la libreria. Ogni servizio è una proprietà di sola lettura; i due metodi creano una partita e aprono una cartella di salvataggi."),
    "DataRepository": (
        "Read-only access to all the game data: species, moves, items, maps, trainers, quests, shops and the configuration.",
        "Accesso in sola lettura a tutti i dati di gioco: specie, mosse, oggetti, mappe, allenatori, missioni, negozi e configurazione."),
    "LocalizationService": (
        "Texts in the current language: `text(key, **params)` fills the `{placeholders}`.",
        "I testi nella lingua corrente: `text(chiave, **parametri)` riempie i `{segnaposto}`."),
    "Random": (
        "The random number generator of the context. Seed it with `random_seed` to get repeatable games.",
        "Il generatore di numeri casuali del contesto. Con `random_seed` le partite sono ripetibili."),
    "SaveService": (
        "Turns a `Player` or a `GameState` into JSON text or a file, and back.",
        "Trasforma un `Player` o un `GameState` in testo JSON o in un file, e viceversa."),
    "SaveSlotService": (
        "Named save slots inside a folder: list, save, load, delete.",
        "Slot di salvataggio con nome dentro una cartella: elenco, salvataggio, caricamento, eliminazione."),
    "PokemonFactory": (
        "Creates Pokémon from a species and a level, from a full `PokemonSpec`, or from a saved `PokemonState`.",
        "Crea Pokémon da una specie e un livello, da una `PokemonSpec` completa o da uno `PokemonState` salvato."),
    "TrainerFactory": (
        "Creates the player and the NPC trainers described in the data.",
        "Crea il giocatore e gli allenatori NPC descritti nei dati."),
    "EvolutionService": (
        "Checks and performs evolutions of a party member, running the `evolution` event.",
        "Controlla ed esegue le evoluzioni di un membro della squadra, lanciando l'evento `evolution`."),
    "FriendshipService": (
        "Changes the friendship of a party member and runs `friendship_changed`.",
        "Cambia l'amicizia di un membro della squadra e lancia `friendship_changed`."),
    "GiftService": (
        "Gives a Pokémon to the player (party, then PC) or records the choice of a starter, with the right events.",
        "Dà un Pokémon al giocatore (squadra, poi PC) o registra la scelta di un iniziale, con gli eventi giusti."),
    "ItemService": (
        "Uses items on Pokémon: potions, evolution stones, TMs, PP and so on.",
        "Usa gli oggetti sui Pokémon: pozioni, pietre evolutive, MT, PP e così via."),
    "PokedexService": (
        "Registers Pokémon as seen or caught and counts them.",
        "Registra i Pokémon come visti o catturati e li conta."),
    "ObedienceService": (
        "Decides up to which level the player's Pokémon obey, and whether one of them does.",
        "Stabilisce fino a che livello i Pokémon del giocatore obbediscono e se uno di loro lo fa."),
    "BreedingService": (
        "The day care: compatibility, eggs, hatching.",
        "La pensione: compatibilità, uova, schiusa."),
    "PokemonTradeService": (
        "Trades two Pokémon between two players, with trade evolutions.",
        "Scambia due Pokémon tra due giocatori, con le evoluzioni da scambio."),
    "BattleEngine": (
        "Runs a whole battle from a `BattleSetup`, asking your controller what to do.",
        "Esegue una lotta intera da un `BattleSetup`, chiedendo al tuo controller cosa fare."),
    "StatusRegistry": (
        "The behaviour of every status condition. Add or replace one with a `StatusEffect` subclass.",
        "Il comportamento di ogni condizione di stato. Aggiungine o sostituiscine una con una sottoclasse di `StatusEffect`."),
    "BattleAIRegistry": (
        "The named opponent AIs. Register your own with a factory.",
        "Le IA avversarie con nome. Registra la tua con una funzione di creazione."),
    "BattleSessionService": (
        "Battles for frame-based games: they run on a background thread and you `poll()` and `answer()` once per frame.",
        "Lotte per giochi a fotogrammi: girano su un thread in secondo piano e tu fai `poll()` e `answer()` a ogni fotogramma."),
    "BattleSession": (
        "A running battle: `poll()` returns the next `BattleStep`, `BattlePrompt` or `BattleFinished`, or `None`.",
        "Una lotta in corso: `poll()` restituisce il prossimo `BattleStep`, `BattlePrompt` o `BattleFinished`, oppure `None`."),
    "ExplorationService": (
        "One call per key press: `step` walks, `confirm` talks, picks up or enters; `view` says what to draw.",
        "Una chiamata per tasto premuto: `step` cammina, `confirm` parla, raccoglie o entra; `view` dice cosa disegnare."),
    "WorldService": (
        "The lower level of the world: where you are, whether you can walk, enter, leave, fly, break a rock.",
        "Il livello basso del mondo: dove sei, se puoi camminare, entrare, uscire, volare, rompere una roccia."),
    "EncounterService": (
        "Wild Pokémon: tables, rolls on the grass, fishing and repels.",
        "I Pokémon selvatici: tabelle, tiri nell'erba alta, pesca e repellenti."),
    "InteractionService": (
        "What happens when the player presses the action key in front of something.",
        "Cosa succede quando il giocatore preme il tasto azione davanti a qualcosa."),
    "ClockService": (
        "The game clock: day, hour, minute, with the time of day.",
        "L'orologio di gioco: giorno, ora, minuto, con la fascia del giorno."),
    "TimeOfDayService": (
        "The periods of the day (morning, day, night...) and which one a given hour belongs to.",
        "Le fasce del giorno (mattina, giorno, notte...) e a quale appartiene un'ora."),
    "StoryService": (
        "Story flags: set, clear and test them, and check lists of conditions.",
        "I flag della storia: impostarli, toglierli, verificarli e controllare elenchi di condizioni."),
    "QuestService": (
        "Quests: status, objectives, start, complete, and the automatic progress.",
        "Le missioni: stato, obiettivi, avvio, completamento e avanzamento automatico."),
    "EventService": (
        "The rules of the game as events: add, replace, run and observe them.",
        "Le regole del gioco come eventi: aggiungerli, sostituirli, lanciarli e osservarli."),
    "DescriptiveEventService": (
        "Scenes where the world is frozen (intro, ceremony): prepare, execute, chain.",
        "Scene a mondo congelato (intro, cerimonie): preparazione, esecuzione, concatenamento."),
    "ShopService": (
        "Buying and selling in the shop where the player stands.",
        "Compravendita nel negozio dove si trova il giocatore."),
    "CenterService": (
        "The Pokémon Center: healing, the PC and the item storage.",
        "Il Centro Pokémon: cura, PC e deposito oggetti."),
    "DefeatService": (
        "What happens when the player loses: money lost, where they wake up.",
        "Cosa succede quando il giocatore perde: soldi persi, dove si risveglia."),
    "TrainerEncounterService": (
        "Trainers on the map: who sees the player, whether a challenge is possible, and the battle itself.",
        "Gli allenatori sulla mappa: chi vede il giocatore, se la sfida è possibile e la lotta stessa."),
    "Pokemon": (
        "One Pokémon: stats, moves, status, experience, friendship, evolutions. Getters are properties.",
        "Un Pokémon: statistiche, mosse, stato, esperienza, amicizia, evoluzioni. I getter sono proprietà."),
    "Trainer": (
        "What players and NPCs have in common: bag, money and party.",
        "Ciò che giocatori e NPC hanno in comune: zaino, soldi e squadra."),
    "Player": (
        "The player: a `Trainer` plus Pokédex, PC, day care, badges, location, flags.",
        "Il giocatore: un `Trainer` più Pokédex, PC, pensione, medaglie, posizione, flag."),
    "Npc": (
        "A trainer built from the data: class, reward, AI and dialogue.",
        "Un allenatore costruito dai dati: classe, premio, IA e dialoghi."),
    "Bag": (
        "Items by pocket, with the stack limits of the configuration.",
        "Gli oggetti per tasca, con i limiti di pila della configurazione."),
    "PcStorage": (
        "The PC boxes.",
        "Le caselle del PC."),
    "DayCare": (
        "The Pokémon left at the day care, the steps walked and the egg.",
        "I Pokémon lasciati alla pensione, i passi fatti e l'uovo."),
    "Pokedex": (
        "Seen and caught species.",
        "Le specie viste e catturate."),
    "GameState": (
        "A game in progress: the player plus play time, game clock and settings. This is what you save.",
        "Una partita in corso: il giocatore più tempo di gioco, orologio e impostazioni. È ciò che si salva."),
    "Battle": (
        "A read-only view of the battle, valid only inside the controller or AI call that received it.",
        "Una vista in sola lettura della lotta, valida solo dentro la chiamata del controller o dell'IA che l'ha ricevuta."),
    "BattleHistory": (
        "The log of the moves used, switches and faints of the battle.",
        "Il registro di mosse usate, cambi e KO della lotta."),
    "BattleSetup": (
        "Describes a battle: build it with `against_wild` or `against_trainer` and pass it to the engine.",
        "Descrive una lotta: costruiscila con `against_wild` o `against_trainer` e passala al motore."),
    "BattleAction": (
        "What a controller answers: fight, switch, use an item, throw a ball, run.",
        "Ciò che risponde un controller: lottare, cambiare, usare un oggetto, lanciare una ball, scappare."),
    "BattleEvent": (
        "Something that happened in a battle, with named parameters; `describe_battle_event` turns it into text.",
        "Qualcosa accaduto in lotta, con parametri con nome; `describe_battle_event` lo trasforma in testo."),
    "TypeChart": ("The type effectiveness table.", "La tabella delle efficacie dei tipi."),
    "GrowthRate": ("An experience curve.", "Una curva di esperienza."),
}

DUNDER_KEEP = {"__init__", "__len__"}

ARG_DISPLAY = {
    ("StatusRegistry", "add", "effect"): "StatusEffect",
    ("StatusRegistry", "replace", "effect"): "StatusEffect",
    ("EventService", "add", "event"): "GameEvent",
    ("EventService", "replace", "event"): "GameEvent",
    ("DescriptiveEventService", "add", "event"): "DescriptiveEvent",
    ("BattleSetup", "against_trainer", "player"): "Player",
    ("BattleSetup", "against_trainer", "npc"): "Npc",
    ("BattleSetup", "against_wild", "player"): "Player",
    ("BattleSetup", "against_wild", "wild"): "Pokemon | Sequence[Pokemon]",
    ("BattleEngine", "run", "controller"): "BattleController | NativeBattleController",
    ("BattleEngine", "run", "observer"): "BattleObserver | NativeBattleObserver | None",
    ("TrainerEncounterService", "challenge", "controller"): "BattleController | NativeBattleController",
    ("TrainerEncounterService", "challenge", "observer"): "BattleObserver | NativeBattleObserver | None",
    ("ExplorationService", "wild_battle", "player"): "Player",
    ("ExplorationService", "wild_battle", "wild"): "Pokemon | Sequence[Pokemon]",
    ("BattleSessionService", "menu", "battle"): "Battle",
    ("BattleSessionService", "start", "player"): "Player",
    ("BattleSessionService", "start", "fight"): "Callable[[NativeBattleController, NativeBattleObserver], BattleOutcome]",
    ("BattleSessionService", "wild", "wild"): "Pokemon | Sequence[Pokemon]",
}

SUBCLASS_NOTES = {
    "BattleController": {
        "choose_action": ("Called when the player side must act. Receives the `Battle` view and returns a `BattleAction`.",
                          "Chiamato quando il lato del giocatore deve agire. Riceve la vista `Battle` e restituisce una `BattleAction`."),
        "choose_switch": ("Called after a faint. Returns the party index to send in.",
                          "Chiamato dopo un KO. Restituisce l'indice in squadra da mandare in campo."),
    },
    "BattleObserver": {
        "on_event": ("Called for every `BattleEvent`. Use `describe_battle_event(event, game.localization)` for the text.",
                     "Chiamato per ogni `BattleEvent`. Usa `describe_battle_event(event, game.localization)` per il testo."),
    },
    "BattleAI": {
        "choose_action": ("Like the controller, for one slot of one side.", "Come il controller, per uno slot di un lato."),
        "choose_switch": ("Like the controller, for one side.", "Come il controller, per un lato."),
    },
    "GameEvent": {
        "id": ("The id of the event this class implements (`\"level_up\"`, your own, ...).",
               "L'id dell'evento che questa classe implementa (`\"level_up\"`, uno tuo, ...)."),
        "run": ("Receives an `EventContext` with `game`, `player`, `subject`, `index`, `amount`.",
                "Riceve un `EventContext` con `game`, `player`, `subject`, `index`, `amount`."),
    },
    "DescriptiveEvent": {
        "id": ("The id of the scene.", "L'id della scena."),
        "prepare": ("Runs first: freeze the world, set the stage.", "Parte per prima: congela il mondo, prepara la scena."),
        "run": ("The scene itself.", "La scena vera e propria."),
        "finish": ("Runs last: give control back.", "Parte per ultima: restituisce il controllo."),
    },
    "StatusEffect": {
        "id": ("The id of the status this behaviour belongs to (`\"burn\"`, your own, ...).",
               "L'id dello stato a cui appartiene il comportamento (`\"burn\"`, uno tuo, ...)."),
        "initial_counter": ("The counter when the status is applied (sleep turns, for example).",
                            "Il contatore quando lo stato viene applicato (per esempio i turni di sonno)."),
        "phase": ("`StatusPhase.BEFORE_FLINCH` or `AFTER_FLINCH`: when `before_action` runs.",
                  "`StatusPhase.BEFORE_FLINCH` o `AFTER_FLINCH`: quando gira `before_action`."),
        "before_action": ("Runs before the Pokémon acts. Change `counter.value` and return a `StatusTurn`.",
                          "Gira prima che il Pokémon agisca. Modifica `counter.value` e restituisci uno `StatusTurn`."),
        "residual_damage": ("HP lost at the end of the turn. May change `counter.value`.",
                            "PS persi a fine turno. Può modificare `counter.value`."),
        "modify_speed": ("Returns the speed to use.", "Restituisce la velocità da usare."),
        "physical_attack_multiplier": ("Multiplier on physical attacks.", "Moltiplicatore sugli attacchi fisici."),
        "catch_bonus": ("Bonus on the catch chance.", "Bonus sulla probabilità di cattura."),
        "cured_by": ("Whether a cure for `cure` heals this status.", "Se una cura per `cure` guarisce questo stato."),
    },
}


FRENCH_DESCRIPTIONS = {
    "GameContext": "L'objet qui contient toute la bibliothèque. Chaque service est une propriété en lecture seule ; les deux méthodes créent une partie et ouvrent un dossier de sauvegardes.",
    "DataRepository": "Accès en lecture seule à toutes les données de jeu : espèces, capacités, objets, cartes, dresseurs, quêtes, boutiques et configuration.",
    "LocalizationService": "Les textes dans la langue courante : `text(clé, **paramètres)` remplit les `{paramètres}`.",
    "Random": "Le générateur de nombres aléatoires du contexte. Avec `random_seed`, les parties sont reproductibles.",
    "SaveService": "Transforme un `Player` ou un `GameState` en texte JSON ou en fichier, et inversement.",
    "SaveSlotService": "Des slots de sauvegarde nommés dans un dossier : liste, sauvegarde, chargement, suppression.",
    "PokemonFactory": "Crée des Pokémon à partir d'une espèce et d'un niveau, d'une `PokemonSpec` complète ou d'un `PokemonState` sauvegardé.",
    "TrainerFactory": "Crée le joueur et les dresseurs PNJ décrits dans les données.",
    "EvolutionService": "Contrôle et exécute les évolutions d'un membre de l'équipe, en lançant l'événement `evolution`.",
    "FriendshipService": "Change l'amitié d'un membre de l'équipe et lance `friendship_changed`.",
    "GiftService": "Donne un Pokémon au joueur (équipe, puis PC) ou enregistre le choix d'un starter, avec les bons événements.",
    "ItemService": "Utilise les objets sur les Pokémon : potions, pierres d'évolution, CT, PP et ainsi de suite.",
    "PokedexService": "Enregistre les Pokémon comme vus ou capturés et les compte.",
    "ObedienceService": "Établit jusqu'à quel niveau les Pokémon du joueur obéissent et si l'un d'eux le fait.",
    "BreedingService": "La pension : compatibilité, œufs, éclosion.",
    "PokemonTradeService": "Échange deux Pokémon entre deux joueurs, avec les évolutions par échange.",
    "BattleEngine": "Exécute un combat entier à partir d'un `BattleSetup`, en demandant à ton controller quoi faire.",
    "StatusRegistry": "Le comportement de chaque condition de statut. Ajoute-en ou remplace-en une avec une sous-classe de `StatusEffect`.",
    "BattleAIRegistry": "Les IA adverses nommées. Enregistre la tienne avec une fonction de création.",
    "BattleSessionService": "Combats pour jeux à images : ils tournent sur un thread en arrière-plan et tu fais `poll()` et `answer()` à chaque image.",
    "BattleSession": "Un combat en cours : `poll()` renvoie le prochain `BattleStep`, `BattlePrompt` ou `BattleFinished`, ou `None`.",
    "ExplorationService": "Un appel par touche appuyée : `step` marche, `confirm` parle, ramasse ou entre ; `view` dit quoi dessiner.",
    "WorldService": "Le bas niveau du monde : où tu es, si tu peux marcher, entrer, sortir, voler, casser un rocher.",
    "EncounterService": "Les Pokémon sauvages : tables, tirages dans les hautes herbes, pêche et repousses.",
    "InteractionService": "Ce qui se passe quand le joueur appuie sur la touche action devant quelque chose.",
    "ClockService": "L'horloge de jeu : jour, heure, minute, avec la plage de la journée.",
    "TimeOfDayService": "Les plages de la journée (matin, jour, nuit...) et celle à laquelle appartient une heure.",
    "StoryService": "Les drapeaux de l'histoire : les poser, les retirer, les vérifier et contrôler des listes de conditions.",
    "QuestService": "Les quêtes : état, objectifs, démarrage, achèvement et progression automatique.",
    "EventService": "Les règles du jeu comme événements : les ajouter, les remplacer, les lancer et les observer.",
    "DescriptiveEventService": "Scènes à monde figé (intro, cérémonies) : préparation, exécution, enchaînement.",
    "ShopService": "Achat et vente dans la boutique où se trouve le joueur.",
    "CenterService": "Le Centre Pokémon : soins, PC et dépôt d'objets.",
    "DefeatService": "Ce qui se passe quand le joueur perd : argent perdu, où il se réveille.",
    "TrainerEncounterService": "Les dresseurs sur la carte : qui voit le joueur, si le défi est possible et le combat lui-même.",
    "Pokemon": "Un Pokémon : statistiques, capacités, statut, expérience, amitié, évolutions. Les getters sont des propriétés.",
    "Trainer": "Ce que joueurs et PNJ ont en commun : sac, argent et équipe.",
    "Player": "Le joueur : un `Trainer` plus Pokédex, PC, pension, badges, position, drapeaux.",
    "Npc": "Un dresseur construit à partir des données : classe, récompense, IA et dialogues.",
    "Bag": "Les objets par poche, avec les limites de pile de la configuration.",
    "PcStorage": "Les boîtes du PC.",
    "DayCare": "Les Pokémon laissés à la pension, les pas faits et l'œuf.",
    "Pokedex": "Les espèces vues et capturées.",
    "GameState": "Une partie en cours : le joueur plus temps de jeu, horloge et réglages. C'est ce qu'on sauvegarde.",
    "Battle": "Une vue en lecture seule du combat, valable seulement dans l'appel du controller ou de l'IA qui l'a reçue.",
    "BattleHistory": "Le registre des capacités utilisées, des changements et des K.O. du combat.",
    "BattleSetup": "Décrit un combat : construis-le avec `against_wild` ou `against_trainer` et passe-le au moteur.",
    "BattleAction": "Ce que répond un controller : combattre, changer, utiliser un objet, lancer une ball, fuir.",
    "BattleEvent": "Quelque chose arrivé en combat, avec des paramètres nommés ; `describe_battle_event` le transforme en texte.",
    "TypeChart": "Le tableau des efficacités des types.",
    "GrowthRate": "Une courbe d'expérience.",
}

FRENCH_NOTES = {
    "BattleController": {
        "choose_action": "Appelé quand le côté du joueur doit agir. Reçoit la vue `Battle` et renvoie une `BattleAction`.",
        "choose_switch": "Appelé après un K.O. Renvoie l'index dans l'équipe à envoyer sur le terrain.",
    },
    "BattleObserver": {
        "on_event": "Appelé pour chaque `BattleEvent`. Utilise `describe_battle_event(event, game.localization)` pour le texte.",
    },
    "BattleAI": {
        "choose_action": "Comme le controller, pour une place d'un côté.",
        "choose_switch": "Comme le controller, pour un côté.",
    },
    "GameEvent": {
        "id": "L'id de l'événement que cette classe implémente (`\"level_up\"`, un à toi, ...).",
        "run": "Reçoit un `EventContext` avec `game`, `player`, `subject`, `index`, `amount`.",
    },
    "DescriptiveEvent": {
        "id": "L'id de la scène.",
        "prepare": "Part en premier : fige le monde, prépare la scène.",
        "run": "La scène proprement dite.",
        "finish": "Part en dernier : rend le contrôle.",
    },
    "StatusEffect": {
        "id": "L'id du statut auquel appartient le comportement (`\"burn\"`, un à toi, ...).",
        "initial_counter": "Le compteur quand le statut est appliqué (par exemple les tours de sommeil).",
        "phase": "`StatusPhase.BEFORE_FLINCH` ou `AFTER_FLINCH` : quand `before_action` tourne.",
        "before_action": "Tourne avant que le Pokémon agisse. Modifie `counter.value` et renvoie un `StatusTurn`.",
        "residual_damage": "PV perdus en fin de tour. Peut modifier `counter.value`.",
        "modify_speed": "Renvoie la vitesse à utiliser.",
        "physical_attack_multiplier": "Multiplicateur sur les attaques physiques.",
        "catch_bonus": "Bonus sur la probabilité de capture.",
        "cured_by": "Si un soin pour `cure` guérit ce statut.",
    },
}

SPANISH_DESCRIPTIONS = {
    "GameContext": "El objeto que contiene toda la biblioteca. Cada servicio es una propiedad de solo lectura; los dos métodos crean una partida y abren una carpeta de guardados.",
    "DataRepository": "Acceso de solo lectura a todos los datos del juego: especies, movimientos, objetos, mapas, entrenadores, misiones, tiendas y configuración.",
    "LocalizationService": "Los textos en el idioma actual: `text(clave, **parámetros)` rellena los `{parámetros}`.",
    "Random": "El generador de números aleatorios del contexto. Con `random_seed`, las partidas son reproducibles.",
    "SaveService": "Convierte un `Player` o un `GameState` en texto JSON o en un archivo, y viceversa.",
    "SaveSlotService": "Slots de guardado con nombre en una carpeta: lista, guardado, carga, borrado.",
    "PokemonFactory": "Crea Pokémon a partir de una especie y un nivel, de una `PokemonSpec` completa o de un `PokemonState` guardado.",
    "TrainerFactory": "Crea al jugador y a los entrenadores NPC descritos en los datos.",
    "EvolutionService": "Comprueba y ejecuta las evoluciones de un miembro del equipo, lanzando el evento `evolution`.",
    "FriendshipService": "Cambia la amistad de un miembro del equipo y lanza `friendship_changed`.",
    "GiftService": "Da un Pokémon al jugador (equipo, después PC) o registra la elección de un inicial, con los eventos correctos.",
    "ItemService": "Usa los objetos con los Pokémon: pociones, piedras evolutivas, MT, PP y así sucesivamente.",
    "PokedexService": "Registra los Pokémon como vistos o capturados y los cuenta.",
    "ObedienceService": "Establece hasta qué nivel obedecen los Pokémon del jugador y si uno de ellos lo hace.",
    "BreedingService": "La guardería: compatibilidad, huevos, eclosión.",
    "PokemonTradeService": "Intercambia dos Pokémon entre dos jugadores, con las evoluciones por intercambio.",
    "BattleEngine": "Ejecuta un combate entero a partir de un `BattleSetup`, preguntando a tu controller qué hacer.",
    "StatusRegistry": "El comportamiento de cada estado alterado. Añade uno o sustituye uno con una subclase de `StatusEffect`.",
    "BattleAIRegistry": "Las IA rivales con nombre. Registra la tuya con una función de creación.",
    "BattleSessionService": "Combates para juegos por fotogramas: corren en un hilo en segundo plano y tú llamas a `poll()` y `answer()` en cada fotograma.",
    "BattleSession": "Un combate en curso: `poll()` devuelve el siguiente `BattleStep`, `BattlePrompt` o `BattleFinished`, o `None`.",
    "ExplorationService": "Una llamada por tecla pulsada: `step` camina, `confirm` habla, recoge o entra; `view` dice qué dibujar.",
    "WorldService": "El nivel bajo del mundo: dónde estás, si puedes caminar, entrar, salir, volar, romper una roca.",
    "EncounterService": "Los Pokémon salvajes: tablas, tiradas en la hierba alta, pesca y repelentes.",
    "InteractionService": "Lo que ocurre cuando el jugador pulsa la tecla de acción delante de algo.",
    "ClockService": "El reloj de juego: día, hora, minuto, con la franja del día.",
    "TimeOfDayService": "Las franjas del día (mañana, día, noche...) y a cuál pertenece una hora.",
    "StoryService": "Los flags de la historia: ponerlos, quitarlos, comprobarlos y controlar listas de condiciones.",
    "QuestService": "Las misiones: estado, objetivos, inicio, finalización y progreso automático.",
    "EventService": "Las reglas del juego como eventos: añadirlos, sustituirlos, lanzarlos y observarlos.",
    "DescriptiveEventService": "Escenas con el mundo detenido (introducción, ceremonias): preparación, ejecución, encadenamiento.",
    "ShopService": "Compra y venta en la tienda donde está el jugador.",
    "CenterService": "El Centro Pokémon: curas, PC y depósito de objetos.",
    "DefeatService": "Lo que ocurre cuando el jugador pierde: dinero perdido, dónde despierta.",
    "TrainerEncounterService": "Los entrenadores en el mapa: quién ve al jugador, si el desafío es posible y el propio combate.",
    "Pokemon": "Un Pokémon: estadísticas, movimientos, estado, experiencia, amistad, evoluciones. Los getters son propiedades.",
    "Trainer": "Lo que tienen en común jugadores y NPC: mochila, dinero y equipo.",
    "Player": "El jugador: un `Trainer` más Pokédex, PC, guardería, medallas, posición, flags.",
    "Npc": "Un entrenador construido a partir de los datos: clase, premio, IA y diálogos.",
    "Bag": "Los objetos por bolsillo, con los límites de pila de la configuración.",
    "PcStorage": "Las cajas del PC.",
    "DayCare": "Los Pokémon dejados en la guardería, los pasos dados y el huevo.",
    "Pokedex": "Las especies vistas y capturadas.",
    "GameState": "Una partida en curso: el jugador más tiempo de juego, reloj y ajustes. Es lo que se guarda.",
    "Battle": "Una vista de solo lectura del combate, válida solo dentro de la llamada del controller o de la IA que la ha recibido.",
    "BattleHistory": "El registro de los movimientos usados, los cambios y los KO del combate.",
    "BattleSetup": "Describe un combate: constrúyelo con `against_wild` o `against_trainer` y pásalo al motor.",
    "BattleAction": "Lo que responde un controller: luchar, cambiar, usar un objeto, lanzar una ball, huir.",
    "BattleEvent": "Algo ocurrido en combate, con parámetros con nombre; `describe_battle_event` lo transforma en texto.",
    "TypeChart": "La tabla de eficacias de los tipos.",
    "GrowthRate": "Una curva de experiencia.",
}

SPANISH_NOTES = {
    "BattleController": {
        "choose_action": "Se llama cuando el lado del jugador debe actuar. Recibe la vista `Battle` y devuelve una `BattleAction`.",
        "choose_switch": "Se llama después de un KO. Devuelve el índice del equipo que hay que enviar al campo.",
    },
    "BattleObserver": {
        "on_event": "Se llama por cada `BattleEvent`. Usa `describe_battle_event(event, game.localization)` para el texto.",
    },
    "BattleAI": {
        "choose_action": "Como el controller, para un puesto de un lado.",
        "choose_switch": "Como el controller, para un lado.",
    },
    "GameEvent": {
        "id": "El id del evento que implementa esta clase (`\"level_up\"`, uno tuyo, ...).",
        "run": "Recibe un `EventContext` con `game`, `player`, `subject`, `index`, `amount`.",
    },
    "DescriptiveEvent": {
        "id": "El id de la escena.",
        "prepare": "Se lanza el primero: detiene el mundo, prepara la escena.",
        "run": "La escena propiamente dicha.",
        "finish": "Se lanza el último: devuelve el control.",
    },
    "StatusEffect": {
        "id": "El id del estado al que pertenece el comportamiento (`\"burn\"`, uno tuyo, ...).",
        "initial_counter": "El contador cuando se aplica el estado (por ejemplo los turnos de sueño).",
        "phase": "`StatusPhase.BEFORE_FLINCH` o `AFTER_FLINCH`: cuándo se ejecuta `before_action`.",
        "before_action": "Se ejecuta antes de que el Pokémon actúe. Modifica `counter.value` y devuelve un `StatusTurn`.",
        "residual_damage": "PS perdidos al final del turno. Puede modificar `counter.value`.",
        "modify_speed": "Devuelve la velocidad que hay que usar.",
        "physical_attack_multiplier": "Multiplicador de los ataques físicos.",
        "catch_bonus": "Bonificación a la probabilidad de captura.",
        "cured_by": "Si una cura para `cure` sanea este estado.",
    },
}

GERMAN_DESCRIPTIONS = {
    "GameContext": "Das Objekt, das die ganze Bibliothek enthält. Jeder Service ist eine schreibgeschützte Property; die zwei Methoden erzeugen ein Spiel und öffnen einen Spielstand-Ordner.",
    "DataRepository": "Schreibgeschützter Zugriff auf alle Spieldaten: Arten, Attacken, Items, Karten, Trainer, Quests, Läden und die Konfiguration.",
    "LocalizationService": "Die Texte in der aktuellen Sprache: `text(schluessel, **parameter)` füllt die `{platzhalter}`.",
    "Random": "Der Zufallszahlengenerator des Kontexts. Mit `random_seed` sind die Spiele wiederholbar.",
    "SaveService": "Verwandelt einen `Player` oder einen `GameState` in JSON-Text oder in eine Datei und umgekehrt.",
    "SaveSlotService": "Benannte Spielstand-Slots in einem Ordner: auflisten, speichern, laden, löschen.",
    "PokemonFactory": "Erzeugt Pokémon aus einer Art und einem Level, aus einer vollständigen `PokemonSpec` oder aus einem gespeicherten `PokemonState`.",
    "TrainerFactory": "Erzeugt den Spieler und die in den Daten beschriebenen NPC-Trainer.",
    "EvolutionService": "Prüft und führt die Entwicklungen eines Teammitglieds aus und löst das Event `evolution` aus.",
    "FriendshipService": "Ändert die Freundschaft eines Teammitglieds und löst `friendship_changed` aus.",
    "GiftService": "Gibt dem Spieler ein Pokémon (Team, danach PC) oder registriert die Wahl eines Starters, mit den richtigen Events.",
    "ItemService": "Benutzt die Items an den Pokémon: Tränke, Entwicklungssteine, TMs, AP und so weiter.",
    "PokedexService": "Registriert die Pokémon als gesehen oder gefangen und zählt sie.",
    "ObedienceService": "Legt fest, bis zu welchem Level die Pokémon des Spielers gehorchen und ob eines davon gehorcht.",
    "BreedingService": "Die Pension: Kompatibilität, Eier, Schlüpfen.",
    "PokemonTradeService": "Tauscht zwei Pokémon zwischen zwei Spielern, mit den Entwicklungen durch Tausch.",
    "BattleEngine": "Führt einen ganzen Kampf aus einem `BattleSetup` aus und fragt deinen Controller, was zu tun ist.",
    "StatusRegistry": "Das Verhalten jeder Statusveränderung. Füge eines hinzu oder ersetze eines mit einer Unterklasse von `StatusEffect`.",
    "BattleAIRegistry": "Die benannten gegnerischen KIs. Registriere deine mit einer Erzeugungsfunktion.",
    "BattleSessionService": "Kämpfe für Spiele mit Einzelbildern: Sie laufen auf einem Hintergrund-Thread, und du rufst in jedem Einzelbild `poll()` und `answer()` auf.",
    "BattleSession": "Ein laufender Kampf: `poll()` gibt den nächsten `BattleStep`, `BattlePrompt` oder `BattleFinished` zurück, oder `None`.",
    "ExplorationService": "Ein Aufruf pro gedrückter Taste: `step` geht, `confirm` spricht, sammelt auf oder betritt; `view` sagt, was zu zeichnen ist.",
    "WorldService": "Die niedrige Ebene der Welt: wo du bist, ob du gehen, hineingehen, hinausgehen, fliegen, einen Felsen zertrümmern kannst.",
    "EncounterService": "Die wilden Pokémon: Tabellen, Würfe im hohen Gras, Angeln und Schutz-Items.",
    "InteractionService": "Was passiert, wenn der Spieler die Aktionstaste vor etwas drückt.",
    "ClockService": "Die Spieluhr: Tag, Stunde, Minute, mit der Tageszeit.",
    "TimeOfDayService": "Die Tageszeiten (Morgen, Tag, Nacht...) und zu welcher eine Uhrzeit gehört.",
    "StoryService": "Die Flags der Geschichte: setzen, entfernen, prüfen und Listen von Bedingungen kontrollieren.",
    "QuestService": "Die Quests: Status, Ziele, Beginn, Abschluss und automatischer Fortschritt.",
    "EventService": "Die Spielregeln als Events: hinzufügen, ersetzen, auslösen und beobachten.",
    "DescriptiveEventService": "Szenen bei angehaltener Welt (Einleitung, Zeremonien): Vorbereitung, Ausführung, Verkettung.",
    "ShopService": "Kauf und Verkauf in dem Laden, in dem der Spieler steht.",
    "CenterService": "Das Pokémon-Center: Heilung, PC und Item-Lager.",
    "DefeatService": "Was passiert, wenn der Spieler verliert: verlorenes Geld, wo er aufwacht.",
    "TrainerEncounterService": "Die Trainer auf der Karte: wer den Spieler sieht, ob die Herausforderung möglich ist und der Kampf selbst.",
    "Pokemon": "Ein Pokémon: Werte, Attacken, Status, Erfahrung, Freundschaft, Entwicklungen. Die Getter sind Properties.",
    "Trainer": "Was Spieler und NPCs gemeinsam haben: Beutel, Geld und Team.",
    "Player": "Der Spieler: ein `Trainer` plus Pokédex, PC, Pension, Orden, Position, Flags.",
    "Npc": "Ein aus den Daten gebauter Trainer: Klasse, Preisgeld, KI und Dialoge.",
    "Bag": "Die Items nach Fach, mit den Stapelgrenzen aus der Konfiguration.",
    "PcStorage": "Die Boxen des PCs.",
    "DayCare": "Die in der Pension abgegebenen Pokémon, die gegangenen Schritte und das Ei.",
    "Pokedex": "Die gesehenen und gefangenen Arten.",
    "GameState": "Ein laufendes Spiel: der Spieler plus Spielzeit, Uhr und Einstellungen. Das ist es, was gespeichert wird.",
    "Battle": "Eine schreibgeschützte Ansicht des Kampfes, nur gültig innerhalb des Aufrufs des Controllers oder der KI, die sie erhalten hat.",
    "BattleHistory": "Das Protokoll der benutzten Attacken, der Wechsel und der Besiegten des Kampfes.",
    "BattleSetup": "Beschreibt einen Kampf: Baue ihn mit `against_wild` oder `against_trainer` und übergib ihn der Engine.",
    "BattleAction": "Was ein Controller antwortet: kämpfen, wechseln, ein Item benutzen, einen Ball werfen, fliehen.",
    "BattleEvent": "Etwas, das im Kampf geschehen ist, mit benannten Parametern; `describe_battle_event` verwandelt es in Text.",
    "TypeChart": "Die Tabelle der Effektivitäten der Typen.",
    "GrowthRate": "Eine Erfahrungskurve.",
}

GERMAN_NOTES = {
    "BattleController": {
        "choose_action": "Wird aufgerufen, wenn die Seite des Spielers handeln muss. Erhält die Ansicht `Battle` und gibt eine `BattleAction` zurück.",
        "choose_switch": "Wird nach einem besiegten Pokémon aufgerufen. Gibt den Team-Index zurück, der ins Feld geschickt wird.",
    },
    "BattleObserver": {
        "on_event": "Wird für jedes `BattleEvent` aufgerufen. Benutze `describe_battle_event(event, game.localization)` für den Text.",
    },
    "BattleAI": {
        "choose_action": "Wie beim Controller, für einen Platz einer Seite.",
        "choose_switch": "Wie beim Controller, für eine Seite.",
    },
    "GameEvent": {
        "id": "Die Id des Events, das diese Klasse umsetzt (`\"level_up\"`, eines von dir, ...).",
        "run": "Erhält einen `EventContext` mit `game`, `player`, `subject`, `index`, `amount`.",
    },
    "DescriptiveEvent": {
        "id": "Die Id der Szene.",
        "prepare": "Wird als Erstes ausgeführt: hält die Welt an, bereitet die Szene vor.",
        "run": "Die eigentliche Szene.",
        "finish": "Wird als Letztes ausgeführt: gibt die Kontrolle zurück.",
    },
    "StatusEffect": {
        "id": "Die Id des Status, zu dem das Verhalten gehört (`\"burn\"`, einer von dir, ...).",
        "initial_counter": "Der Zähler, wenn der Status angewendet wird (zum Beispiel die Schlafrunden).",
        "phase": "`StatusPhase.BEFORE_FLINCH` oder `AFTER_FLINCH`: wann `before_action` läuft.",
        "before_action": "Läuft, bevor das Pokémon handelt. Ändert `counter.value` und gibt einen `StatusTurn` zurück.",
        "residual_damage": "Am Rundenende verlorene KP. Kann `counter.value` ändern.",
        "modify_speed": "Gibt die zu benutzende Initiative zurück.",
        "physical_attack_multiplier": "Multiplikator für physische Attacken.",
        "catch_bonus": "Bonus auf die Fangwahrscheinlichkeit.",
        "cured_by": "Ob eine Heilung für `cure` diesen Status heilt.",
    },
}

JAPANESE_DESCRIPTIONS = {
    "GameContext": "ライブラリ全体を保持するオブジェクトです。どのサービスも読み取り専用のプロパティで、2つのメソッドがゲームを作り、セーブフォルダを開きます。",
    "DataRepository": "すべてのゲームデータへの読み取り専用のアクセス: 種族、わざ、どうぐ、マップ、トレーナー、クエスト、ショップ、設定。",
    "LocalizationService": "現在の言語のテキスト: `text(キー, **パラメータ)` が `{プレースホルダ}` を埋めます。",
    "Random": "コンテキストの乱数生成器です。`random_seed` を使えば、ゲームを再現できます。",
    "SaveService": "`Player` や `GameState` を JSON テキストやファイルに変え、またその逆を行います。",
    "SaveSlotService": "フォルダの中の名前つきセーブスロット: 一覧、保存、読み込み、削除。",
    "PokemonFactory": "種族とレベルから、完全な `PokemonSpec` から、または保存された `PokemonState` から、ポケモンを作ります。",
    "TrainerFactory": "プレイヤーと、データに書かれた NPC のトレーナーを作ります。",
    "EvolutionService": "手持ちのポケモンの進化を確認して実行し、`evolution` イベントを発動します。",
    "FriendshipService": "手持ちのポケモンのなつき度を変え、`friendship_changed` を発動します。",
    "GiftService": "プレイヤーにポケモンを渡します(手持ち、いっぱいならPC)。最初のポケモンの選択も、正しいイベントとともに記録します。",
    "ItemService": "ポケモンにどうぐを使います: キズぐすり、進化の石、わざマシン、PPなど。",
    "PokedexService": "ポケモンを「見た」「捕まえた」として登録し、数えます。",
    "ObedienceService": "プレイヤーのポケモンがどのレベルまで言うことを聞くか、そして1匹が聞くかどうかを決めます。",
    "BreedingService": "そだてや: 相性、タマゴ、孵化。",
    "PokemonTradeService": "2人のプレイヤーの間で2匹のポケモンを交換します。交換進化も含みます。",
    "BattleEngine": "`BattleSetup` からバトル全体を実行し、何をするかをあなたのコントローラに尋ねます。",
    "StatusRegistry": "それぞれの状態異常の振る舞い。`StatusEffect` のサブクラスで、追加も置き換えもできます。",
    "BattleAIRegistry": "名前のついた対戦相手の AI。作成関数で、あなたの AI を登録します。",
    "BattleSessionService": "フレーム単位のゲーム向けのバトル: 内部のスレッドで動き、毎フレーム `poll()` と `answer()` を呼びます。",
    "BattleSession": "進行中のバトル: `poll()` は次の `BattleStep`、`BattlePrompt`、`BattleFinished`、または `None` を返します。",
    "ExplorationService": "キーを押すたびに1回の呼び出し: `step` は歩き、`confirm` は話す・拾う・入る。`view` は描画すべきものを教えます。",
    "WorldService": "ワールドの低レベルな層: 今いる場所と、歩ける、入れる、出られる、そらをとぶ、いわくだきができるかどうか。",
    "EncounterService": "野生ポケモン: 出現テーブル、草むらでの抽選、つり、むしよけのどうぐ。",
    "InteractionService": "プレイヤーが何かの前でアクションキーを押したときに起こること。",
    "ClockService": "ゲーム内の時計: 日、時、分と、時間帯。",
    "TimeOfDayService": "時間帯(朝、昼、夜...)と、ある時刻がどれに属するか。",
    "StoryService": "ストーリーのフラグ: 立てる、消す、確認する、条件のリストを調べる。",
    "QuestService": "クエスト: 状態、目標、開始、完了、自動の進行。",
    "EventService": "イベントとしてのゲームのルール: 追加、置き換え、発動、観察。",
    "DescriptiveEventService": "ワールドを止めるシーン(オープニング、式典): 準備、実行、連鎖。",
    "ShopService": "プレイヤーがいるショップでの売買。",
    "CenterService": "ポケモンセンター: 回復、PC、どうぐの預かり。",
    "DefeatService": "プレイヤーが負けたときに起こること: 失うお金、目を覚ます場所。",
    "TrainerEncounterService": "マップ上のトレーナー: 誰がプレイヤーを見つけたか、勝負できるか、そしてバトルそのもの。",
    "Pokemon": "1匹のポケモン: 能力、わざ、状態、経験値、なつき度、進化。ゲッターはプロパティです。",
    "Trainer": "プレイヤーと NPC に共通するもの: バッグ、お金、手持ち。",
    "Player": "プレイヤー: `Trainer` に、ポケモン図鑑、PC、そだてや、バッジ、位置、フラグを加えたもの。",
    "Npc": "データから作られたトレーナー: クラス、賞金、AI、セリフ。",
    "Bag": "ポケットごとのどうぐ。1つの上限は設定から決まります。",
    "PcStorage": "PCのボックス。",
    "DayCare": "そだてやに預けたポケモン、歩いた歩数、そしてタマゴ。",
    "Pokedex": "見た種族と捕まえた種族。",
    "GameState": "進行中のゲーム: プレイヤーに、プレイ時間、時計、設定を加えたもの。セーブされるのはこれです。",
    "Battle": "バトルの読み取り専用のビュー。受け取ったコントローラや AI の呼び出しの中でだけ有効です。",
    "BattleHistory": "バトルで使われたわざ、交代、ひんしの記録。",
    "BattleSetup": "バトルの内容: `against_wild` または `against_trainer` で作り、エンジンに渡します。",
    "BattleAction": "コントローラの答え: たたかう、交代、どうぐを使う、ボールを投げる、にげる。",
    "BattleEvent": "バトルで起きたこと。名前つきのパラメータを持ち、`describe_battle_event` がテキストに変えます。",
    "TypeChart": "タイプ相性の表。",
    "GrowthRate": "経験値の曲線。",
}

JAPANESE_NOTES = {
    "BattleController": {
        "choose_action": "プレイヤー側が行動しなければならないときに呼ばれます。`Battle` のビューを受け取り、`BattleAction` を返します。",
        "choose_switch": "ポケモンがひんしになったあとに呼ばれます。場に出す手持ちの番号を返します。",
    },
    "BattleObserver": {
        "on_event": "`BattleEvent` ごとに呼ばれます。テキストには `describe_battle_event(event, game.localization)` を使います。",
    },
    "BattleAI": {
        "choose_action": "コントローラと同じで、片側の1つの位置のためのものです。",
        "choose_switch": "コントローラと同じで、片側のためのものです。",
    },
    "GameEvent": {
        "id": "このクラスが実装するイベントの id(`\"level_up\"`、あなた自身のもの、...)。",
        "run": "`game`、`player`、`subject`、`index`、`amount` を持つ `EventContext` を受け取ります。",
    },
    "DescriptiveEvent": {
        "id": "シーンの id。",
        "prepare": "最初に実行されます: ワールドを止め、シーンの準備をします。",
        "run": "シーンの本体。",
        "finish": "最後に実行されます: 操作を返します。",
    },
    "StatusEffect": {
        "id": "この振る舞いが属する状態の id(`\"burn\"`、あなた自身のもの、...)。",
        "initial_counter": "状態が適用されるときのカウンタ(たとえばねむりのターン数)。",
        "phase": "`StatusPhase.BEFORE_FLINCH` または `AFTER_FLINCH`: `before_action` が動くタイミング。",
        "before_action": "ポケモンが行動する前に動きます。`counter.value` を変え、`StatusTurn` を返します。",
        "residual_damage": "ターン終了時に失うHP。`counter.value` を変えることもできます。",
        "modify_speed": "使うすばやさを返します。",
        "physical_attack_multiplier": "物理わざの倍率。",
        "catch_bonus": "捕獲率へのボーナス。",
        "cured_by": "`cure` の回復が、この状態を治すかどうか。",
    },
}

CHINESE_DESCRIPTIONS = {
    "GameContext": "持有整个库的对象。每个服务都是一个只读属性；两个方法用来创建游戏进程和打开存档文件夹。",
    "DataRepository": "对全部游戏数据的只读访问：种类、招式、道具、地图、训练家、任务、商店和配置。",
    "LocalizationService": "当前语言的文本：`text(key, **params)` 填充 `{占位符}`。",
    "Random": "上下文的随机数生成器。用 `random_seed` 可以让游戏进程可复现。",
    "SaveService": "把 `Player` 和 `GameState` 变成 JSON 文本或文件，以及反过来。",
    "SaveSlotService": "文件夹里带名字的存档位：列出、保存、读取、删除。",
    "PokemonFactory": "根据种类和等级、完整的 `PokemonSpec` 或保存的 `PokemonState` 创建宝可梦。",
    "TrainerFactory": "创建玩家，以及写在数据里的 NPC 训练家。",
    "EvolutionService": "检查并应用队伍中宝可梦的进化，触发 `evolution` 事件。",
    "FriendshipService": "改变队伍中宝可梦的亲密度，并触发 `friendship_changed`。",
    "GiftService": "把一只宝可梦交给玩家（进队伍，满了就进电脑），并用正确的事件记录初始宝可梦的选择。",
    "ItemService": "对宝可梦使用道具：伤药、进化石、招式机器、PP 等等。",
    "PokedexService": "把宝可梦登记为见过或捕获过，并计数。",
    "ObedienceService": "玩家的宝可梦服从到哪个等级，以及某一只是否服从。",
    "BreedingService": "培育屋：相性、蛋和孵化。",
    "PokemonTradeService": "在两个玩家之间交换两只宝可梦，包括交换进化。",
    "BattleEngine": "从一个 `BattleSetup` 执行一整场战斗，向你的 controller 询问该做什么。",
    "StatusRegistry": "每种异常状态的行为；可以用 `StatusEffect` 子类添加或替换。",
    "BattleAIRegistry": "带名字的对手 AI；用一个创建函数注册你自己的。",
    "BattleSessionService": "面向按帧运行游戏的战斗：它们在内部线程上运行，你每帧调用 `poll()` 和 `answer()`。",
    "BattleSession": "进行中的战斗：`poll()` 返回下一个 `BattleStep`、`BattlePrompt`、`BattleFinished` 或 `None`。",
    "ExplorationService": "每次按键一个调用：`step` 行走，`confirm` 对话、拾取和进入。`view` 说明要绘制什么。",
    "WorldService": "世界的底层：你在哪里，以及能否行走、进入、离开、飞行或碎岩。",
    "EncounterService": "野生宝可梦：出现表、草丛里的掷骰、钓鱼和驱虫喷雾。",
    "InteractionService": "当玩家面对某样东西按下行动键时发生什么。",
    "ClockService": "游戏内的时钟：日、时、分和时间段。",
    "TimeOfDayService": "一天中的时段（清晨、白天、夜晚……），以及某个小时属于哪个时段。",
    "StoryService": "剧情标记：设置、清除、读取，以及检查一组条件。",
    "QuestService": "任务：状态、目标、开始、完成、自动推进。",
    "EventService": "作为事件的游戏规则：添加、替换、触发和观察它们。",
    "DescriptiveEventService": "让世界停下来的场景（开场、仪式）：准备、执行、串联。",
    "ShopService": "在玩家所在的商店里买卖。",
    "CenterService": "宝可梦中心：治疗、电脑和道具仓库。",
    "DefeatService": "玩家输了会发生什么：损失的金钱和醒来的地点。",
    "TrainerEncounterService": "地图上的训练家：谁发现了玩家、能否挑战，以及战斗本身。",
    "Pokemon": "一只宝可梦：能力值、招式、状态、经验值、亲密度、进化。getter 是属性。",
    "Trainer": "玩家和 NPC 共有的东西：背包、金钱和队伍。",
    "Player": "玩家：在 `Trainer` 之上再加图鉴、电脑、培育屋、徽章、位置和标记。",
    "Npc": "由数据构建的训练家：职业、奖金、AI 和台词。",
    "Bag": "按口袋分类的道具。每一叠的上限来自配置。",
    "PcStorage": "电脑的盒子。",
    "DayCare": "寄放在培育屋的宝可梦、走过的步数和蛋。",
    "Pokedex": "见过和捕获过的种类。",
    "GameState": "进行中的游戏：玩家加上游戏时间、时钟和设置。它就是被保存的东西。",
    "Battle": "战斗的只读视图，只在接收它的 controller 或 AI 调用期间有效。",
    "BattleHistory": "战斗中使用过的招式、更换和倒下的记录。",
    "BattleSetup": "一场战斗由什么组成；用 `against_wild` 或 `against_trainer` 构建，然后交给引擎。",
    "BattleAction": "controller 的回答：战斗、更换、使用道具、投球或逃跑。",
    "BattleEvent": "战斗中发生的某件事，带有具名参数；`describe_battle_event` 把它变成文本。",
    "TypeChart": "属性相克表。",
    "GrowthRate": "一条经验值曲线。"
}

CHINESE_NOTES = {
    "BattleController": {
        "choose_action": "当玩家一方需要行动时调用。接收 `Battle` 视图，返回一个 `BattleAction`。",
        "choose_switch": "在宝可梦倒下后调用。返回要派上场的队伍序号。"
    },
    "BattleObserver": {
        "on_event": "每个 `BattleEvent` 调用一次；要文本就用 `describe_battle_event(event, game.localization)`。"
    },
    "BattleAI": {
        "choose_action": "和 controller 一样，针对某一方的一个位置。",
        "choose_switch": "和 controller 一样，针对某一方。"
    },
    "GameEvent": {
        "id": "这个类实现的事件 id（`\"level_up\"`、你自己的……）。",
        "run": "接收一个带 `game`、`player`、`subject`、`index`、`amount` 的 `EventContext`。"
    },
    "DescriptiveEvent": {
        "id": "场景的 id。",
        "prepare": "最先运行：让世界停下并布置场景。",
        "run": "场景本身。",
        "finish": "最后运行：归还操作权。"
    },
    "StatusEffect": {
        "id": "这个行为所属状态的 id（`\"burn\"`、你自己的……）。",
        "initial_counter": "状态被施加时的计数器（例如睡眠的回合数）。",
        "phase": "`StatusPhase.BEFORE_FLINCH` 或 `AFTER_FLINCH`：`before_action` 运行的时机。",
        "before_action": "在宝可梦行动之前运行。修改 `counter.value` 并返回一个 `StatusTurn`。",
        "residual_damage": "回合结束时失去的 HP；可以修改 `counter.value`。",
        "modify_speed": "返回要使用的速度。",
        "physical_attack_multiplier": "物理招式的倍率。",
        "catch_bonus": "捕获率加成。",
        "cured_by": "`cure` 这种治疗能否治好这个状态。"
    }
}

PORTUGUESE_DESCRIPTIONS = {
    "GameContext": "O objeto que contém a biblioteca inteira. Cada serviço é uma propriedade somente leitura; dois métodos criam uma partida e abrem uma pasta de salvamentos.",
    "DataRepository": "Acesso somente leitura a todos os dados do jogo: espécies, golpes, itens, mapas, treinadores, missões, lojas e configuração.",
    "LocalizationService": "Os textos no idioma atual: `text(key, **params)` preenche os `{marcadores}`.",
    "Random": "O gerador aleatório do contexto. Com `random_seed` a partida fica reproduzível.",
    "SaveService": "Transforma um `Player` e um `GameState` em texto ou arquivo JSON, e vice-versa.",
    "SaveSlotService": "Os slots com nome em uma pasta: listar, salvar, carregar, excluir.",
    "PokemonFactory": "Cria Pokémon a partir de espécie e nível, de um `PokemonSpec` completo ou de um `PokemonState` salvo.",
    "TrainerFactory": "Cria o jogador e os treinadores NPC escritos nos dados.",
    "EvolutionService": "Verifica e aplica as evoluções dos Pokémon da equipe, disparando o evento `evolution`.",
    "FriendshipService": "Muda a amizade de um Pokémon da equipe e dispara `friendship_changed`.",
    "GiftService": "Entrega um Pokémon ao jogador (na equipe, ou no PC se estiver cheia) e registra a escolha do inicial com o evento certo.",
    "ItemService": "Usa itens nos Pokémon: poções, pedras evolutivas, TMs, PP e muito mais.",
    "PokedexService": "Registra os Pokémon como vistos ou capturados e os conta.",
    "ObedienceService": "Até que nível os Pokémon do jogador obedecem, e se um deles obedece.",
    "BreedingService": "A creche: compatibilidade, ovos e eclosão.",
    "PokemonTradeService": "Troca dois Pokémon entre dois jogadores, incluindo as evoluções por troca.",
    "BattleEngine": "Executa uma batalha inteira a partir de um `BattleSetup`, perguntando ao seu controller o que fazer.",
    "StatusRegistry": "O comportamento de cada status; adicione ou substitua com uma subclasse de `StatusEffect`.",
    "BattleAIRegistry": "As IAs adversárias com nome; registre a sua com uma função que a cria.",
    "BattleSessionService": "Batalhas para jogos que rodam por quadros: rodam em uma thread interna e você chama `poll()` e `answer()` a cada quadro.",
    "BattleSession": "Uma batalha em andamento: `poll()` retorna o próximo `BattleStep`, `BattlePrompt`, `BattleFinished` ou `None`.",
    "ExplorationService": "Uma chamada por tecla: `step` anda, `confirm` conversa, recolhe e entra. `view` diz o que desenhar.",
    "WorldService": "O nível baixo do mundo: onde você está e se pode andar, entrar, sair, voar ou quebrar rochas.",
    "EncounterService": "Pokémon selvagens: tabelas de aparição, sorteio na grama, pesca e repelentes.",
    "InteractionService": "O que acontece quando o jogador aperta o botão de ação diante de algo.",
    "ClockService": "O relógio do jogo: dia, hora, minuto e período.",
    "TimeOfDayService": "Os períodos do dia (amanhecer, dia, noite...) e a qual deles pertence uma hora.",
    "StoryService": "As flags da história: definir, remover, ler e verificar um conjunto de condições.",
    "QuestService": "As missões: status, metas, início, conclusão, avanço automático.",
    "EventService": "As regras do jogo como eventos: adicionar, substituir, disparar e observar.",
    "DescriptiveEventService": "Cenas que param o mundo (introdução, cerimônias): preparar, executar, encadear.",
    "ShopService": "Comprar e vender na loja em que o jogador está.",
    "CenterService": "O Centro Pokémon: cura, PC e depósito de itens.",
    "DefeatService": "O que acontece quando o jogador perde: dinheiro perdido e onde ele acorda.",
    "TrainerEncounterService": "Os treinadores no mapa: quem avistou o jogador, se pode ser desafiado e a própria batalha.",
    "Pokemon": "Um Pokémon: estatísticas, golpes, status, experiência, amizade, evoluções. Os getters são propriedades.",
    "Trainer": "O que o jogador e os NPCs têm em comum: mochila, dinheiro e equipe.",
    "Player": "O jogador: além do `Trainer`, a Pokédex, o PC, a creche, as insígnias, a posição e as flags.",
    "Npc": "Um treinador construído a partir dos dados: classe, prêmio, IA e falas.",
    "Bag": "Os itens divididos em bolsos. O limite por pilha vem da configuração.",
    "PcStorage": "Os boxes do PC.",
    "DayCare": "Os Pokémon deixados na creche, os passos dados e o ovo.",
    "Pokedex": "As espécies vistas e capturadas.",
    "GameState": "Uma partida em andamento: o jogador mais o tempo de jogo, o relógio e as configurações. É o que se salva.",
    "Battle": "Uma vista somente leitura da batalha, válida apenas durante a chamada do controller ou da IA que a recebe.",
    "BattleHistory": "O que aconteceu na batalha: golpes usados, trocas e nocautes.",
    "BattleSetup": "Do que é feita uma batalha; construa com `against_wild` ou `against_trainer` e passe ao motor.",
    "BattleAction": "A resposta de um controller: lutar, trocar, usar um item, jogar uma bola ou fugir.",
    "BattleEvent": "Algo que aconteceu na batalha, com parâmetros nomeados; `describe_battle_event` o transforma em texto.",
    "TypeChart": "A tabela de eficácia dos tipos.",
    "GrowthRate": "Uma curva de experiência.",
}

PORTUGUESE_NOTES = {
    "BattleController": {
        "choose_action": "Chamado quando o lado do jogador precisa agir. Recebe a vista `Battle`, retorna um `BattleAction`.",
        "choose_switch": "Chamado depois que um Pokémon é nocauteado. Retorna o índice da equipe a enviar.",
    },
    "BattleObserver": {
        "on_event": "Uma chamada por `BattleEvent`; para o texto, use `describe_battle_event(event, game.localization)`.",
    },
    "BattleAI": {
        "choose_action": "Como o do controller, para uma posição de um lado.",
        "choose_switch": "Como o do controller, para um lado.",
    },
    "GameEvent": {
        "id": "O id do evento que a classe implementa (`\"level_up\"`, um seu...).",
        "run": "Recebe um `EventContext` com `game`, `player`, `subject`, `index`, `amount`.",
    },
    "DescriptiveEvent": {
        "id": "O id da cena.",
        "prepare": "Roda primeiro: para o mundo e monta a cena.",
        "run": "A cena em si.",
        "finish": "Roda por último: devolve o controle.",
    },
    "StatusEffect": {
        "id": "O id do status ao qual o comportamento pertence (`\"burn\"`, um seu...).",
        "initial_counter": "O contador quando o status é aplicado (os turnos de sono, por exemplo).",
        "phase": "`StatusPhase.BEFORE_FLINCH` ou `AFTER_FLINCH`: quando `before_action` roda.",
        "before_action": "Roda antes de o Pokémon agir. Modifica `counter.value` e retorna um `StatusTurn`.",
        "residual_damage": "HP perdidos no fim do turno; pode mudar `counter.value`.",
        "modify_speed": "Retorna a velocidade a usar.",
        "physical_attack_multiplier": "Multiplicador para os golpes físicos.",
        "catch_bonus": "Bônus da chance de captura.",
        "cured_by": "Se a cura `cure` resolve este status.",
    },
}

LANGUAGE_INDEX = {"en": 0, "it": 1, "fr": 2, "es": 3, "de": 4, "ja": 5, "zh": 6, "pt": 7}

DESCRIPTIONS = {name: pair + (FRENCH_DESCRIPTIONS[name], SPANISH_DESCRIPTIONS[name], GERMAN_DESCRIPTIONS[name], JAPANESE_DESCRIPTIONS[name], CHINESE_DESCRIPTIONS[name], PORTUGUESE_DESCRIPTIONS[name]) for name, pair in DESCRIPTIONS.items()}

SUBCLASS_NOTES = {
    owner: {method: pair + (FRENCH_NOTES[owner][method], SPANISH_NOTES[owner][method], GERMAN_NOTES[owner][method], JAPANESE_NOTES[owner][method], CHINESE_NOTES[owner][method], PORTUGUESE_NOTES[owner][method]) for method, pair in methods.items()}
    for owner, methods in SUBCLASS_NOTES.items()
}

TEXT = {
    "en": {
        "services_title": "Python API: services",
        "model_title": "Python API: models",
        "data_title": "Python API: data, values and enums",
        "see": "back to the [Python guide](01-python.md)",
        "generated": "Generated by scripts/build_python_api.py from porting/Python/pokelib/_native.pyi. Do not edit by hand.",
        "services_intro": "Every service of the library, with every member the Python package exposes. The **C++** column is the counterpart in the library; the semantics are described in the [reference](reference/00-index.md), linked on each service. A dash means the member exists only in Python (it adapts a C++ idiom).",
        "model_intro": "The models: Pokémon, trainers, containers, the battle view and the value types you build and pass around.",
        "data_intro": "The read-only data (species, moves, items, maps, configuration), the result structures that services return, the enums and the free functions.",
        "reading": "**Reading the tables.** Types are Python types; `X or None` means the value or `None`. Parameters can be passed by keyword using the names shown. `property` members are read with no parentheses; `property (r/w)` can be assigned. Lists and structures returned by properties are copies.",
        "member": "Member", "kind": "Kind", "cpp": "C++", "description": "Description", "values": "Values",
        "method": "method", "static": "static method", "property": "property", "rw": "property (r/w)",
        "constructor": "constructor", "attribute": "constant", "access": "Access", "cppclass": "C++ class",
        "subclass_title": "Classes you subclass",
        "subclass_intro": "These are defined in Python (`pokelib/__init__.py`). Subclass them and pass an instance to the matching service. Methods that are not marked **abstract** have a default you can keep.",
        "abstract": "abstract", "default": "default",
        "enums": "Enums", "errors": "Errors", "functions": "Functions", "structs": "Structures",
        "enum_note": "Every enum is used as `Enum.MEMBER`, for example `Direction.UP`.",
        "errors_text": "All derive from `RuntimeError`. C++ `std::out_of_range` becomes `IndexError` and `std::invalid_argument` becomes `ValueError`.",
        "functions_text": "Free functions of the `pokelib` module.",
        "data_models": "Data structures (read-only)",
        "results": "Results and views",
        "other": "Other values",
        "members_of": "members",
    },
    "it": {
        "services_title": "API Python: servizi",
        "model_title": "API Python: modelli",
        "data_title": "API Python: dati, valori ed enum",
        "see": "torna alla [guida Python](01-python.md)",
        "generated": "Generato da scripts/build_python_api.py a partire da porting/Python/pokelib/_native.pyi. Non modificare a mano.",
        "services_intro": "Tutti i servizi della libreria, con ogni membro che il pacchetto Python espone. La colonna **C++** è il corrispondente nella libreria; la semantica è descritta nella [reference](reference/00-index.md), collegata su ogni servizio. Un trattino indica che il membro esiste solo in Python (adatta un idioma C++).",
        "model_intro": "I modelli: Pokémon, allenatori, contenitori, la vista della lotta e i tipi valore che costruisci e fai passare.",
        "data_intro": "I dati in sola lettura (specie, mosse, oggetti, mappe, configurazione), le strutture di risultato che i servizi restituiscono, gli enum e le funzioni libere.",
        "reading": "**Come leggere le tabelle.** I tipi sono tipi Python; `X or None` significa il valore oppure `None`. I parametri si possono passare per nome con i nomi indicati. I membri `proprietà` si leggono senza parentesi; `proprietà (l/s)` si possono assegnare. Le liste e le strutture restituite dalle proprietà sono copie.",
        "member": "Membro", "kind": "Tipo", "cpp": "C++", "description": "Descrizione", "values": "Valori",
        "method": "metodo", "static": "metodo statico", "property": "proprietà", "rw": "proprietà (l/s)",
        "constructor": "costruttore", "attribute": "costante", "access": "Accesso", "cppclass": "Classe C++",
        "subclass_title": "Classi da estendere",
        "subclass_intro": "Sono definite in Python (`pokelib/__init__.py`). Estendile e passa un'istanza al servizio corrispondente. I metodi non marcati **astratto** hanno un comportamento predefinito che puoi tenere.",
        "abstract": "astratto", "default": "predefinito",
        "enums": "Enum", "errors": "Errori", "functions": "Funzioni", "structs": "Strutture",
        "enum_note": "Ogni enum si usa come `Enum.MEMBRO`, per esempio `Direction.UP`.",
        "errors_text": "Derivano tutti da `RuntimeError`. `std::out_of_range` di C++ diventa `IndexError` e `std::invalid_argument` diventa `ValueError`.",
        "functions_text": "Funzioni libere del modulo `pokelib`.",
        "data_models": "Strutture dati (sola lettura)",
        "results": "Risultati e viste",
        "other": "Altri valori",
        "members_of": "membri",
    },
    "fr": {
        "services_title": "API Python : services",
        "model_title": "API Python : modèles",
        "data_title": "API Python : données, valeurs et enums",
        "see": "retour au [guide Python](01-python.md)",
        "generated": "Généré par scripts/build_python_api.py à partir de porting/Python/pokelib/_native.pyi. Ne pas modifier à la main.",
        "services_intro": "Tous les services de la bibliothèque, avec chaque membre que le paquet Python expose. La colonne **C++** est le correspondant dans la bibliothèque ; la sémantique est décrite dans la [référence](reference/00-index.md), liée sur chaque service. Un tiret indique que le membre n'existe qu'en Python (il adapte un idiome C++).",
        "model_intro": "Les modèles : Pokémon, dresseurs, conteneurs, la vue du combat et les types valeur que tu construis et fais circuler.",
        "data_intro": "Les données en lecture seule (espèces, capacités, objets, cartes, configuration), les structures de résultat que les services renvoient, les enums et les fonctions libres.",
        "reading": "**Comment lire les tableaux.** Les types sont des types Python ; `X or None` signifie la valeur ou `None`. Les paramètres peuvent se passer par nom avec les noms indiqués. Les membres `propriété` se lisent sans parenthèses ; `propriété (l/é)` peuvent être assignés. Les listes et structures renvoyées par les propriétés sont des copies.",
        "member": "Membre", "kind": "Type", "cpp": "C++", "description": "Description", "values": "Valeurs",
        "method": "méthode", "static": "méthode statique", "property": "propriété", "rw": "propriété (l/é)",
        "constructor": "constructeur", "attribute": "constante", "access": "Accès", "cppclass": "Classe C++",
        "subclass_title": "Classes à étendre",
        "subclass_intro": "Elles sont définies en Python (`pokelib/__init__.py`). Étends-les et passe une instance au service correspondant. Les méthodes non marquées **abstraite** ont un comportement par défaut que tu peux garder.",
        "abstract": "abstraite", "default": "par défaut",
        "enums": "Enums", "errors": "Erreurs", "functions": "Fonctions", "structs": "Structures",
        "enum_note": "Chaque enum s'utilise comme `Enum.MEMBRE`, par exemple `Direction.UP`.",
        "errors_text": "Elles dérivent toutes de `RuntimeError`. `std::out_of_range` de C++ devient `IndexError` et `std::invalid_argument` devient `ValueError`.",
        "functions_text": "Fonctions libres du module `pokelib`.",
        "data_models": "Structures de données (lecture seule)",
        "results": "Résultats et vues",
        "other": "Autres valeurs",
        "members_of": "membres",
    },
    "es": {
        "services_title": "API de Python: servicios",
        "model_title": "API de Python: modelos",
        "data_title": "API de Python: datos, valores y enums",
        "see": "volver a la [guía de Python](01-python.md)",
        "generated": "Generado por scripts/build_python_api.py a partir de porting/Python/pokelib/_native.pyi. No editar a mano.",
        "services_intro": "Todos los servicios de la biblioteca, con cada miembro que expone el paquete de Python. La columna **C++** es el equivalente en la biblioteca; la semántica se describe en la [referencia](reference/00-index.md), enlazada en cada servicio. Un guion indica que el miembro solo existe en Python (adapta un idioma de C++).",
        "model_intro": "Los modelos: Pokémon, entrenadores, contenedores, la vista del combate y los tipos valor que construyes y haces circular.",
        "data_intro": "Los datos de solo lectura (especies, movimientos, objetos, mapas, configuración), las estructuras de resultado que devuelven los servicios, los enums y las funciones libres.",
        "reading": "**Cómo leer las tablas.** Los tipos son tipos de Python; `X or None` significa el valor o `None`. Los parámetros se pueden pasar por nombre con los nombres indicados. Los miembros `propiedad` se leen sin paréntesis; `propiedad (l/e)` se pueden asignar. Las listas y estructuras que devuelven las propiedades son copias.",
        "member": "Miembro", "kind": "Tipo", "cpp": "C++", "description": "Descripción", "values": "Valores",
        "method": "método", "static": "método estático", "property": "propiedad", "rw": "propiedad (l/e)",
        "constructor": "constructor", "attribute": "constante", "access": "Acceso", "cppclass": "Clase C++",
        "subclass_title": "Clases que hay que extender",
        "subclass_intro": "Están definidas en Python (`pokelib/__init__.py`). Extiéndelas y pasa una instancia al servicio correspondiente. Los métodos no marcados como **abstracto** tienen un comportamiento predeterminado que puedes conservar.",
        "abstract": "abstracto", "default": "predeterminado",
        "enums": "Enums", "errors": "Errores", "functions": "Funciones", "structs": "Estructuras",
        "enum_note": "Cada enum se usa como `Enum.MIEMBRO`, por ejemplo `Direction.UP`.",
        "errors_text": "Todos derivan de `RuntimeError`. `std::out_of_range` de C++ se convierte en `IndexError` y `std::invalid_argument` en `ValueError`.",
        "functions_text": "Funciones libres del módulo `pokelib`.",
        "data_models": "Estructuras de datos (solo lectura)",
        "results": "Resultados y vistas",
        "other": "Otros valores",
        "members_of": "miembros",
    },
    "de": {
        "services_title": "Python-API: Services",
        "model_title": "Python-API: Modelle",
        "data_title": "Python-API: Daten, Werte und Enums",
        "see": "zurück zum [Python-Leitfaden](01-python.md)",
        "generated": "Erzeugt von scripts/build_python_api.py aus porting/Python/pokelib/_native.pyi. Nicht von Hand ändern.",
        "services_intro": "Alle Services der Bibliothek, mit jedem Mitglied, das das Python-Paket bereitstellt. Die Spalte **C++** ist das Gegenstück in der Bibliothek; die Semantik ist in der [Referenz](reference/00-index.md) beschrieben, bei jedem Service verlinkt. Ein Strich bedeutet, dass das Mitglied nur in Python existiert (es passt ein C++-Idiom an).",
        "model_intro": "Die Modelle: Pokémon, Trainer, Container, die Ansicht des Kampfes und die Werttypen, die du baust und herumreichst.",
        "data_intro": "Die schreibgeschützten Daten (Arten, Attacken, Items, Karten, Konfiguration), die Ergebnisstrukturen, die die Services zurückgeben, die Enums und die freien Funktionen.",
        "reading": "**So liest du die Tabellen.** Die Typen sind Python-Typen; `X or None` bedeutet den Wert oder `None`. Die Parameter kannst du mit den angegebenen Namen per Name übergeben. Mitglieder vom Typ `Property` liest du ohne Klammern; `Property (l/s)` kannst du zuweisen. Die Listen und Strukturen, die Properties zurückgeben, sind Kopien.",
        "member": "Mitglied", "kind": "Art", "cpp": "C++", "description": "Beschreibung", "values": "Werte",
        "method": "Methode", "static": "statische Methode", "property": "Property", "rw": "Property (l/s)",
        "constructor": "Konstruktor", "attribute": "Konstante", "access": "Zugriff", "cppclass": "C++-Klasse",
        "subclass_title": "Klassen zum Erweitern",
        "subclass_intro": "Sie sind in Python definiert (`pokelib/__init__.py`). Erweitere sie und übergib eine Instanz an den passenden Service. Methoden, die nicht als **abstrakt** markiert sind, haben ein Standardverhalten, das du behalten kannst.",
        "abstract": "abstrakt", "default": "Standard",
        "enums": "Enums", "errors": "Fehler", "functions": "Funktionen", "structs": "Strukturen",
        "enum_note": "Jedes Enum benutzt du als `Enum.MITGLIED`, zum Beispiel `Direction.UP`.",
        "errors_text": "Alle leiten von `RuntimeError` ab. `std::out_of_range` aus C++ wird zu `IndexError` und `std::invalid_argument` wird zu `ValueError`.",
        "functions_text": "Freie Funktionen des Moduls `pokelib`.",
        "data_models": "Datenstrukturen (schreibgeschützt)",
        "results": "Ergebnisse und Ansichten",
        "other": "Weitere Werte",
        "members_of": "Mitglieder",
    },
    "ja": {
        "services_title": "Python API: サービス",
        "model_title": "Python API: モデル",
        "data_title": "Python API: データ、値、enum",
        "see": "[Python ガイド](01-python.md)に戻る",
        "generated": "Generated by scripts/build_python_api.py from porting/Python/pokelib/_native.pyi. Do not edit by hand.",
        "services_intro": "ライブラリのすべてのサービスと、Python パッケージが公開するすべてのメンバーです。**C++** 列はライブラリ側の対応物です。意味は[リファレンス](reference/00-index.md)に書かれていて、各サービスからリンクしています。ダッシュは、そのメンバーが Python にしかないこと(C++ の書き方を Python 向けに合わせたもの)を表します。",
        "model_intro": "モデル: ポケモン、トレーナー、コンテナ、バトルのビュー、そしてあなたが作って受け渡す値の型。",
        "data_intro": "読み取り専用のデータ(種族、わざ、どうぐ、マップ、設定)、サービスが返す結果の構造体、enum、そして単独の関数。",
        "reading": "**表の読み方。** 型は Python の型です。`X or None` は、その値か `None` を表します。パラメータは、書かれている名前を使ってキーワードで渡せます。`property` のメンバーは括弧なしで読み、`property (r/w)` は代入できます。プロパティが返すリストや構造体はコピーです。",
        "member": "メンバー", "kind": "種類", "cpp": "C++", "description": "説明", "values": "値",
        "method": "メソッド", "static": "静的メソッド", "property": "プロパティ", "rw": "プロパティ (r/w)",
        "constructor": "コンストラクタ", "attribute": "定数", "access": "アクセス", "cppclass": "C++ のクラス",
        "subclass_title": "拡張するためのクラス",
        "subclass_intro": "Python で定義されています(`pokelib/__init__.py`)。継承して、そのインスタンスを対応するサービスに渡します。**抽象**と書かれていないメソッドには標準の振る舞いがあり、そのまま使えます。",
        "abstract": "抽象", "default": "標準",
        "enums": "Enum", "errors": "エラー", "functions": "関数", "structs": "構造体",
        "enum_note": "どの enum も `Enum.メンバー` として使います。たとえば `Direction.UP` です。",
        "errors_text": "すべて `RuntimeError` から派生します。C++ の `std::out_of_range` は `IndexError` に、`std::invalid_argument` は `ValueError` になります。",
        "functions_text": "モジュール `pokelib` の単独の関数。",
        "data_models": "データ構造(読み取り専用)",
        "results": "結果とビュー",
        "other": "そのほかの値",
        "members_of": "メンバー",
    },
    "zh": {
        "services_title": "Python API：服务",
        "model_title": "Python API：模型",
        "data_title": "Python API：数据、值和枚举",
        "see": "返回 [Python 指南](01-python.md)",
        "generated": "Generated by scripts/build_python_api.py from porting/Python/pokelib/_native.pyi. Do not edit by hand.",
        "services_intro": "库的全部服务，以及 Python 包公开的每一个成员。**C++** 列是库里的对应物；语义见[参考](reference/00-index.md)，每个服务都有链接。短横线表示该成员只存在于 Python 中（它是对某个 C++ 写法的适配）。",
        "model_intro": "模型：宝可梦、训练家、容器、战斗视图，以及你构建和传递的值类型。",
        "data_intro": "只读数据（种类、招式、道具、地图、配置）、服务返回的结果结构体、枚举和自由函数。",
        "reading": "**如何阅读表格。** 类型是 Python 类型；`X or None` 表示该值或 `None`。参数可以用所列的名字以关键字方式传入。`property` 成员读取时不加括号；`property (r/w)` 可以赋值。属性返回的列表和结构体是副本。",
        "member": "成员",
        "kind": "种类",
        "cpp": "C++",
        "description": "说明",
        "values": "值",
        "method": "方法",
        "static": "静态方法",
        "property": "属性",
        "rw": "属性 (r/w)",
        "constructor": "构造函数",
        "attribute": "常量",
        "access": "访问方式",
        "cppclass": "C++ 类",
        "subclass_title": "供你继承的类",
        "subclass_intro": "它们定义在 Python 中（`pokelib/__init__.py`）。继承它们，并把实例传给对应的服务。没有标为**抽象**的方法带有默认行为，可以直接保留。",
        "abstract": "抽象",
        "default": "默认",
        "enums": "枚举",
        "errors": "错误",
        "functions": "函数",
        "structs": "结构体",
        "enum_note": "每个枚举都以 `Enum.成员` 的形式使用，例如 `Direction.UP`。",
        "errors_text": "全部派生自 `RuntimeError`。C++ 的 `std::out_of_range` 变为 `IndexError`，`std::invalid_argument` 变为 `ValueError`。",
        "functions_text": "模块 `pokelib` 的自由函数。",
        "data_models": "数据结构（只读）",
        "results": "结果和视图",
        "other": "其他值",
        "members_of": "成员"
    },
    "pt": {
        "services_title": "API Python: serviços",
        "model_title": "API Python: modelos",
        "data_title": "API Python: dados, valores e enums",
        "see": "voltar ao [guia Python](01-python.md)",
        "generated": "Gerado por scripts/build_python_api.py a partir de porting/Python/pokelib/_native.pyi. Não edite à mão.",
        "services_intro": "Todos os serviços da biblioteca, com cada membro que o pacote Python expõe. A coluna **C++** é o correspondente na biblioteca; a semântica está descrita na [referência](reference/00-index.md), com link em cada serviço. Um traço indica que o membro existe só em Python (ele adapta um idioma do C++).",
        "model_intro": "Os modelos: Pokémon, treinadores, contêineres, a vista da batalha e os tipos valor que você constrói e passa adiante.",
        "data_intro": "Os dados somente leitura (espécies, golpes, itens, mapas, configuração), as estruturas de resultado que os serviços retornam, os enums e as funções livres.",
        "reading": "**Como ler as tabelas.** Os tipos são tipos do Python; `X or None` significa o valor ou `None`. Os parâmetros podem ser passados por nome, com os nomes indicados. Os membros `propriedade` são lidos sem parênteses; `propriedade (l/e)` podem ser atribuídos. As listas e estruturas retornadas pelas propriedades são cópias.",
        "member": "Membro", "kind": "Tipo", "cpp": "C++", "description": "Descrição", "values": "Valores",
        "method": "método", "static": "método estático", "property": "propriedade", "rw": "propriedade (l/e)",
        "constructor": "construtor", "attribute": "constante", "access": "Acesso", "cppclass": "Classe C++",
        "subclass_title": "Classes para estender",
        "subclass_intro": "Elas são definidas em Python (`pokelib/__init__.py`). Estenda-as e passe uma instância ao serviço correspondente. Os métodos não marcados como **abstrato** têm um comportamento padrão que você pode manter.",
        "abstract": "abstrato", "default": "padrão",
        "enums": "Enums", "errors": "Erros", "functions": "Funções", "structs": "Estruturas",
        "enum_note": "Cada enum é usado como `Enum.MEMBRO`, por exemplo `Direction.UP`.",
        "errors_text": "Todos derivam de `RuntimeError`. `std::out_of_range` do C++ vira `IndexError` e `std::invalid_argument` vira `ValueError`.",
        "functions_text": "Funções livres do módulo `pokelib`.",
        "data_models": "Estruturas de dados (somente leitura)",
        "results": "Resultados e vistas",
        "other": "Outros valores",
        "members_of": "membros",
    },
}

RESULTS = {
    "StepResult", "ConfirmResult", "TriggeredEvent", "WorldView", "ViewActor", "ViewBuilding", "MoveCheck",
    "InteractionResult", "ItemUseResult", "ItemUseContext", "SaveSummary", "SaveSlotInfo", "DefeatResult",
    "PokemonTradeResult", "QuestReward", "CompletedQuest", "QuestProgress", "ObjectiveState", "EncounterEntry",
    "BattleStep", "BattlePrompt", "BattleFinished", "BattleChange", "BattleFighter", "BattleMenu",
    "BattleMoveOption", "BattleMemberOption", "BattleItemOption", "EventContext", "DescriptiveContext",
    "EventNotice", "StatusTurn", "StatusCounter", "PcSlotView", "PcLocation", "DexEntry", "HistoryEntry",
    "MoveCheck", "NativeBattleAI", "NativeBattleController", "NativeBattleObserver",
}

TYPE_REPLACEMENTS = [
    (r"typing\.SupportsInt", "int"),
    (r"typing\.SupportsFloat", "float"),
    (r"typing\.Annotated\[(collections\.abc\.Sequence\[[^\]]*\]), \"FixedSize\(\d+\)\"\]", r"\1"),
    (r"collections\.abc\.Sequence", "Sequence"),
    (r"collections\.abc\.Callable", "Callable"),
    (r"typing\.Callable", "Callable"),
    (r"typing\.ClassVar\[(.*)\]", r"\1"),
    (r"os\.PathLike \| str \| bytes", "str | PathLike"),
    (r"pathlib\.Path", "Path"),
    (r"typing\.", ""),
]

headers = {}


def load_headers():
    for path in (ROOT / "include" / "pokelib").rglob("*.hpp"):
        headers[path] = path.read_text(encoding="utf-8")


def header_for(name):
    for candidate in (f"I{name}", name):
        pattern = re.compile(rf"\b(class|struct)\s+{candidate}\b\s*(final)?\s*(:|\{{)")
        for path, text in headers.items():
            if pattern.search(text):
                return candidate, text
    return None, ""


def camel(name):
    head, *rest = name.split("_")
    return head + "".join(part.capitalize() for part in rest)


def clean(text):
    for pattern, replacement in TYPE_REPLACEMENTS:
        text = re.sub(pattern, replacement, text)
    return text.replace("_native.", "").replace(" | ", " or ")


def annotation(node):
    return clean(ast.unparse(node)) if node is not None else ""


def format_args(fn, drop_first, owner=None):
    args = fn.args
    positional = args.posonlyargs + args.args
    defaults = [None] * (len(positional) - len(args.defaults)) + list(args.defaults)
    parts = []
    for index, (arg, default) in enumerate(zip(positional, defaults)):
        if index == 0 and drop_first:
            continue
        text = arg.arg
        shown = ARG_DISPLAY.get((owner, fn.name, arg.arg)) if owner else None
        if shown:
            text += f": {shown.replace(" | ", " or ")}"
        elif arg.annotation is not None:
            text += f": {annotation(arg.annotation)}"
        if default is not None:
            text += f" = {clean(ast.unparse(default))}"
        parts.append(text)
    if args.kwonlyargs:
        parts.append("*")
        for arg, default in zip(args.kwonlyargs, args.kw_defaults):
            text = arg.arg
            if arg.annotation is not None:
                text += f": {annotation(arg.annotation)}"
            if default is not None:
                text += f" = {clean(ast.unparse(default))}"
            parts.append(text)
    return ", ".join(parts)


class Member:
    def __init__(self, name, kind, signature, cpp=""):
        self.name = name
        self.kind = kind
        self.signature = signature
        self.cpp = cpp


def class_members(cls):
    header_name, header_text = header_for(cls.name)
    members = []
    properties = {}
    setters = set()
    for node in cls.body:
        if isinstance(node, ast.FunctionDef):
            decorators = [ast.unparse(d) for d in node.decorator_list]
            if node.name.startswith("__") and node.name not in DUNDER_KEEP:
                continue
            if any(d.endswith(".setter") for d in decorators):
                setters.add(node.name)
                continue
            cpp = ""
            if header_text:
                name = camel(node.name)
                if re.search(rf"\b{name}\b", header_text):
                    cpp = name
            if "property" in decorators:
                properties[node.name] = Member(node.name, "property", f"{node.name}: {annotation(node.returns)}", cpp)
            elif "staticmethod" in decorators:
                members.append(Member(node.name, "static", f"{node.name}({format_args(node, False, cls.name)}) -> {annotation(node.returns)}", cpp))
            elif node.name == "__init__":
                members.append(Member("__init__", "constructor", f"{cls.name}({format_args(node, True, cls.name)})", header_name or ""))
            else:
                members.append(Member(node.name, "method", f"{node.name}({format_args(node, True, cls.name)}) -> {annotation(node.returns)}", cpp))
        elif isinstance(node, ast.AnnAssign) and isinstance(node.target, ast.Name) and node.target.id != "__members__":
            members.append(Member(node.target.id, "attribute", f"{node.target.id}: {annotation(node.annotation)}", ""))
    for name in setters:
        if name in properties:
            properties[name].kind = "rw"
    ordered = [m for m in members if m.kind == "constructor"]
    ordered += sorted(properties.values(), key=lambda m: m.name)
    ordered += sorted([m for m in members if m.kind in ("method", "static")], key=lambda m: m.name)
    ordered += [m for m in members if m.kind == "attribute"]
    return ordered


def enum_values(cls):
    for node in cls.body:
        if isinstance(node, ast.AnnAssign) and isinstance(node.target, ast.Name) and node.target.id == "__members__":
            names = [
                n.target.id for n in cls.body
                if isinstance(n, ast.AnnAssign) and isinstance(n.target, ast.Name) and n.target.id != "__members__"
            ]
            return names
    return None


def first_sentence(text):
    return text


def md_escape(text):
    return text


def table(members, labels, descriptions=None):
    has_cpp = any(m.cpp for m in members)
    head = [labels["member"], labels["kind"]]
    if has_cpp:
        head.append(labels["cpp"])
    if descriptions:
        head.append(labels["description"])
    lines = ["| " + " | ".join(head) + " |", "|" + "---|" * len(head)]
    for m in members:
        kind = labels["constructor"] if m.kind == "constructor" else labels.get(m.kind, m.kind)
        cells = [f"`{md_escape(m.signature)}`", kind]
        if has_cpp:
            cells.append(f"`{m.cpp}`" if m.cpp else "—")
        if descriptions:
            cells.append(descriptions.get(m.name, ""))
        lines.append("| " + " | ".join(cells) + " |")
    return "\n".join(lines)


def class_section(cls, lang, labels, level="##"):
    index = LANGUAGE_INDEX[lang]
    out = [f"{level} {cls.name}", ""]
    description = DESCRIPTIONS.get(cls.name)
    if description:
        out.append(description[index])
        out.append("")
    facts = []
    if cls.name in ACCESS:
        facts.append(f"**{labels['access']}:** `{ACCESS[cls.name]}`")
    header_name, _ = header_for(cls.name)
    if header_name:
        link = REFERENCE.get(cls.name)
        if cls.name == "SaveSlotService" and lang != "en":
            link = link.replace("saveslotsdir", {"it": "saveslotscartella", "fr": "saveslotsdossier", "es": "saveslotscarpeta", "de": "saveslotsordner", "ja": "saveslotsフォルダ", "zh": "saveslots文件夹", "pt": "saveslotspasta"}[lang])
        text = f"[`{header_name}`]({link})" if link else f"`{header_name}`"
        facts.append(f"**{labels['cppclass']}:** {text}")
    if facts:
        out.append(" · ".join(facts))
        out.append("")
    enum = enum_values(cls)
    if enum is not None:
        out.append(f"{labels['values']}: " + ", ".join(f"`{cls.name}.{v}`" for v in enum))
        out.append("")
        return "\n".join(out)
    members = class_members(cls)
    if not members:
        out.append("—")
        out.append("")
        return "\n".join(out)
    descriptions = None
    if cls.name == "GameContext":
        descriptions = {}
        for m in members:
            ret = m.signature.split(": ", 1)[-1]
            if ret in DESCRIPTIONS and m.kind == "property":
                descriptions[m.name] = DESCRIPTIONS[ret][index]
    out.append(table(members, labels, descriptions))
    out.append("")
    return "\n".join(out)


def subclass_section(init_path, labels, lang):
    index = LANGUAGE_INDEX[lang]
    tree = ast.parse(init_path.read_text(encoding="utf-8"))
    out = [f"## {labels['subclass_title']}", "", labels["subclass_intro"], ""]
    for node in tree.body:
        if not isinstance(node, ast.ClassDef):
            continue
        out.append(f"### {node.name}")
        out.append("")
        lines = [f"| {labels['member']} | {labels['kind']} | {labels['description']} |", "|---|---|---|"]
        for fn in node.body:
            if not isinstance(fn, ast.FunctionDef):
                continue
            abstract = any(ast.unparse(d).endswith("abstractmethod") for d in fn.decorator_list)
            args = format_args(fn, True)
            kind = labels["abstract"] if abstract else labels["default"]
            note = SUBCLASS_NOTES.get(node.name, {}).get(fn.name)
            lines.append(f"| `{fn.name}({args})` | {kind} | {note[index] if note else ''} |")
        out.append("\n".join(lines))
        out.append("")
    return "\n".join(out)


def free_functions(tree):
    return [n for n in tree.body if isinstance(n, ast.FunctionDef)]


def build(lang, stub_path, init_path, out_dir):
    labels = TEXT[lang]
    tree = ast.parse(stub_path.read_text(encoding="utf-8"))
    classes = {n.name: n for n in tree.body if isinstance(n, ast.ClassDef)}
    load_headers()

    def is_exception(cls):
        return any(isinstance(b, ast.Name) and b.id in ("RuntimeError",) for b in cls.bases)

    exceptions = sorted(n for n, c in classes.items() if is_exception(c))
    enums = sorted(n for n, c in classes.items() if enum_values(c) is not None)
    claimed = set(SERVICES) | set(MODEL) | set(exceptions) | set(enums)
    results = sorted(n for n in classes if n in RESULTS and n not in claimed)
    data = sorted(n for n in classes if n not in claimed and n not in results)

    note = f"<!-- {labels['generated']} -->"

    services = [f"# {labels['services_title']}", "", f"{labels['see']}", "", note, "", labels["services_intro"], "",
                labels["reading"], ""]
    services.append(subclass_section(init_path, labels, lang))
    for name in SERVICES:
        if name in classes:
            services.append(class_section(classes[name], lang, labels))
    (out_dir / "03-python-api-services.md").write_text(fix_reference_anchors("\n".join(services), out_dir.parents[2], lang), encoding="utf-8")

    model = [f"# {labels['model_title']}", "", f"{labels['see']}", "", note, "", labels["model_intro"], "",
             labels["reading"], ""]
    for name in MODEL:
        if name in classes:
            model.append(class_section(classes[name], lang, labels))
    (out_dir / "04-python-api-model.md").write_text(fix_reference_anchors("\n".join(model), out_dir.parents[2], lang), encoding="utf-8")

    other = [f"# {labels['data_title']}", "", f"{labels['see']}", "", note, "", labels["data_intro"], "",
             labels["reading"], ""]
    other += [f"## {labels['data_models']}", ""]
    for name in data:
        other.append(class_section(classes[name], lang, labels, "###"))
    other += [f"## {labels['results']}", ""]
    for name in results:
        other.append(class_section(classes[name], lang, labels, "###"))
    other += [f"## {labels['enums']}", "", labels["enum_note"], ""]
    for name in enums:
        enum = enum_values(classes[name])
        other.append(f"- **{name}**: " + ", ".join(f"`{v}`" for v in enum))
    other += ["", f"## {labels['errors']}", "", labels["errors_text"], ""]
    for name in exceptions:
        other.append(f"- `{name}`")
    other += ["", f"## {labels['functions']}", "", labels["functions_text"], ""]
    rows = [f"| {labels['member']} |", "|---|"]
    for fn in sorted(free_functions(tree), key=lambda f: f.name):
        rows.append(f"| `{fn.name}({format_args(fn, False)}) -> {annotation(fn.returns)}` |")
    other.append("\n".join(rows))
    other.append("")
    (out_dir / "05-python-api-data.md").write_text(fix_reference_anchors("\n".join(other), out_dir.parents[2], lang), encoding="utf-8")


def fix_reference_anchors(text, docs, lang):
    def slug(value):
        value = re.sub(r"[^\w\- ]", "", value.strip().lower())
        return re.sub(r"\s", "-", value)

    cache = {}

    def anchors(name):
        if name not in cache:
            path = docs / lang / "porting" / "python" / "reference" / name
            body = re.sub(r"```.*?```", "", path.read_text(encoding="utf-8"), flags=re.S)
            cache[name] = [slug(re.sub(r"^#+\s*", "", line).replace("`", "")) for line in body.splitlines() if line.startswith("#")]
        return cache[name]

    def replace(match):
        name, anchor = match.group(1), match.group(2)
        wanted = anchor[1:] if anchor.startswith("i") else anchor
        for candidate in anchors(name):
            if candidate.replace("_", "") == wanted or candidate.replace("_", "").replace("-", "") == wanted.replace("-", ""):
                return f"(reference/{name}#{candidate})"
        return match.group(0)

    return re.sub(r"\(reference/([\w-]+\.md)#([\w-]+)\)", replace, text)



def main():
    parser = argparse.ArgumentParser(description="Generate the Python API reference pages from the type stub")
    parser.add_argument("--stub", type=Path, default=ROOT / "porting" / "Python" / "pokelib" / "_native.pyi")
    parser.add_argument("--init", type=Path, default=ROOT / "porting" / "Python" / "pokelib" / "__init__.py")
    parser.add_argument("--docs", type=Path, default=ROOT / "docs" / "md")
    args = parser.parse_args()
    for lang in ("en", "it", "fr", "es", "de", "ja", "zh", "pt"):
        out_dir = args.docs / lang / "porting" / "python"
        out_dir.mkdir(parents=True, exist_ok=True)
        build(lang, args.stub, args.init, out_dir)
        print(f"{lang}: written to {out_dir}")


if __name__ == "__main__":
    main()
