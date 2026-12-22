# 2. Eventos: as regras do jogo

[Italiano](../../it/guide/02-events.md) · [English](../../en/guide/02-events.md) · [Français](../../fr/guide/02-events.md) · [Español](../../es/guide/02-events.md) · [Deutsch](../../de/guide/02-events.md) · [日本語](../../ja/guide/02-events.md) · [简体中文](../../zh/guide/02-events.md) · [Referência dos eventos](../reference/07-events.md)

Um evento é uma pequena classe que diz **o que acontece em um certo momento**: quando você vence, quando compra, quando entra em um mapa. A biblioteca registra 46 já prontos. Você pode substituí-los, estendê-los ou somar os seus.

É o principal modo de deixar o jogo com a sua cara sem mexer na biblioteca.

## Como funciona

```mermaid
flowchart LR
    tu["O seu jogo: shops().buy"] --> servizio["O serviço verifica se pode"]
    servizio --> evento["Evento shop_bought"]
    evento --> effetto["Dinheiro e itens se movem"]
```

O serviço verifica. O evento age. Se você muda o evento, muda a regra.

## O seu primeiro evento

Três passos: escreva a classe, registre-a na inicialização, deixe que dispare.

```cpp
#include "pokelib/events/StandardEvents.hpp"

class DerrotaSuave final : public pokelib::IGameEvent {
public:
    std::string id() const override {
        return pokelib::DefeatEvent::kId;
    }

    void run(pokelib::EventContext& c) override {
        c.player.healAll();
    }
};
```

```cpp
game->events().replace(std::make_unique<DerrotaSuave>());
```

A partir de agora, perder não custa dinheiro e não muda você de lugar.

| Método | Quando usar |
|---|---|
| `replace` | para um id que já existe (todos os padrão) |
| `add` | para um id novo, seu. Erro se já existir |
| `run(player, id, assunto)` | para disparar à mão. Erro se o id não existir |

Registre os seus eventos **logo depois de `createGameContext`**, antes de `newGame` e de carregar uma partida.

## O que chega em `run`

| Campo | O que é |
|---|---|
| `c.game` | todos os serviços |
| `c.player` | o jogador |
| `c.subject` | do que se trata: espécie, item, mapa, treinador |
| `c.index` | a posição na equipe, quando necessário |
| `c.amount` | uma quantidade, por exemplo quantos você comprou |

## Acrescentar sem perder a regra básica

`replace` joga fora a regra padrão. Para mantê-la, chame-a a partir do seu evento:

```cpp
class MusicaDeMapa final : public pokelib::IGameEvent {
public:
    std::string id() const override {
        return pokelib::MapEnterEvent::kId;
    }

    void run(pokelib::EventContext& c) override {
        base_.run(c);
        std::cout << "música de " << c.subject << '\n';
    }

private:
    pokelib::MapEnterEvent base_;
};
```

```cpp
game->events().replace(std::make_unique<MusicaDeMapa>());
```

Cada id tem **um único evento**. Se você quer duas reações, coloque-as na mesma classe.

## Dar ao seu evento o que ele precisa

O seu evento é um objeto seu: passe no construtor o seu sistema de áudio, os menus, o que quiser.

```cpp
struct Sons {
    void tocar(const std::string& nome) {
        std::cout << "som " << nome << '\n';
    }
};

class FanfarraInsignia final : public pokelib::IGameEvent {
public:
    explicit FanfarraInsignia(Sons& sons) : sons_(sons) {}

    std::string id() const override {
        return pokelib::BadgeEarnedEvent::kId;
    }

    void run(pokelib::EventContext& c) override {
        base_.run(c);
        sons_.tocar("insignia_" + c.subject);
    }

private:
    Sons& sons_;
    pokelib::BadgeEarnedEvent base_;
};
```

```cpp
Sons sons;
game->events().replace(std::make_unique<FanfarraInsignia>(sons));
```

`sons` precisa viver tanto quanto `game`.

## Quais momentos existem

O id `shop_bought` corresponde à classe `pokelib::ShopBoughtEvent`, com a constante `kId`. Vale para todos.

### Os que contêm uma regra

Se você os substituir, **é você quem precisa fazer aquela coisa**.

| Id | Dispara quando | Regra padrão |
|---|---|---|
| `new_game` | `newGame` | equipamento inicial de `newgame.json` |
| `defeat` | `defeat().resolve` | tira dinheiro, cura, leva você de volta |
| `victory` | você vence um treinador | evoluções, flag, insígnia |
| `wild_victory`, `caught`, `fled` | termina uma batalha selvagem | evoluções |
| `level_up` | sobe um nível | amizade a mais |
| `pokemon_fainted` | um dos seus é nocauteado | amizade -1 |
| `evolution` | uma evolução | Pokédex |
| `step_taken` | um passo | creche e ovos |
| `egg_hatched` | um ovo choca | Pokédex, amizade 120 |
| `shop_bought`, `shop_sold` | `shops().buy`, `sell` | dinheiro e itens se movem |
| `center_healed` | `center().heal` | cura e lembra o Centro |
| `pc_deposit`, `pc_withdraw` | `center().deposit`, `withdraw` | move o Pokémon |
| `quest_started`, `quest_completed` | `quests()` | inicia, premia e encerra |
| `pokemon_received`, `trade_completed` | presentes e trocas | Pokédex |
| `starter_chosen` | `gifts().chooseStarter` | flag `has_starter` |
| `map_enter` | você chega a um mapa | mapa visitado, útil para o Voo |
| `building_enter`, `building_exit`, `fly_to` | prédios e Voo | vira o jogador; `fly_to` também o leva até o destino |
| `game_loaded` | você carrega uma partida | se o mapa não existir mais, você volta ao início |
| `item_found` | você pega um item do chão | guarda na mochila ou, se estiver cheia, no PC |
| `badge_earned` | insígnia nova | aumenta a obediência (o nível vem do líder de ginásio) |
| `pc_opened` | `center().openPc` | abre o PC no box que tem espaço |
| `heal_party`, `hall_of_fame` | você os coloca em um mapa | cura; prêmios da Liga |

### Os prontos para preencher

Por padrão não fazem nada. São os lugares para textos, sons, cenas e objetivos, e podem ser [observados](#observar-os-eventos-a-partir-do-jogo).

| Id | Dispara quando |
|---|---|
| `map_exit` | você sai de um mapa |
| `talk` | você fala com alguém |
| `status_applied`, `status_cured` | um Pokémon seu ganha ou perde um status em batalha (`subject` é o id do status) |
| `shiny_found` | aparece um shiny |
| `trainer_challenged` | começa um desafio |
| `game_won` | Liga vencida |
| `level_cap_reached`, `move_learn_requested` | nível máximo, golpe em espera |
| `friendship_changed`, `item_used` | amizade, item usado |
| `field_move_used` | Surf e semelhantes |
| `time_of_day_changed` | muda o período do dia |
| `story_flag_set`, `game_saved` | flag nova, salvamento |

## Observar os eventos a partir do jogo

Os eventos vazios também podem ser observados: o jogo se inscreve e recebe uma notificação **depois** de cada evento, qualquer que seja, com id, `subject`, `index` e `amount`.

```cpp
const int handle = game->events().addObserver(
    [](const pokelib::EventNotice& notice, const pokelib::Player& player) {
        if (notice.id == "badge_earned")
            mostrarInsignia(notice.subject);
        if (notice.id == "map_enter")
            trocarMusica(notice.subject);
    });
```

`removeObserver(handle)` a remove. A função roda na thread que disparou o evento: com `battleSessions()`, os eventos da batalha partem da thread da batalha, então enfileire as mensagens em vez de desenhar ali.

## Por que o meu evento não dispara?

Os eventos partem dos **serviços**. Chamando os modelos ou os níveis baixos, você os pula.

| Se você chama | Não dispara | Chame em vez disso |
|---|---|---|
| `pokemon.evolveTo` | `evolution` | `evolutions().evolve` |
| `pokemon.changeFriendship` | `friendship_changed` | `friendship().change` |
| `player.receivePokemon` | `pokemon_received` | `gifts().give` |
| `player.depositToPc` | `pc_deposit` | `center().deposit` |
| `player.setFlag` | `story_flag_set` | `story().set` |
| `world().move` | `step_taken`, `map_enter` | `exploration().step` |
| `itemService().useFromBag` | `item_used` | `itemService().useOnParty` |
| `battleEngine().run` contra selvagens | `wild_victory`, `caught`, `fled` | acrescente `exploration().finishWild` |
| `saveService().save` | `game_saved` | `saveService().saveGame` |

Com `battleSessions()` a batalha roda em outra thread, e o mesmo vale para os eventos disparados durante a batalha.

## Eventos no mapa

São eventos com um id seu, escrito no arquivo do mapa: uma placa, um encontro de história, o inicial. Veja [Pessoas, lugares e história](11-places-and-people.md#eventos).

## Os outros dois “eventos”

| Nome | O que é | Onde |
|---|---|---|
| `BattleEvent` | uma mensagem da batalha (“usou Brasa”) a mostrar | [Batalhas](06-battles.md#mostrar-os-eventos) |
| `IDescriptiveEvent` | uma cena com o mundo parado (introdução, cerimônia) | [Cenas](11-places-and-people.md#cenas-que-param-o-mundo) |

## Mudar o resto

Os eventos cobrem as regras. Para todo o resto:

| Quero mudar | Como |
|---|---|
| números, espécies, mapas, textos | os [dados JSON](09-your-content.md) |
| as escolhas em batalha | o seu `IBattleController` |
| a IA adversária | `battleAis().add`, [aqui](06-battles.md#o-adversário-a-ia) |
| quando uma ação é permitida | uma classe sua [que envolve o serviço](../reference/00-index.md#o-envoltório) |

Os serviços não podem ser substituídos dentro da biblioteca: `createGameContext` os cria por conta própria.

A seguir: [3. Pokémon](03-pokemon.md)
