# 4. Entrenadores, PC, Pokédex, intercambios y huevos

[Italiano](../../../../it/porting/python/guide/04-trainers.md) · [English](../../../../en/porting/python/guide/04-trainers.md) · [Français](../../../../fr/porting/python/guide/04-trainers.md) · [Índice](../00-index.md)

Hay dos tipos de entrenador: el `Player` (quien juega) y el `Npc` (los demás). Ambos tienen **equipo, mochila y dinero**.

```python
yo = game.trainer_factory.create_player("player", "Rojo")
rival = game.trainer_factory.create_npc("rival_blue")  # de data/trainers/
```

El jugador tiene dos identificadores. `id` es la clave de texto que eliges tú (aquí `"player"`): sirve para los Pokémon (`owner_id`) y para el guardado. `trainer_number` es el **ID de entrenador**: 16 cifras decimales aleatorias, generadas cuando se crea el `Player` y escritas en el archivo de guardado (`trainer_number`), así que no cambian en cada carga. Un guardado antiguo sin el campo recibe uno nuevo; un valor que no sea de 16 cifras hace que se lance `SaveError`. Los `Npc` no lo tienen; los Pokémon recuerdan nombre y número de su primer entrenador.

Normalmente el jugador no lo creas así: usas `game.new_game(...)`, que le da también la [dotación inicial](12-game-loop.md#la-partida-nueva).

## En breve

| Quiero... | Uso |
|---|---|
| dar un Pokémon | `gifts.give(player, pokemon)` |
| el inicial | `gifts.choose_starter(player, pokemon)` |
| un entrenador de los datos | `trainer_factory.create_npc("rival_blue")` |
| intercambiar | `pokemon_trade.trade(a, 0, b, 0)` |
| usar la guardería | `breeding.deposit(player, 0)` |

- **Eventos que se lanzan:** `pokemon_received`, `starter_chosen`, `trade_completed`, `egg_hatched`
- **Puedes cambiar:** qué ocurre después, con los [eventos](02-events.md); huevos en `game.json`
- **Todos los detalles:** [servicios](../reference/02-pokemon-trainers.md), [modelos](../reference/06-models.md)

## El equipo

```python
player.party  # hasta 6 Pokémon
player.swap_party(0, 1)  # cambia el orden
player.party_member(0).heal(10)  # modifica un Pokémon
player.able_count  # cuántos pueden combatir
player.heal_all()  # cura a todos
```

## Dar un Pokémon al jugador

Inicial, captura, regalo: la llamada es siempre una.

```python
destino = player.receive_pokemon(game.pokemon_factory.create("pidgey", 4))
if destino == pokelib.ReceiveDestination.PC:
    ...  # "se ha enviado al PC"
if destino == pokelib.ReceiveDestination.NONE:
    ...  # no hay sitio
```

Llena el equipo, después el PC, y marca la especie en la Pokédex.

Si es un momento del juego (un regalo, el inicial) pasa por `gifts`: hace lo mismo y ejecuta el evento, así puedes reaccionar.

```python
game.gifts.give(player, game.pokemon_factory.create("eevee", 10))
# establece has_starter
game.gifts.choose_starter(player, game.pokemon_factory.create("squirtle", 5))
```

## El PC

```python
player.deposit_to_pc(1)  # False si fuera el último capaz de luchar
player.withdraw_from_pc(0, 0)  # caja 0, casilla 0
p = player.pc.at(0, 0)
if p:
    ...  # p->get() es el Pokémon de esa casilla
```

En el PC hay también objetos (`player.pc_items`). El número y el tamaño de las cajas están en los datos. Si el PC debe funcionar solo en los Centros, usa el [servicio del Centro](11-places-and-people.md#centro-pokémon-y-pc).

## La Pokédex

Cada especie es no vista, vista o capturada. Los combates la actualizan solos.

```python
player.pokedex.mark_seen("mew")  # por ejemplo después de una secuencia
player.pokedex.caught_count
for entrada in player.pokedex.entries():
    ...  # dexNumber, speciesId, status
```

La ficha de una especie (altura, peso, habilidades, sexo, grupos huevo, captura y descripción) se lee de los datos, sin servicios adicionales:

```python
species = game.data.species("bulbasaur")

species.height_dm       # decímetros: 7 = 0,7 m
species.weight_hg       # hectogramos: 69 = 6,9 kg
species.abilities       # ids; el nombre es ability.<id>
species.male_percent    # vacío = sin sexo
species.egg_groups      # ids; el nombre es egg_group.<id>
species.catch_rate

game.localization.text("species_description." + species.id)
```

## Dinero, medallas y pasos

```python
player.add_money(500)
if player.spend_money(200):
    ...  # pagado
player.add_badge("boulder")
player.has_badge("boulder")
```

## Los entrenadores NPC

Están escritos en los datos. Un `Npc` te dice también cómo presentarlo:

```python
texto = game.localization
texto.text(rival.name_key)  # el nombre
rival.trainer_class  # la clase, para elegir el sprite
linea = rival.dialogue_key("intro")
if linea:
    texto.text(linea)
```

Para ponerlos en el mapa y que te desafíen, mira el [capítulo 11](11-places-and-people.md#entrenadores-en-el-mapa).

## Intercambios

El intercambio se produce entre dos jugadores (dos partidas, o un PNJ que hayas construido como `Player`).

```python
amigo = game.trainer_factory.create_player("amigo", "Verde")
amigo.receive_pokemon(game.pokemon_factory.create("kadabra", 20))

intercambios = game.pokemon_trade
if intercambios.can_trade(player, 0, amigo, 0):
    resultado = intercambios.trade(player, 0, amigo, 0)
    if resultado.first_evolved_into:
        ...  # el Pokémon recibido por player ha evolucionado
```

El Pokémon recuerda a su primer entrenador: `original_trainer_id` (la clave de texto), `original_trainer_name` (el nombre) y `original_trainer_number` (el ID de entrenador de 16 cifras, vacío para los `Npc`), y las evoluciones por intercambio se producen aquí. Llevar los datos de una máquina a otra (red, archivo) es cosa tuya.

## Guardería y huevos

Decides tú dónde está la guardería; la biblioteca gestiona lo que ocurre dentro.

```python
guarderia = game.breeding
guarderia.deposit(player, 0)  # deja el primer Pokémon (máximo dos)
guarderia.deposit(player, 0)
guarderia.step(player, 1)  # hace avanzar la guardería un paso
if guarderia.has_egg(player):
    guarderia.collect_egg(player)

for i in guarderia.step_eggs(player, 1):
    ...  # el huevo del puesto i ha eclosionado
guarderia.withdraw(player, 0)
```

- Dos Pokémon hacen huevos si son macho y hembra y tienen un grupo huevo en común (`compatible`).
- La cría es la primera evolución de la madre y hereda algunos IV.
- Un huevo (`is_egg`) no combate y no se cura.
- Probabilidades y pasos necesarios se ajustan en `config/game.json`.

Si mueves al jugador con [`exploration.step`](12-game-loop.md), guardería y huevos ya avanzan solos (evento `step_taken`): **no** llames a `step` y `step_eggs`, contarías cada paso dos veces.

Ejemplos: `trainer_factory_example`, `trade_example`, `breeding_example`.

Siguiente: [5. Objetos](05-items.md)
