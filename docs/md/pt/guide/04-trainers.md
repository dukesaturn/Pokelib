# 4. Treinadores, PC, Pokédex, trocas e ovos

[Italiano](../../it/guide/04-trainers.md) · [English](../../en/guide/04-trainers.md) · [Français](../../fr/guide/04-trainers.md) · [Español](../../es/guide/04-trainers.md) · [Deutsch](../../de/guide/04-trainers.md) · [日本語](../../ja/guide/04-trainers.md) · [简体中文](../../zh/guide/04-trainers.md)

Há dois tipos de treinador: o `Player` (quem joga) e o `Npc` (os outros). Ambos têm **equipe, mochila e dinheiro**.

```cpp
pokelib::Player eu = game->trainerFactory().createPlayer("player", "Red");
pokelib::Npc rival = game->trainerFactory().createNpc("rival_blue");   // de data/trainers/
```

O jogador tem dois identificadores. `id()` é a chave textual que você escolhe (aqui `"player"`): serve para os Pokémon (`ownerId`) e para o salvamento. `trainerNumber()` é o **ID de treinador**: 16 dígitos decimais aleatórios, gerados quando o `Player` é criado e escritos no arquivo de salvamento (`trainerNumber`), assim não mudam a cada carregamento. Um salvamento antigo sem o campo recebe um novo; um valor que não tenha 16 dígitos faz lançar `SaveError`. Os `Npc` não o têm; os Pokémon lembram o nome e o número do seu primeiro treinador.

Normalmente você não cria o jogador assim: usa `game->newGame(...)`, que também lhe dá o [equipamento inicial](12-game-loop.md#o-novo-jogo).

## Em resumo

| Quero... | Uso |
|---|---|
| dar um Pokémon | `gifts().give(player, pokemon)` |
| o inicial | `gifts().chooseStarter(player, pokemon)` |
| um treinador dos dados | `trainerFactory().createNpc("rival_blue")` |
| trocar | `pokemonTrade().trade(a, 0, b, 0)` |
| usar a creche | `breeding().deposit(player, 0)` |

- **Eventos que disparam:** `pokemon_received`, `starter_chosen`, `trade_completed`, `egg_hatched`
- **Você pode mudar:** o que acontece depois, com os [eventos](02-events.md); ovos em `game.json`
- **Todos os detalhes:** [serviços](../reference/02-pokemon-trainers.md), [modelos](../reference/06-models.md)

## A equipe

```cpp
player.party();                   // até 6 Pokémon
player.swapParty(0, 1);           // muda a ordem
player.partyMember(0).heal(10);   // modifica um Pokémon
player.ableCount();               // quantos podem lutar
player.healAll();                 // cura todos
```

## Dar um Pokémon ao jogador

Inicial, captura, presente: a chamada é sempre uma só.

```cpp
const auto destino = player.receivePokemon(game->pokemonFactory().create("pidgey", 4));
if (destino == pokelib::ReceiveDestination::Pc) {
    /* "foi enviado para o PC" */
}
if (destino == pokelib::ReceiveDestination::None) {
    /* não há lugar */
}
```

Preenche a equipe, depois o PC, e marca a espécie na Pokédex.

Se é um momento do jogo (um presente, o inicial), passe por `gifts()`: faz a mesma coisa e executa o evento, assim você pode reagir.

```cpp
game->gifts().give(player, game->pokemonFactory().create("eevee", 10));
// define has_starter
game->gifts().chooseStarter(player, game->pokemonFactory().create("squirtle", 5));
```

## O PC

```cpp
player.depositToPc(1);               // false se fosse o último capaz de lutar
player.withdrawFromPc(0, 0);         // box 0, espaço 0
if (auto p = player.pc().at(0, 0)) {
    /* p->get() é o Pokémon naquele espaço */
}
```

No PC também ficam os itens (`player.pcItems()`). A quantidade e o tamanho dos boxes estão nos dados. Se o PC só deve funcionar nos Centros, use o [serviço Centro](11-places-and-people.md#centro-pokémon-e-pc).

## A Pokédex

Cada espécie está não vista, vista ou capturada. As batalhas a atualizam sozinhas.

```cpp
player.pokedex().markSeen("mew");   // por exemplo depois de um vídeo
player.pokedex().caughtCount();
for (const auto& entrada : player.pokedex().entries()) {
    /* dexNumber, speciesId, status */
}
```

A ficha de uma espécie (altura, peso, habilidade, sexo, grupos de ovo, captura e descrição) é lida dos dados, sem serviços extras:

```cpp
const auto& especie = context.data().species("bulbasaur");
especie.heightDm;      // decímetros: 7 = 0,7 m
especie.weightHg;      // hectogramas: 69 = 6,9 kg
especie.abilities;     // ids; o nome é ability.<id>
especie.malePercent;   // vazio = sem sexo
especie.eggGroups;     // ids; o nome é egg_group.<id>
especie.catchRate;
context.localization().text("species_description." + especie.id);
```

## Dinheiro, insígnias e passos

```cpp
player.addMoney(500);
if (player.spendMoney(200)) {
    /* pago */
}
player.addBadge("boulder");
player.hasBadge("boulder");
```

## Os treinadores NPC

Eles são escritos nos dados. Um `Npc` também diz como apresentá-lo:

```cpp
auto& texto = game->localization();
texto.text(rival.nameKey());   // o nome
rival.trainerClass();          // a classe, para escolher o sprite
if (auto linha = rival.dialogueKey("intro"))
    texto.text(*linha);
```

Para colocá-los no mapa e fazer com que desafiem você, veja o [capítulo 11](11-places-and-people.md#treinadores-no-mapa).

## Trocas

A troca acontece entre dois jogadores (duas partidas, ou um NPC que você construiu como `Player`).

```cpp
pokelib::Player amigo = game->trainerFactory().createPlayer("amigo", "Verde");
amigo.receivePokemon(game->pokemonFactory().create("kadabra", 20));

auto& trocas = game->pokemonTrade();
if (trocas.canTrade(player, 0, amigo, 0)) {
    const auto resultado = trocas.trade(player, 0, amigo, 0);
    if (resultado.firstEvolvedInto) {
        /* o Pokémon recebido pelo player evoluiu */
    }
}
```

O Pokémon lembra o seu primeiro treinador: `originalTrainerId()` (a chave textual), `originalTrainerName()` (o nome) e `originalTrainerNumber()` (o ID de treinador de 16 dígitos, vazio nos `Npc`), e as evoluções por troca disparam aqui. Levar os dados de uma máquina para outra (rede, arquivo) é tarefa sua.

## Creche e ovos

Você decide onde fica a creche; a biblioteca cuida do que acontece lá dentro.

```cpp
auto& creche = game->breeding();
creche.deposit(player, 0);   // deixa o primeiro Pokémon (no máximo dois)
creche.deposit(player, 0);
creche.step(player, 1);   // avança a creche em um passo
if (creche.hasEgg(player))
    creche.collectEgg(player);

for (std::size_t i : creche.stepEggs(player, 1)) {
    /* o ovo na posição i chocou */
}
creche.withdraw(player, 0);
```

- Dois Pokémon geram ovos se forem macho e fêmea e tiverem um grupo de ovo em comum (`compatible`).
- O filhote é a primeira evolução da mãe e herda alguns IVs.
- Um ovo (`isEgg()`) não luta e não se cura.
- A probabilidade e os passos necessários são ajustados em `config/game.json`.

Se você move o jogador com [`exploration().step`](12-game-loop.md), creche e ovos já avançam sozinhos (evento `step_taken`): **não** chame `step` e `stepEggs`, senão cada passo seria contado duas vezes.

Exemplos: `trainer_factory_example`, `trade_example`, `breeding_example`.

A seguir: [5. Itens](05-items.md)
