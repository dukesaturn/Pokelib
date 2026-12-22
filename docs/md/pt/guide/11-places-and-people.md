# 11. Pessoas, lugares e história

[Italiano](../../it/guide/11-places-and-people.md) · [English](../../en/guide/11-places-and-people.md) · [Français](../../fr/guide/11-places-and-people.md) · [Español](../../es/guide/11-places-and-people.md) · [Deutsch](../../de/guide/11-places-and-people.md) · [日本語](../../ja/guide/11-places-and-people.md) · [简体中文](../../zh/guide/11-places-and-people.md)

Aqui o mapa ganha vida. Tudo se prende a mapas e prédios; o seu jogo mostra os menus.

## Em resumo

| Quero... | Uso |
|---|---|
| comprar | `shops().buy(player, "potion", 3)` |
| curar | `center().heal(player)` |
| saber quem viu você | `trainerEncounters().spotter(player)` |
| registrar um fato | `story().set(player, "has_starter")` |
| gerenciar as missões | `quests().advance(player)` |
| conversar e recolher | `interactions().interact(player)` |

- **Eventos que disparam:** `shop_bought`, `center_healed`, `pc_deposit`, `trainer_challenged`, `victory`, `badge_earned`, `quest_started`, `quest_completed`, `story_flag_set`
- **Você pode mudar:** as regras com os [eventos](02-events.md); mercadoria, treinadores e missões nos dados
- **Todos os detalhes:** [história e lugares](../reference/05-story-places.md)

## Lojas

Um prédio indica a sua loja (`"shop": "marlow_mart"`), e a loja diz o que vende:

```json
{
  "id": "marlow_mart",
  "nameKey": "shop.name.marlow_mart",
  "stock": [
    { "item": "potion" },
    { "item": "ether", "price": 1500 }
  ]
}
```

```cpp
auto& shops = game->shops();
if (auto loja = shops.shopHere(player)) {
    for (const auto& entrada : loja->get().stock) {
        /* entrada.itemId, entrada.price */
    }
    const pokelib::TradeResult resultado = shops.buy(player, "potion", 3);
    shops.sell(player, "potion", 1);
}
```

`buy` e `sell` respondem `Ok` ou o motivo da recusa: `NotHere`, `NotInStock`, `NotEnoughMoney`, `BagFull`, `NotSellable`, `NotInBag`, `InvalidQuantity`. `canBuy`, `canSell` e `sellPrice` servem ao menu. Vende-se por `sellPercent` do preço (50%).

## Centro Pokémon e PC

Um prédio oferece serviços: `"services": ["heal", "pc"]`.

```cpp
auto& center = game->center();
if (center.canHeal(player))
    center.heal(player);
if (center.canUsePc(player)) {
    center.deposit(player, 1);       // da equipe para o PC
    center.withdraw(player, 0, 0);   // box, espaço
}
```

Quem se cura aqui vai lembrar deste Centro em caso de derrota.

### Abrir o PC e folhear os boxes

Para o menu do PC não é preciso mexer no modelo: o serviço já tem as operações.

```cpp
center.openPc(player);   // evento pc_opened: escolhe o box com lugar
const std::size_t box = center.currentBox(player);   // qual box está aberto
for (const pokelib::PcSlotView& espaco : center.boxContents(player, box))
    std::cout << espaco.slot << ": " << espaco.nickname << " (" << espaco.speciesId
              << ") Lv." << espaco.level << '\n';
center.selectBox(player, 2);       // troca de box (std::out_of_range se não existir)
center.withdraw(player, box, 0);   // retira o espaço 0
```

`openPc` escolhe o box atual se houver lugar, senão o primeiro depois dele que tenha (em círculo, voltando ao início). Se você quiser outro critério, substitua o evento `pc_opened`.

### Os itens no PC

Quando você pega um item e a mochila está cheia, ele não se perde: vai para o **depósito de itens do PC** (`player.pcItems()`, um `Bag` que é salvo com a partida).

```cpp
switch (center.receiveItem(player, "potion", 3)) {
    case pokelib::ItemDestination::Bag:
        break;   // na mochila
    case pokelib::ItemDestination::Pc:
        break;   // mochila cheia: no PC
    case pokelib::ItemDestination::None:
        break;   // não cabe em lugar nenhum
}

if (player.pcItems().count("potion") > 0) {
    /* mostre no menu do PC */
}
```

Para trazer um item de volta à mochila, use os métodos de `Bag` (`pcItems().remove`, `bag().add`).

## Flags de história

Uma flag é um “aconteceu sim/não” salvo com a partida. Primeiro declare-as em `flags` de `world.json`, depois:

```cpp
game->story().set(player, "has_starter");
game->story().has(player, "has_starter");
game->story().clear(player, "has_starter");
```

A força delas está nos dados: `requires` fecha portas, saídas, treinadores, eventos e missões enquanto as condições não valem. `!` quer dizer “ainda não”.

```json
{
  "building": "marlow_hall",
  "x": 22,
  "y": 3,
  "requires": ["beat_flint"]
}
{
  "x": 0,
  "y": 15,
  "toMap": "route_1",
  "toX": 46,
  "toY": 8,
  "requires": ["has_starter", "!met_rival"]
}
```

A biblioteca cria algumas sozinha, utilizáveis em qualquer `requires`: `defeated:<treinador>`, `event:<evento>`, `descriptive:<cena>`.

## Pessoas e itens no chão

Em um arquivo de mapa:

```json
"talkers": [
  {
    "id": "hiker",
    "text": "talk.route_1.hiker",
    "x": 4,
    "y": 8,
    "setsFlags": []
  }
],
"pickups": [
  {
    "id": "potion_1",
    "item": "potion",
    "quantity": 1,
    "x": 2,
    "y": 2
  }
]
```

Quando o jogador aperta “ação”:

```cpp
const auto achado = game->interactions().interact(player);

switch (achado.kind) {
    case pokelib::InteractionKind::Talk:
        game->localization().text(achado.textKey);
        break;
    case pokelib::InteractionKind::Pickup:
        break;   // já está na mochila
    case pokelib::InteractionKind::PickupToPc:
        break;   // mochila cheia: foi para o PC
    case pokelib::InteractionKind::PickupBagFull:
        break;   // mochila cheia, fica lá
    case pokelib::InteractionKind::Event:
        game->events().run(player, achado.eventId);
        break;
    case pokelib::InteractionKind::Nothing:
        break;
}
```

## Treinadores no mapa

```json
"trainers": [
  {
    "trainer": "leader_flint",
    "x": 8,
    "y": 3,
    "facing": "down",
    "sight": 6,
    "setsFlags": ["beat_flint"],
    "badge": "boulder"
  }
]
```

O treinador olha à sua frente até `sight` casas; paredes e outros obstáculos tapam a visão.

```cpp
auto& desafios = game->trainerEncounters();
if (auto id = desafios.spotter(player)) {   // alguém viu você
    const auto resultado = desafios.challenge(player, *id, controller, observer);
    game->defeat().resolve(player, resultado);
}
```

Se você vencer, `challenge` registra a vitória, define as flags e entrega a insígnia: o ginásio está feito. A insígnia dispara `badge_earned`, que também aumenta o **nível de obediência** do jogador: o valor é `"obedienceLevel"` no JSON do líder de ginásio (por exemplo, 20 para Flint). Para desafiar alguém conversando, use `canChallenge(player, id)`. Nos jogos por quadros use [`battleSessions().trainer`](06-battles.md#batalhas-em-um-jogo-por-quadros).

### Ginásios e Liga Pokémon

O mundo de teste em `tests/data/` (não `data/`, que não tem conteúdo de jogo) tem um circuito completo, todo em JSON que você pode copiar e mudar:

| Onde | O quê |
|---|---|
| Marlow | Flint (pedra, `boulder`) e Vera (psíquico, `mind`) |
| Cidade do Porto | Marina (água, `cascade`) e Volt (elétrico, `spark`) |
| Cinderburgo | Brace (fogo, `flame`) e Veleno (veneno, `toxin`) |
| Verdalia | Flora (grama, `leaf`) e Raffica (voador, `feather`), e a **Liga Pokémon** |

Um ginásio é um prédio com um mapa interno e o seu líder posicionado com `setsFlags` (`beat_<nome>`) e `badge`, como o Flint acima. Os nomes das insígnias são textos sob `badge.<id>`.

A Liga é um prédio que exige as oito flags `beat_*` (`requires` no seu posicionamento em `verdant`). Lá dentro, `league_inside` é uma sala alta formada por cinco câmaras: quatro membros da Elite dos Quatro (`elite_nyx`, `elite_brann`, `elite_selene`, `elite_ignis`) e o campeão `champion_aurelio`. Cada câmara é fechada por `exits` que exigem a flag do treinador que está dentro, então não dá para evitar um confronto:

```json
"exits": [
  {
    "x": 8,
    "y": 20,
    "toMap": "league_inside",
    "toX": 8,
    "toY": 19,
    "requires": ["beat_nyx"]
  }
]
```

Vencer o campeão define `league_champion` e abre a última sala, onde um evento de passo executa `hall_of_fame` (a insígnia `champion`, 20000 moedas, a flag `hall_of_fame`). Substitua esse evento para fazer a sua cerimônia.

## Eventos

Um evento é “algo que acontece”. Ele é colocado no mapa:

```json
"events": [
  {
    "event": "choose_starter",
    "x": 5,
    "y": 6,
    "trigger": "step",
    "requires": ["!has_starter"]
  },
  {
    "event": "notice_board",
    "x": 9,
    "y": 2,
    "trigger": "interact",
    "once": false
  }
]
```

`step` dispara ao andar por cima, `interact` ao apertar ação de frente. `once` (normalmente verdadeiro) faz acontecer uma única vez.

### Escrever um evento

Um evento é uma pequena classe: um id e um `run`.

```cpp
class EscolherInicial final : public pokelib::IGameEvent {
public:
    std::string id() const override {
        return "choose_starter";
    }

    void run(pokelib::EventContext& c) override {
        c.player.receivePokemon(c.game.pokemonFactory().create("charmander", 5));
        c.game.story().set(c.player, "has_starter");
    }
};

game->events().add(std::make_unique<EscolherInicial>());   // uma vez, na inicialização
```

Dentro de `run` você tem o jogo inteiro (`c.game`) e o jogador (`c.player`). Como os eventos são escritos, substituídos e combinados está explicado no [capítulo 2](02-events.md).

```cpp
auto& eventos = game->events();
if (auto id = eventos.onStep(player))
    eventos.run(player, *id);
if (auto id = eventos.onInteract(player))
    eventos.run(player, *id);
for (const std::string& id : eventos.missing()) {
    /* o mapa o usa mas você não o escreveu */
}
```

A frase a mostrar é a chave `event.<id>`, que você obtém com `eventos.textKey(id)`.

### Os eventos já prontos

Além dos seus, há os 46 padrão, para vitórias, compras, curas, passos e mais: a lista está no [capítulo 2](02-events.md#quais-momentos-existem).

## Missões

```json
{
  "id": "first_steps",
  "nameKey": "quest.name.first_steps",
  "objectives": [
    {
      "id": "get_starter",
      "requires": ["has_starter"]
    },
    {
      "id": "beat_flint",
      "requires": ["beat_flint"]
    }
  ],
  "rewards": {
    "money": 500,
    "items": [
      { "item": "potion", "quantity": 3 }
    ]
  }
}
```

As metas são flags: você não precisa atualizar nada à mão. Um `requires` na missão decide quando ela está disponível.

```cpp
auto& quests = game->quests();
quests.start(player, "first_steps");
for (const auto& t : quests.objectives(player, "first_steps")) {
    /* t.textKey, t.done */
}
if (quests.status(player, "first_steps") == pokelib::QuestStatus::Completable)
    quests.complete(player, "first_steps");   // entrega os prêmios
```

`available`, `active` e `completed` preenchem o diário. `advance(player)` inicia e completa sozinha tudo o que puder, e diz o que aconteceu.

## Cenas que param o mundo

Para a introdução, o Hall da Fama, um vídeo: um `IDescriptiveEvent`. Enquanto ele está ativo, o jogador não se move, e **você decide quando rodar o código** (depois de um fade, por exemplo).

```cpp
class Introducao final : public pokelib::IDescriptiveEvent {
public:
    std::string id() const override {
        return "intro";
    }

    // a continuação
    void prepare(pokelib::DescriptiveContext& c) override {
        c.events.then("primeiro_presente");
    }

    void run(pokelib::DescriptiveContext&) override { /* a sua cena */ }
};

auto& cenas = game->descriptiveEvents();
cenas.add(std::make_unique<Introducao>());
cenas.start(player, "intro");   // prepare(): mundo parado
cenas.execute(player);          // run() e finish()
if (cenas.hasNext())
    cenas.startNext(player);
```

O evento enfileirado (`primeiro_presente`) também precisa ser adicionado com `add`. `frozen()` diz se é preciso bloquear os controles, `hasRun` se a cena já aconteceu, `cancel()` cancela tudo.

Exemplos: `shop_service_example`, `center_service_example`, `story_service_example`, `interaction_example`, `trainer_encounter_example`, `event_service_example`, `quest_example`, `descriptive_event_example`.

A seguir: [12. O ciclo do jogo](12-game-loop.md)
