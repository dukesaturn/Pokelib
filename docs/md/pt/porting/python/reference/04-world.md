# 4. Mundo

[← Referência](00-index.md)

Capítulos do guia: [O mundo](../guide/10-world.md), [O ciclo do jogo](../guide/12-game-loop.md).

**Nesta página**

| Item | Para que serve |
|---|---|
| [ExplorationService: `exploration`](#explorationservice-exploration) | Uma tecla apertada, uma chamada |
| [WorldService: `world`](#worldservice-world) | Posição, casas, prédios e Voo |
| [EncounterService: `encounters`](#encounterservice-encounters) | Pokémon selvagens, pesca e repelentes |
| [InteractionService: `interactions`](#interactionservice-interactions) | Conversar e recolher |
| [ClockService: `clock`](#clockservice-clock) | A hora do jogo |
| [TimeOfDayService: `time_of_day`](#timeofdayservice-time_of_day) | Os períodos do dia |

## ExplorationService: `exploration`

É o serviço de alto nível: uma tecla apertada, uma chamada.

### Métodos

| Método | Faz |
|---|---|
| `step(state, direcao)` | portas, movimento, eventos, treinadores, encontros |
| `confirm(state)` | o botão de ação: portas, diálogos, itens, eventos |
| `view(player)` | uma `WorldView` para desenhar |
| `fly_to(player, mapa)` | Voo, com os seus eventos |
| `wild_battle(player, selvagens)` | o `BattleSetup` pronto |
| `finish_wild(player, resultado, inimigos)` | executa `wild_victory`, `caught` ou `fled` |

### Exemplo

```python
result = game.exploration.step(state, pokelib.Direction.UP)
if result.outcome == pokelib.StepOutcome.NEEDS_MOVE:
    print(f"Precisa de {result.required_move}")
if result.wild_encounter:
    session = game.battle_sessions.wild(player, result.wild)
if result.trainer_id:
    session = game.battle_sessions.trainer(player, result.trainer_id)
view = game.exploration.view(player)
```

### O que você pode fazer com ele

Todo o ciclo de uma aventura, em 2D ou 3D.

### Substituir

Se a ordem das regras não agradar, escreva o seu ciclo usando `world`, `events`, `trainer_encounters` e `encounters`. Saiba que assim `map_enter`, `talk`, `step_taken` e semelhantes não disparam sozinhos: você os executa com `events.run`.

### Usado pela biblioteca por

Ninguém. Um envoltório basta.

## WorldService: `world`

É o nível baixo: posição e casas, sem eventos.

### Métodos

| Método | Faz |
|---|---|
| `current_map`, `current_building`, `tile_at` | onde você está |
| `check(player, direcao)` | o que aconteceria |
| `move(player, direcao)` | move |
| `can_destroy`, `destroy` | Cut, Rock Smash |
| `fly_destinations`, `can_fly`, `fly_to` | Voo |
| `can_enter`, `enter`, `can_leave`, `leave` | prédios |
| `mark_visited(player, mapa)` | marca o mapa como visitado (útil para o Voo): quem faz é o evento `map_enter` |
| `turn(player, direcao)` | vira o jogador: quem faz é `building_enter`, `building_exit` e `fly_to` |
| `location_exists(player)`, `move_to_start(player)` | o mapa salvo ainda existe? e o leve de volta ao início: usados por `game_loaded` |

`MoveCheck` diz `Moved`, `Warped`, `Blocked` ou `NeedsMove`. Durante uma cena tudo fica bloqueado.

### Exemplo

```python
if game.world.can_destroy(player):
    game.world.destroy(player)
if game.world.check(player, pokelib.Direction.LEFT).allowed:
    game.world.move(player, pokelib.Direction.LEFT)
```

### O que você pode fazer com ele

Minimapa, percursos automáticos, cursor que mostra aonde se pode ir.

### Substituir

Não. Casas, mapas e pontos de Voo ficam nos JSONs.

### Usado pela biblioteca por

Eventos, interações, exploração, encontros, lojas, Centro, treinadores.

## EncounterService: `encounters`

### Métodos

| Método | Faz |
|---|---|
| `table(mapa, tipo, hora)` | quem pode ser encontrado, com pesos |
| `roll(mapa, tipo, hora)` | sorteia um |
| `on_step(state)` | o sorteio a cada passo: casa, habilidade, repelente |
| `can_fish`, `fish` | pesca |
| `use_repel(player, item)` | repelente |

### Exemplo

```python
for entry in game.encounters.table("route_1", "grass", 12):
    print(f"{entry.species_id} {entry.weight}")
if game.encounters.can_fish(player, "old_rod"):
    hooked = game.encounters.fish(state, "old_rod")
```

### O que você pode fazer com ele

Página de habitat da Pokédex, grama que farfalha, encontros forçados.

### Substituir

Não. Quem aparece e onde se decide em `encounters` nos JSONs das espécies. A probabilidade, nas casas de `config/world.json`.

### Usado pela biblioteca por

Exploração.

## InteractionService: `interactions`

`interact(player, direcao)` olha a casa à frente: conversa, recolhe ou encontra um evento. Define as flags e, para um item no chão, dispara o evento `item_found`, que o coloca na mochila ou, se estiver cheia, no PC (`pokelib.InteractionKind.PICKUP_TO_PC`). Se não couber em lugar nenhum (`PickupBagFull`), fica no mapa. Retorna o id do evento, mas **não o executa**: quem faz isso é `exploration.confirm`.

### Exemplo

```python
found = game.interactions.interact(player)
if found.kind == pokelib.InteractionKind.TALK:
    print(game.localization.text(found.text_key))
```

### Substituir

Não. Pessoas e itens ficam nos JSONs dos mapas.

### Usado pela biblioteca por

Exploração.

## ClockService: `clock`

### Métodos

| Método | Faz |
|---|---|
| `day`, `hour`, `minute`, `period` | leem a hora do jogo |
| `advance(state, segundosReais)` | passa o tempo, conta o tempo de jogo |
| `skip_minutes(state, minutos)` | salta adiante |
| `set_time(state, hora, minuto)` | define a hora |

Executa `time_of_day_changed`. O relógio só avança se você o chamar.

### Exemplo

```python
game.clock.advance(state, 1)
game.clock.set_time(state, 22)
print(game.clock.period(state).id)
```

### O que você pode fazer com ele

Luz do dia, dormir, eventos noturnos.

### Substituir

Velocidade e hora inicial em `config/world.json`. Você pode usar a hora do computador chamando `set_time`.

### Usado pela biblioteca por

Encontros, exploração.

## TimeOfDayService: `time_of_day`

`periods`, `period_at(hora)`, `matches(idsPeriodos, hora)`.

### Exemplo

```python
now = game.time_of_day.period_at(21)
print(now.id)
```

### Substituir

Os períodos ficam em `config/world.json`.

### Usado pela biblioteca por

Relógio, encontros.
