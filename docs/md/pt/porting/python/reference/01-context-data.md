# 1. Contexto, dados, textos e salvamentos

[← Referência](00-index.md)

**Nesta página**

| Item | Para que serve |
|---|---|
| [GameContext](#gamecontext) | A porta de entrada para todos os serviços |
| [DataRepository: `data`](#datarepository-data) | Lê o que está nos JSONs |
| [LocalizationService: `localization`](#localizationservice-localization) | Textos traduzidos e idiomas |
| [Random: `random`](#random-random) | Os números aleatórios da partida |
| [SaveService: `save_service`](#saveservice-save_service) | Salva e recarrega a partida |
| [SaveSlotService: `save_slots(pasta)`](#saveslotservice-save_slotspasta) | Vários salvamentos em uma pasta |

## GameContext

É a porta de entrada. Você o cria com `create_game_context()` e pede os serviços a ele. Ele precisa viver mais que tudo o que você obteve dele.

### Métodos

| Método | Retorna |
|---|---|
| `new_game(id, nome)` | um `GameState` novo, depois do evento `new_game` |
| `save_slots(pasta)` | um novo `SaveSlotService`, seu |
| todos os outros | uma referência ao serviço |

### Substituir

Não. A interface é pública, mas a biblioteca sempre usa o próprio contexto.

## DataRepository: `data`

Lê tudo o que está nos JSONs.

### Métodos

| Conteúdo | Lista | Busca (pode não encontrar) | Pega (erro se faltar) |
|---|---|---|---|
| naturezas | `natures()` | `find_nature` | `nature` |
| curvas de crescimento | `growth_rates()` | `find_growth_rate` | `growth_rate` |
| golpes | `all_moves` | `find_move` | `move` |
| habilidades | `all_abilities()` | `find_ability` | `ability` |
| itens | `all_items()` | `find_item` | `item` |
| espécies | `all_species()` | `find_species`, `find_species_by_dex` | `species` |
| treinadores | `all_trainers()` | `find_trainer` | `trainer` |
| prédios | `all_buildings()` | `find_building` | `building` |
| mapas | `all_maps()` | `find_map` | `map` |
| missões | `all_quests()` | `find_quest` | `quest` |
| lojas | `all_shops()` | `find_shop` | `shop` |

Há ainda `types`, `new_game_config()`, `world_config()`, `game_config()`, `battle_config()` e `is_known_flag(flag)`.

### Exemplo

```python
for species in game.data.all_species():
    print(f"{species.dex_number} {species.id}")

chart = game.data.types
multiplier = chart.effectiveness("water", "fire")

move = game.data.find_move("tackle")
if move:
    print(move.power)
```

### O que você pode fazer com ele

- Uma Pokédex completa com estatísticas e golpes.
- Uma tela que explica um item ou um golpe.
- Saber em quais mapas vive uma espécie, a partir de `species.encounters`.
- Uma tabela de tipos.

### Substituir

Não. Você muda os dados com `data_override_directory`. Os formatos estão no capítulo [O seu conteúdo](../guide/09-your-content.md). Um JSON errado lança `DataError` na inicialização.

### Usado pela biblioteca por

Quase todos os serviços.

## LocalizationService: `localization`

### Métodos

| Método | Faz |
|---|---|
| `text(chave, parametros)` | o texto traduzido, com `{nome}` substituídos |
| `has(chave)` | diz se a chave existe |
| `language()`, `default_language` | idioma atual e de reserva |
| `languages()`, `language_name(id)` | para o menu de idiomas |
| `set_language(id)` | troca de idioma na hora |

Se uma chave faltar no idioma atual, usa o inglês. Se faltar lá também, retorna a própria chave.

### Exemplo

```python
for id in game.localization.languages():
    print(game.localization.language_name(id))

game.localization.set_language("it")
name = game.localization.text("species.pikachu")
```

### O que você pode fazer com ele

Menu de idiomas, textos seus no mesmo arquivo dos da biblioteca, nomes de espécies e golpes.

### Substituir

Dentro da biblioteca, não. Você muda os textos em `locales/`, mesmo só alguns, ou adiciona um idioma. Mas `describe_battle_event` aceita qualquer `LocalizationService`: ali você pode passar o seu.

### Usado pela biblioteca por

`item_service` (mensagens), `battle_sessions` (frases e menus).

## Random: `random`

### Métodos

| Método | Faz |
|---|---|
| `next_int(min, max)` | um inteiro, extremos incluídos |
| `chance(porcentagem)` | verdadeiro com essa probabilidade |
| `next_double()` | entre 0 e 1 |

### Exemplo

```python
if game.random.chance(10):
    "Evento raro!\n"
```

### O que você pode fazer com ele

Eventos aleatórios seus que respeitam a seed da partida.

### Substituir

Não. Você pode fixar `random_seed` para ter partidas reproduzíveis, útil nos testes.

### Usado pela biblioteca por

Fábrica de Pokémon, motor de batalha, IA, encontros, creche, exploração.

## SaveService: `save_service`

### Métodos

| Método | Faz | Executa o evento |
|---|---|---|
| `save(state, file)` | grava a partida | não |
| `save_game(state, file)` | como acima | `game_saved` |
| `load_state(file)` | relê a partida | `game_loaded` |
| `serialize`, `deserialize_state` | o mesmo sobre uma string | `game_loaded` na leitura |
| `describe(file)` | um resumo `SaveSummary` sem carregar | não |
| `save(player, file)`, `load`, `serialize(player)`, `deserialize` | só o jogador, sem relógio nem configurações | não |

Os erros são `SaveError`.

### Exemplo

```python
game.save_service.save_game(state, "save.json")
loaded = game.save_service.load_state("save.json")

text = game.save_service.serialize(state)
summary = game.save_service.describe("save.json")
print(f"{summary.player_name} {summary.badges}")
```

### O que você pode fazer com ele

Salvamento automático, salvamento na nuvem (com a string), prévia no menu principal.

### Substituir

O formato, não. Para gravar em outro lugar (nuvem, banco de dados, criptografia), use `serialize` e `deserialize_state` e cuide você do transporte. Para dados seus, use `state.set_setting`.

### Usado pela biblioteca por

`save_slots()`.

## SaveSlotService: `save_slots(pasta)`

### Métodos

| Método | Faz |
|---|---|
| `list()` | os slots, do mais recente, inclusive os corrompidos (`valid == false`) |
| `save(slot, state)`, `load(slot)` | grava e lê |
| `exists(slot)`, `remove(slot)`, `path(slot)`, `directory` | gerenciamento |

O nome de um slot tem no máximo 32 caracteres: letras, dígitos, `_` e `-`. O `save` dos slots **não** executa `game_saved`. `load` executa `game_loaded`.

### Exemplo

```python
slots = game.save_slots("saves")
slots.save("slot-1", state)

for info in slots.list():
    print(info.slot, "" if info.valid else " (corrompido)")
```

### Substituir

Sim, facilmente: é um objeto seu, você pode escrever outra implementação de `SaveSlotService` sobre `serialize`.
