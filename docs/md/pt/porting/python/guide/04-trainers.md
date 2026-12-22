# 4. Treinadores, PC, Pokédex, trocas e ovos

[Italiano](../../../../it/porting/python/guide/04-trainers.md) · [English](../../../../en/porting/python/guide/04-trainers.md) · [Français](../../../../fr/porting/python/guide/04-trainers.md) · [Español](../../../../es/porting/python/guide/04-trainers.md) · [Deutsch](../../../../de/porting/python/guide/04-trainers.md) · [日本語](../../../../ja/porting/python/guide/04-trainers.md) · [简体中文](../../../../zh/porting/python/guide/04-trainers.md)

Há dois tipos de treinador: o `Player` (quem joga) e o `Npc` (os outros). Ambos têm **equipe, mochila e dinheiro**.

```python
eu = game.trainer_factory.create_player("player", "Red")
rival = game.trainer_factory.create_npc("rival_blue")  # de data/trainers/
```

O jogador tem dois identificadores. `id` é a chave textual que você escolhe (aqui `"player"`): serve para os Pokémon (`owner_id`) e para o salvamento. `trainer_number` é o **ID de treinador**: 16 dígitos decimais aleatórios, gerados quando o `Player` é criado e escritos no arquivo de salvamento (`trainer_number`), assim não mudam a cada carregamento. Um salvamento antigo sem o campo recebe um novo; um valor que não tenha 16 dígitos faz lançar `SaveError`. Os `Npc` não o têm; os Pokémon lembram o nome e o número do seu primeiro treinador.

Normalmente você não cria o jogador assim: usa `game.new_game(...)`, que também lhe dá o [equipamento inicial](12-game-loop.md#o-novo-jogo).

## Em resumo

| Quero... | Uso |
|---|---|
| dar um Pokémon | `gifts.give(player, pokemon)` |
| o inicial | `gifts.choose_starter(player, pokemon)` |
| um treinador dos dados | `trainer_factory.create_npc("rival_blue")` |
| trocar | `pokemon_trade.trade(a, 0, b, 0)` |
| usar a creche | `breeding.deposit(player, 0)` |

- **Eventos que disparam:** `pokemon_received`, `starter_chosen`, `trade_completed`, `egg_hatched`
- **Você pode mudar:** o que acontece depois, com os [eventos](02-events.md); ovos em `game.json`
- **Todos os detalhes:** [serviços](../reference/02-pokemon-trainers.md), [modelos](../reference/06-models.md)

## A equipe

```python
player.party  # até 6 Pokémon
player.swap_party(0, 1)  # muda a ordem
player.party_member(0).heal(10)  # modifica um Pokémon
player.able_count  # quantos podem lutar
player.heal_all()  # cura todos
```

## Dar um Pokémon ao jogador

Inicial, captura, presente: a chamada é sempre uma só.

```python
destino = player.receive_pokemon(game.pokemon_factory.create("pidgey", 4))
if destino == pokelib.ReceiveDestination.PC:
    ...  # "foi enviado para o PC"
if destino == pokelib.ReceiveDestination.NONE:
    ...  # não há lugar
```

Preenche a equipe, depois o PC, e marca a espécie na Pokédex.

Se é um momento do jogo (um presente, o inicial), passe por `gifts`: faz a mesma coisa e executa o evento, assim você pode reagir.

```python
game.gifts.give(player, game.pokemon_factory.create("eevee", 10))
# define has_starter
game.gifts.choose_starter(player, game.pokemon_factory.create("squirtle", 5))
```

## O PC

```python
player.deposit_to_pc(1)  # False se fosse o último capaz de lutar
player.withdraw_from_pc(0, 0)  # box 0, espaço 0
p = player.pc.at(0, 0)
if p:
    ...  # p->get() é o Pokémon naquele espaço
```

No PC também ficam os itens (`player.pc_items`). A quantidade e o tamanho dos boxes estão nos dados. Se o PC só deve funcionar nos Centros, use o [serviço Centro](11-places-and-people.md#centro-pokémon-e-pc).

## A Pokédex

Cada espécie está não vista, vista ou capturada. As batalhas a atualizam sozinhas.

```python
player.pokedex.mark_seen("mew")  # por exemplo depois de um vídeo
player.pokedex.caught_count
for entrada in player.pokedex.entries():
    ...  # dexNumber, speciesId, status
```

A ficha de uma espécie (altura, peso, habilidade, sexo, grupos de ovo, captura e descrição) é lida dos dados, sem serviços extras:

```python
species = game.data.species("bulbasaur")

species.height_dm       # decímetros: 7 = 0,7 m
species.weight_hg       # hectogramas: 69 = 6,9 kg
species.abilities       # ids; o nome é ability.<id>
species.male_percent    # vazio = sem sexo
species.egg_groups      # ids; o nome é egg_group.<id>
species.catch_rate

game.localization.text("species_description." + species.id)
```

## Dinheiro, insígnias e passos

```python
player.add_money(500)
if player.spend_money(200):
    ...  # pagato
player.add_badge("boulder")
player.has_badge("boulder")
```

## Os treinadores NPC

Eles são escritos nos dados. Um `Npc` também diz como apresentá-lo:

```python
texto = game.localization
texto.text(rival.name_key)  # o nome
rival.trainer_class  # a classe, para escolher o sprite
linha = rival.dialogue_key("intro")
if linha:
    texto.text(linha)
```

Para colocá-los no mapa e fazer com que desafiem você, veja o [capítulo 11](11-places-and-people.md#treinadores-no-mapa).

## Trocas

A troca acontece entre dois jogadores (duas partidas, ou um NPC que você construiu como `Player`).

```python
amigo = game.trainer_factory.create_player("amigo", "Verde")
amigo.receive_pokemon(game.pokemon_factory.create("kadabra", 20))

trocas = game.pokemon_trade
if trocas.can_trade(player, 0, amigo, 0):
    resultado = trocas.trade(player, 0, amigo, 0)
    if resultado.first_evolved_into:
        ...  # o Pokémon recebido pelo player evoluiu
```

O Pokémon lembra o seu primeiro treinador: `original_trainer_id` (a chave textual), `original_trainer_name` (o nome) e `original_trainer_number` (o ID de treinador de 16 dígitos, vazio nos `Npc`), e as evoluções por troca disparam aqui. Levar os dados de uma máquina para outra (rede, arquivo) é tarefa sua.

## Creche e ovos

Você decide onde fica a creche; a biblioteca cuida do que acontece lá dentro.

```python
creche = game.breeding
creche.deposit(player, 0)  # deixa o primeiro Pokémon (no máximo dois)
creche.deposit(player, 0)
creche.step(player, 1)  # avança a creche em um passo
if creche.has_egg(player):
    creche.collect_egg(player)

for i in creche.step_eggs(player, 1):
    ...  # o ovo na posição i chocou
creche.withdraw(player, 0)
```

- Dois Pokémon geram ovos se forem macho e fêmea e tiverem um grupo de ovo em comum (`compatible`).
- O filhote é a primeira evolução da mãe e herda alguns IVs.
- Um ovo (`is_egg`) não luta e não se cura.
- A probabilidade e os passos necessários são ajustados em `config/game.json`.

Se você move o jogador com [`exploration.step`](12-game-loop.md), creche e ovos já avançam sozinhos (evento `step_taken`): **não** chame `step` e `step_eggs`, senão cada passo seria contado duas vezes.

Exemplos: `trainer_factory_example`, `trade_example`, `breeding_example`.

A seguir: [5. Itens](05-items.md)
