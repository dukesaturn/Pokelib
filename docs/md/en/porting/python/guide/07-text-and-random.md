# 7. Text, languages and randomness

[Italiano](../../../../it/porting/python/guide/07-text-and-random.md) · [Index](../00-index.md)

## In short

| I want... | I use |
|---|---|
| a translated text | `localization.text("move.ember")` |
| to change language | `localization.set_language("it")` |
| to roll a die | `random.next_int(1, 6)` |

- **Events that fire:** none
- **You can change:** texts in `locales/*.json`; the seed with `random_seed`
- **All the details:** [text and randomness](../reference/01-context-data.md)

## Ids go in, text comes out

There are no sentences for the player in the code. Objects give you ids (`charmander`, `ember`), and localization translates them.

```python
loc = game.localization

loc.text("species." + pokemon.species.id)
loc.text("move.thunderbolt")
loc.text("message.item.hp_restored", pokemon="Pikachu", amount="20")

loc.language = "en"    # change whenever you want
```

For the language menu: `loc.languages()` and `loc.language_name("it")`.

## The keys

| What | Key |
|---|---|
| species, move, item | `species.<id>`, `move.<id>`, `item.<id>` |
| species description, egg group | `species_description.<id>`, `egg_group.<id>` |
| ability | `ability.<id>`, `ability_description.<id>` |
| type, nature, stat, status, gender | `type.<id>`, `nature.<id>`, `stat.<id>`, `status.<id>`, `gender.<id>` |
| bag pockets | `category.<id>` |
| maps, buildings, tiles | `map.name.<id>`, `building.name.<id>`, `building_kind.<kind>`, `tile.<id>` |
| time of day, weather, terrain | `time_of_day.<id>`, `weather.<id>`, `terrain.<id>` |
| trainers | `trainer.name.<id>`, `trainer_class.<class>` |
| quests | `quest.name.<id>`, `quest.description.<id>`, `quest.objective.<id>.<milestone>` |
| shops | `shop.name.<id>` |

You can add **your own keys** (menus, dialogues) in the same files and read them with `text`.

If a key is missing in the chosen language, English is used; if it is missing there too, you see the key on screen. No crash, and the error stands out.

## Randomness

All chance goes through a single service. Use it for your own things too:

```python
chance = game.random
chance.next_int(1, 6)  # both ends included
chance.chance(25)  # True one time in four
chance.next_double()  # between 0 and 1
```

With the same `random_seed` and the same choices, the game repeats identically: precious for tests, replays and reproducing a bug.

Examples: `localization_example`, `random_example`.

Next: [8. Saving](08-saving.md)
