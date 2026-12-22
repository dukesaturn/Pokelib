# 0. Como a biblioteca pensa

[Italiano](../../it/guide/00-concepts.md) · [English](../../en/guide/00-concepts.md) · [Français](../../fr/guide/00-concepts.md) · [Español](../../es/guide/00-concepts.md) · [Deutsch](../../de/guide/00-concepts.md) · [日本語](../../ja/guide/00-concepts.md) · [简体中文](../../zh/guide/00-concepts.md) · [Primeiros passos](01-first-steps.md)

Este capítulo não ensina uma função: ele explica **como a biblioteca é feita**, quais são as suas peças e como elas conversam entre si. Se você o ler uma vez, todos os outros capítulos ficam óbvios. Se pular tudo e depois se pegar perguntando “mas onde esse dado vive?” ou “mas quem executa essa regra?”, a resposta está aqui.

É longo de propósito. Cada seção pode ser lida sozinha.

## O mapa em uma página

O Pokélib é feito de **cinco famílias de coisas**. Todo o resto é um caso particular de uma delas.

| Família | Exemplos | Para que serve | Quem cria |
|---|---|---|---|
| **Contexto** | `IGameContext` | o único ponto de entrada: dele você obtém todo o resto | você, com `createGameContext()` |
| **Dados** | `IDataRepository`, os arquivos JSON | descrevem o *mundo possível*: quais espécies, golpes, mapas existem | a biblioteca, lendo `data/` |
| **Modelos** | `Pokemon`, `Player`, `Bag`, `PcStorage`, `Pokedex`, `GameState` | descrevem o *mundo real da partida*: este Pokémon, esta mochila | os serviços (às vezes você) |
| **Serviços** | `IShopService`, `ICenterService`, `IBattleEngine`... | **sabem fazer as coisas**: verificam se pode e têm as ações puras | o contexto |
| **Eventos** | `IGameEvent` e as 46 classes padrão | **decidem o que acontece** quando algo ocorre, chamando os serviços | a biblioteca (e você, se os substituir) |

```mermaid
flowchart TD
    tu["O seu jogo"] -->|"chama"| ctx["IGameContext"]
    ctx --> srv["Serviços<br/>(verificações + ações)"]
    srv -->|"lê"| dati["Dados JSON<br/>(somente leitura)"]
    srv -->|"modifica"| mod["Modelos<br/>(Player, Pokemon, GameState...)"]
    srv -->|"dispara"| ev["Eventos<br/>(a regra)"]
    ev -->|"chama as ações dos"| srv
    ev -.->|"avisa"| oss["Observadores<br/>(o seu jogo)"]
```

A frase para lembrar é esta:

> **Os serviços expõem a lógica. Os eventos a executam, quando chega o momento.**

O resto do capítulo a desenvolve.

## 1. Dados e partida são dois mundos diferentes

Essa é a distinção mais importante e a mais esquecida.

- Os **dados** são tudo o que está escrito nos arquivos JSON: “existe a espécie Charmander, tem estas estatísticas base, aprende Brasa no nível 7”. São iguais para todos os jogadores, não mudam enquanto se joga, são lidos com `game->data()` e **não são salvos** (já estão nos arquivos do jogo).
- A **partida** é tudo o que pertence a *este* jogador: “tem um Charmander de nível 12 que se chama Chama, tem 3 poções, venceu Flint”. Muda a cada passo, é criada com `newGame` e **é salva**.

```cpp
// dado: sempre igual
const pokelib::SpeciesData& especie = game->data().species("charmander");
// partida: é o SEU Charmander
pokelib::Pokemon chama = game->pokemonFactory().create("charmander", 12);
```

Consequências práticas:

- Adicionar uma espécie = escrever um JSON. Não é preciso recompilar nem mexer no salvamento.
- Um salvamento não contém as estatísticas do Charmander: contém apenas “um Charmander de nível 12 com estes IVs”. Por isso, se você **remover** uma espécie dos dados depois de publicar o jogo, os salvamentos antigos que a contêm são recusados (veja [Salvar e carregar](08-saving.md)).
- Todos os modelos de partida guardam uma referência aos dados. Por isso o contexto precisa **viver mais** que qualquer `Pokemon`, `Player` ou `GameState` que produziu. Na prática: crie o contexto no início do programa e destrua-o no fim.

## 2. `IGameContext`: a porta de entrada

```cpp
#include "pokelib/Services.hpp"

auto game = pokelib::createGameContext();
```

`createGameContext()` faz três coisas, de uma vez só:

1. encontra os dados (os embutidos na biblioteca, ou uma pasta de override sua: veja [O seu conteúdo](09-your-content.md));
2. **lê e valida todos**: se um arquivo estiver errado (um golpe que não existe, um nível negativo), a criação falha imediatamente com um `DataError` que diz o arquivo e o campo. Um jogo em execução nunca encontra dados válidos pela metade;
3. constrói todos os serviços e registra os 46 eventos padrão.

Você pode passar opções:

```cpp
pokelib::GameOptions opcoes;
opcoes.language = "it";      // idioma dos textos
opcoes.randomSeed = 12345;   // aleatoriedade reproduzível (útil em testes)
// os seus JSONs, que vencem os padrão
opcoes.dataOverrideDirectory = "meu_jogo/data";
auto game = pokelib::createGameContext(opcoes);
```

`IGameContext` é apenas uma **lista de acessores**: `data()`, `localization()`, `random()`, `pokemonFactory()`, `itemService()`, `trainerFactory()`, `battleEngine()`, `battleSessions()`, `clock()`, `world()`, `exploration()`, `events()`, `shops()`, `center()`, `quests()`, `saveService()`, `pokedex()`, `obedience()`, `friendship()`, `evolutions()`, `gifts()` e assim por diante. Ele não contém regras: as regras ficam nos serviços e nos eventos.

Por que é uma interface abstrata e não uma classe? Porque assim você pode escrever os seus testes com um contexto falso, e porque a biblioteca pode mudar a implementação sem que o seu código perceba. Pelo mesmo motivo, **você não pode substituir um serviço dentro da biblioteca**: `createGameContext` os cria por conta própria. O que você pode substituir são os **eventos**, que são o lugar certo para mudar as regras (veja [Eventos](02-events.md)).

## 3. Os serviços: dois níveis

Cada serviço (`IShopService`, `ICenterService`, `IFriendshipService`...) é uma classe abstrata com métodos em **dois níveis**:

| Nível | O que faz | Exemplo | Dispara um evento? |
|---|---|---|---|
| **Verificações** | responde “pode?” sem mudar nada | `shops().canBuy(...)`, `center().canHeal(...)`, `center().canUsePc(...)` | não |
| **Ações puras** | muda os modelos, sem verificar nem avisar | `shops().settlePurchase(...)`, `center().restore(...)`, `center().fetch(...)` | não |
| **Ponto de entrada** | verifica e depois **dispara o evento** | `shops().buy(...)`, `center().heal(...)`, `center().withdraw(...)` | **sim** |

O ponto de entrada é o que o seu jogo costuma chamar. Ele sempre faz a mesma coisa em três passos:

```mermaid
flowchart LR
    a["buy(player, 'potion', 3)"] --> b{"canBuy?"}
    b -- não --> c["retorna um resultado que diz por que não<br/>nada acontece"]
    b -- sim --> d["dispara o evento<br/>shop_bought"]
    d --> e["o evento chama<br/>shops().settlePurchase"]
    e --> f["dinheiro e mochila mudam"]
```

Por que toda essa estrutura em vez de uma única função que faz tudo? Por três razões:

1. **Mudar uma regra sem reescrever as verificações.** Quer que comprar dê um desconto de 10%? Substitua o evento `shop_bought`: as verificações (“você tem dinheiro suficiente?”) continuam sendo as da biblioteca.
2. **Reaproveitar as ações.** O seu evento pode chamar `settlePurchase` para fazer o trabalho padrão e depois acrescentar mais (um som, uma estatística).
3. **Observar.** Como tudo o que importa passa por um evento, o seu jogo pode perceber tudo com um único ponto de escuta (seção 6).

Se, em vez disso, você chamar diretamente as ações puras, ou os métodos dos modelos (`player.depositToPc(...)`, `pokemon.evolveTo(...)`), **o evento não dispara**. É útil quando você quer fazer algo “às escondidas”, e é a causa mais comum de “por que o meu evento não dispara?”: a lista está [aqui](02-events.md#por-que-o-meu-evento-não-dispara).

### As famílias de serviços

| Serviço | Acessor | Cuida de |
|---|---|---|
| dados | `data()` | ler espécies, golpes, itens, mapas, treinadores |
| textos | `localization()` | traduzir as chaves para o idioma escolhido |
| aleatoriedade | `random()` | a única fonte de números aleatórios (reproduzível com uma seed) |
| fábricas | `pokemonFactory()`, `trainerFactory()` | criar Pokémon, jogadores, adversários |
| itens | `itemService()` | usar itens nos Pokémon |
| batalha | `battleEngine()`, `battleSessions()`, `battleAis()`, `statusEffects()` | colocar para lutar, em blocos ou por quadros; o que fazem os status |
| mundo | `world()`, `exploration()`, `encounters()`, `interactions()` | mover-se, portas, encontros, conversar, recolher |
| tempo | `clock()`, `timeOfDay()` | hora do mundo e períodos do dia |
| lugares e pessoas | `shops()`, `center()`, `quests()`, `trainerEncounters()` | lojas, Centros e PC, missões, desafios |
| criaturas | `evolutions()`, `friendship()`, `breeding()`, `pokemonTrade()`, `gifts()`, `pokedex()`, `obedience()` | evoluções, amizade, ovos, trocas, presentes, Pokédex, obediência |
| história | `story()`, `events()`, `descriptiveEvents()` | flags, eventos, cenas |
| derrota e salvamento | `defeat()`, `saveService()`, `saveSlots(...)` | o que acontece se você perde, escrita em arquivo |

## 4. Os modelos: os objetos da partida

Os modelos são **objetos com dados e um pouco de comportamento**, sem regras de jogo complexas. `Pokemon` sabe calcular as próprias estatísticas e aprender um golpe, mas não sabe *quando* evoluir: quem decide isso é `evolutions()`.

```mermaid
flowchart TD
    gs["GameState<br/>a partida inteira"] --> pl["Player<br/>o jogador"]
    gs --> tempo["tempo jogado<br/>hora do mundo"]
    gs --> imp["configurações suas"]
    pl --> party["equipe: Pokemon (máx. 6)"]
    pl --> bag["Bag: mochila"]
    pl --> pc["PcStorage: os boxes"]
    pl --> pci["pcItems: itens no PC"]
    pl --> dex["Pokedex"]
    pl --> dc["DayCare: creche"]
    pl --> misc["dinheiro, insígnias, flags,<br/>posição, obediência..."]
```

### `Player` e `Trainer`

`Trainer` é a base: um id, dinheiro, uma mochila, uma equipe. `Player` acrescenta o que só o protagonista precisa: nome, PC, Pokédex, creche, insígnias, flags de história, posição no mapa, mapas visitados, último Centro Pokémon, repelentes, tiles modificados (os arbustos cortados), nível de obediência e itens no PC. Os adversários (`Npc`) são um `Trainer` mais os dados do JSON deles.

O jogador também tem um **id** (`player.id()`), que é a string passada a `newGame`. Serve para reconhecer quem é o treinador original de um Pokémon (`pokemon.originalTrainerId()`), o que conta para trocas e obediência.

### A mochila, o PC e os itens no PC

Há **dois** lugares onde os itens ficam:

| Onde | O que é | Limite | Como chegar |
|---|---|---|---|
| `player.bag()` | a mochila que você usa todo dia | um máximo por pilha (`maxStack`), conforme os dados | `bag().add`, `bag().canAdd` |
| `player.pcItems()` | o depósito de itens do PC | mesmo limite por pilha | `center().receiveItem` quando a mochila está cheia |

Quando você pega um item do chão, o evento `item_found` chama `center().receiveItem`, que diz onde ele foi parar (`ItemDestination::Bag`, `Pc` ou `None`): primeiro na mochila, e só se não couber, no PC. Se não couber em lugar nenhum, o item **fica no mapa**.

Já os **Pokémon** vão para a equipe (máximo `maxPartySize`) e depois para os boxes do PC. `center().boxContents(player, box)` dá uma visão pronta para desenhar; `center().currentBox`, `selectBox` e `openStorage` controlam qual box está aberto. Abrir o PC (`pc_opened`) escolhe o box com lugar livre.

### `GameState`: a partida inteira

`GameState` é a **coisa que se salva e se carrega**. É um contêiner que reúne tudo o que define “esta partida, agora”:

| Contém | Como usar | Notas |
|---|---|---|
| o **jogador** | `state.player()` | equipe, mochila, PC, dinheiro, insígnias, flags, posição, Pokédex... |
| o **tempo jogado** | `state.playTimeSeconds()` | segundos reais; `clock().advance` cuida de aumentá-lo |
| a **hora do mundo** | `state.gameSeconds()` | segundos de jogo desde o início; daí saem dia, hora, minuto e período |
| as **suas configurações** | `state.setSetting`, `state.setting`, `state.clearSetting` | um pequeno dicionário texto → texto, salvo junto com o resto |

Por que existe, se já há `Player`? Porque o jogador **não basta** para descrever uma partida: o tempo jogado e a hora do mundo não pertencem ao personagem, mas ao mundo, e as configurações (velocidade do texto, dificuldade, idioma) não pertencem nem a um nem ao outro. Manter tudo em um só objeto significa que **salvar é uma linha** e que você não pode esquecer um pedaço.

Como se cria:

```cpp
pokelib::GameState state = game->newGame("player", "Red");
```

`newGame` cria um `Player`, executa o evento `new_game` (que lhe dá equipe, mochila, dinheiro e posição inicial a partir de `config/newgame.json`) e o embrulha em um `GameState`. Não o construa à mão, a menos que esteja escrevendo um teste.

Quem o usa, e quem não usa:

| Se você chama... | Precisa de... |
|---|---|
| `exploration().step`, `confirm` | `GameState&` (porque às vezes o relógio avança e os passos contam) |
| `clock().advance`, `skipMinutes`, `setTime`, `day`, `hour`, `period` | `GameState&` |
| `saveService().saveGame`, `loadState`, `serialize`, `deserializeState` | `GameState` |
| `shops()`, `center()`, `quests()`, `battleEngine()`, `evolutions()`... | só `Player&`: você o obtém com `state.player()` |

A regra prática: **se uma função precisa do tempo do mundo ou salvar, ela quer `GameState`; senão, quer `Player`.**

O relógio funciona assim: você chama `clock().advance(state, segundosReais)` a cada quadro ou a cada passo. Isso aumenta o tempo jogado e faz a hora do mundo correr (tão rápido quanto diz `gameSecondsPerSecond` em `world.json`). Quando o período do dia muda (amanhecer, dia, entardecer, noite), dispara o evento `time_of_day_changed`.

```cpp
game->clock().advance(state, 1);   // passou um segundo
std::cout << game->clock().hour(state) << ':' << game->clock().minute(state) << '\n';
std::cout << game->clock().period(state).id << '\n';   // "dawn", "day", "evening", "night"
state.setSetting("velocidade_texto", "alta");          // dado seu, é salvo sozinho
```

As configurações são **só texto**: se você precisar de um número, converta você mesmo. A chave não pode ser vazia.

### Um modelo não executa eventos

Vale repetir porque é fonte de confusão: os métodos dos modelos (`addMoney`, `receivePokemon`, `evolveTo`, `setFlag`...) fazem **apenas** o que o nome diz. Nenhum evento, nenhuma verificação de regras. Para ter também as regras, passe pelos serviços. Exemplo:

| Se você fizer direto | Acontece | Se passar pelo serviço | Acontece a mais |
|---|---|---|---|
| `player.receivePokemon(p)` | o Pokémon está na equipe | `gifts().give(player, pokemon)` | evento `pokemon_received`, Pokédex |
| `pokemon.evolveTo("charmeleon")` | muda de espécie | `evolutions().evolve(player, i)` | evento `evolution`, Pokédex |
| `player.setFlag("x")` | a flag existe | `story().set(player, "x")` | evento `story_flag_set` |

## 5. Os eventos: onde vivem as regras

Um **evento** é uma classe com um id e um método `run`. Por exemplo a derrota, a vitória, comprar, curar-se, entrar em um mapa.

```cpp
class IGameEvent {
public:
    virtual std::string id() const = 0;
    virtual void run(EventContext& context) = 0;
};
```

`EventContext` dá tudo o que é preciso: `game` (o contexto, para chamar os serviços), `player`, e três informações sobre *o que* aconteceu:

| Campo | O que contém | Exemplo |
|---|---|---|
| `subject` | o protagonista do evento, como texto | o id do item comprado, do mapa, da espécie |
| `index` | uma posição, em geral na equipe (`kNoPartyIndex` se não for necessário) | qual Pokémon subiu de nível |
| `amount` | um número | quantos itens, o nível de obediência, o espaço do PC |

A biblioteca registra **46 eventos padrão**, todos classes C++ em `include/pokelib/events/` (as pastas `src/events/` contêm os corpos). Eles se dividem em dois grupos:

- **com uma regra padrão** (31): fazem o que um jogo Pokémon faria. `shop_bought` cobra e entrega; `defeat` tira dinheiro, cura e leva você ao Centro; `item_found` coloca o item na mochila ou, se estiver cheia, no PC; `badge_earned` aumenta o nível de obediência; `pc_opened` abre o box que tem lugar.
- **vazios** (15): existem para serem preenchidos por você. `talk`, `shiny_found`, `map_exit`, `game_saved`... não há uma “regra padrão” de Pokémon para eles, portanto por padrão **não fazem nada**, mas estão registrados e podem ser observados.

Um evento padrão **não mexe nos modelos diretamente: chama as ações do serviço**. Por exemplo, `ShopBoughtEvent` é uma linha: `shops().settlePurchase(...)`. É isso que permite escrever um evento seu que *acrescenta* algo mantendo a regra básica, ou que *substitui* tudo.

Veja o capítulo [2. Eventos](02-events.md) para exemplos completos de substituição.

### Os status são serviços, não eventos

Veneno, queimadura, sono e os outros têm um comportamento que **precisa responder a perguntas** durante o turno: “ele pode se mover?”, “quanta velocidade tem?”, “quantos HP perde no fim do turno?”. Um evento não retorna nada, então aqui a regra fica em uma classe `IStatusEffect` registrada por id, obtida com `game->statusEffects()`. As seis padrão (`BurnStatusEffect`, `FreezeStatusEffect`, `ParalysisStatusEffect`, `PoisonStatusEffect`, `BadPoisonStatusEffect`, `SleepStatusEffect`) ficam em `include/pokelib/status/` e você pode substituí-las com `replace` ou adicionar novas. Os números (frações de dano, probabilidades, durações) continuam no JSON. Os eventos `status_applied` e `status_cured` servem só para **observar**. O capítulo [Batalhas](06-battles.md#os-status) explica como escrever o seu.

## 6. Observar: como o seu jogo percebe tudo

O seu jogo precisa reagir: trocar de música se você entra em uma caverna, mostrar uma mensagem quando ganha uma insígnia, tocar um som quando um Pokémon sobe de nível. Você não precisa substituir os eventos para isso: **você se inscreve**.

```cpp
const int inscricao = game->events().addObserver(
    [&](const pokelib::EventNotice& aviso, const pokelib::Player& jogador) {
        if (aviso.id == "map_enter")
            trocarMusica(aviso.subject);
        if (aviso.id == "badge_earned")
            mostrarInsignia(aviso.subject);
        if (aviso.id == "level_up")
            som("nivel");
    });

game->events().removeObserver(inscricao);
```

`EventNotice` tem `id`, `subject`, `index` e `amount`: os mesmos dados do evento. A sua função é chamada **depois** que o evento executou a lógica dele, então os modelos já estão atualizados.

Três coisas para saber:

1. Vale para **todos** os eventos, inclusive os 15 vazios. É por isso que eles existem: não fazem nada, mas avisam você.
2. Um observador **não muda** o resultado: apenas olha. Se você quer mudar o que acontece, substitua o evento.
3. A função roda **na thread que disparou o evento**. Se você usa `battleSessions()`, a batalha roda em uma thread própria e os eventos da batalha (`level_up`, `pokemon_fainted`, `victory`...) chegam de lá. Em um jogo por quadros, portanto, **não desenhe dentro do observador**: coloque a mensagem em uma fila e esvazie-a no ciclo principal.

## 7. Como um passo vira um jogo

Vamos juntar as peças com um exemplo concreto: o jogador aperta a seta para cima e chega a um tile de grama alta.

```mermaid
sequenceDiagram
    participant G as O seu jogo
    participant E as exploration()
    participant W as world()
    participant V as events()
    participant B as breeding()
    G->>E: step(state, Up)
    E->>W: move(player, Up)
    W-->>E: o jogador se moveu
    E->>V: run "step_taken"
    V->>B: creche e ovos avançam
    E->>E: verifica os treinadores que veem você
    E->>E: sorteia os encontros selvagens
    E-->>G: StepResult { wild: [...] }
    G->>G: inicia a batalha
```

Quem faz o quê:

- **`exploration().step`** é um *coordenador*: não tem regras próprias, encadeia movimento, eventos, treinadores e encontros.
- **`world().move`** é um serviço: sabe se o tile é caminhável (e diz `NeedsMove` se for preciso Surf), mas não avisa ninguém.
- **`step_taken`** é um evento: contém a regra “cada passo faz avançar creche e ovos” e a executa chamando `breeding()`.
- **O seu jogo** decide o que fazer com o resultado: desenhar, iniciar a batalha, mostrar uma mensagem.

O mesmo esquema vale para tudo o que acontece. Quando procurar onde fica uma regra, pergunte-se: *é uma verificação (serviço), uma ação (serviço) ou uma decisão sobre quando fazê-la (evento)?*

## 8. As batalhas: em blocos ou por quadros

Uma batalha tem dois modos de ser conduzida:

| Modo | Como | Quando |
|---|---|---|
| **em blocos** | `battleEngine().run(batalha, controller)`: retorna quando a batalha acaba | jogos de texto, testes, ferramentas de linha de comando |
| **por quadros** | `battleSessions().trainer(...)` ou `.wild(...)`: a batalha roda em uma thread interna e você a escuta | jogos com gráficos que não podem travar |

Nos dois casos quem escolhe os golpes é um `IBattleController`: pode ser uma IA (`createAiController`), uma classe sua que lê os menus, um controller falso nos testes. No fim da batalha, o resultado (`BattleOutcome`) passa por `defeat().resolve` se você perdeu, e os eventos `victory`, `wild_victory`, `caught`, `fled` distribuem prêmios, evoluções e insígnias. Detalhes no capítulo [6. Batalhas](06-battles.md).

## 9. Os dados por baixo do capô

Para completar, eis o que acontece com os arquivos JSON:

1. a cada build, o CMake lê todos os `data/**/*.json` e os **embute no executável**: não é preciso distribuir pastas;
2. `data/` é a **base**: espécies, golpes, habilidades, itens, tipos, regras e textos. Não contém conteúdo de jogo (mapas, lojas, missões, treinadores, iniciais), exceto um mapa vazio `start` que o carregamento exige; esses você acrescenta na pasta de override. Um mundo completo para tomar como exemplo está em `tests/data/`;
3. em tempo de execução, se você indicou uma pasta de override, a biblioteca olha primeiro lá e depois nos dados embutidos. Você pode, portanto, **substituir um único arquivo** (uma espécie, um mapa) e herdar todo o resto;
4. `IDataRepository` lê, **valida** e transforma os JSONs em objetos tipados.

A validação é rigorosa de propósito. Toda referência precisa existir (uma espécie que cita um golpe, um mapa que cita um treinador, uma loja que vende um item), todo número precisa estar nos limites. Um erro sempre diz **o arquivo e o campo**. Um exemplo do guia de conteúdo: uma espécie só pode ter `"machines": ["thunderbolt"]` se existir uma TM ou HM que ensine `thunderbolt`.

Os textos não ficam nos JSONs de conteúdo: cada nome ou diálogo é uma **chave** (`species.name.charmander`) traduzida com `localization()` conforme o idioma. Assim, um idioma novo é um arquivo a mais, não uma alteração no código.

## 10. Erros e regras de ouro

| Situação | O que acontece |
|---|---|
| um arquivo de dados está errado | `DataError` na criação do contexto, com arquivo e campo |
| um salvamento está errado ou adulterado | `SaveError`, e **nada é carregado pela metade** |
| você passa um argumento impossível a um modelo (`level` -1, índice fora da equipe) | `std::invalid_argument` ou `std::out_of_range` |
| um serviço não pode fazer a ação (dinheiro insuficiente, equipe cheia) | o método retorna um resultado (`TradeResult`, `false`...) que diz por quê, **sem exceção**: é uma situação normal de jogo |

As regras de ouro:

1. **Passe pelos serviços**, não pelos modelos, quando quiser que as regras valham.
2. **Mude as regras com os eventos**, sem tentar substituir os serviços.
3. **O seu contexto vive mais que tudo o que ele criou.**
4. **Só uma thread mexe na partida por vez.** A biblioteca não foi pensada para ser chamada por várias threads juntas; a única exceção é a batalha de `battleSessions()`, que roda em uma thread própria, mas diz quando você pode ler os resultados.
5. **Nada de texto no código**: todo texto passa por `localization()`.
6. **Você sabe onde procurar**: “o que acontece quando X” → capítulo [Eventos](02-events.md); “como é feito Y” → [referência](../reference/00-index.md); “como crio conteúdo” → [O seu conteúdo](09-your-content.md).

A seguir: [1. Primeiros passos](01-first-steps.md)
