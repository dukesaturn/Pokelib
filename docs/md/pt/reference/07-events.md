# 7. Eventos

[← Referência](00-index.md)

Há três famílias, diferentes entre si.

| Família | O que é | Você a escreve para |
|---|---|---|
| `IGameEvent` | uma regra que dispara em um momento | mudar o que acontece |
| `BattleEvent` | uma mensagem da batalha | mostrar a batalha |
| `IDescriptiveEvent` | uma cena com o mundo parado | contar uma história |

**Nesta página**

| Item | Para que serve |
|---|---|
| [IGameEvent](#igameevent) | A regra de uma ação (você pode substituí-la) |
| [Eventos de batalha](#eventos-de-batalha) | Quem os recebe é `IBattleObserver` |
| [Cenas](#cenas) | Veja [IDescriptiveEventService](05-story-places.md#idescriptiveeventservice-descriptiveevents) |

## IGameEvent

Tem dois métodos: `id()` e `run(context)`. `EventContext` leva `game`, `player`, `subject`, `index` (posição na equipe, ou `kNoPartyIndex`) e `amount` (uma quantidade).

Depois de cada execução, o jogador recebe a flag `event:<id>`.

### Eventos padrão

Já estão **todos registrados** quando você cria o contexto. São alterados com `replace`; `add` serve só para os seus ids.

Substituir um evento significa substituir a regra dele. Se você reescrever `shop_bought` e não tirar o dinheiro, a compra não custa nada e não entrega nada.

A classe de cada evento tem o nome do id (`shop_bought` é `ShopBoughtEvent`) e a constante `kId`. Todas são incluídas com `pokelib/events/StandardEvents.hpp`.

#### Partida e batalha

| Id | Quando | `subject` | O que faz por padrão |
|---|---|---|---|
| `new_game` | `newGame` | | equipe, mochila, dinheiro, flags e posição de `newgame.json` |
| `defeat` | `defeat().resolve` | | tira dinheiro, cura, move |
| `victory` | treinador vencido | id do treinador | evoluções, flag, insígnia |
| `wild_victory`, `caught`, `fled` | fim de batalha selvagem | espécie | evoluções |
| `trainer_challenged` | início de desafio | id do treinador | nada |
| `level_up` | subida de nível (`index`) | espécie | amizade |
| `level_cap_reached` | nível máximo (`index`) | espécie | nada |
| `move_learn_requested` | golpe em espera na batalha | espécie | nada |
| `pokemon_fainted` | um Pokémon seu é nocauteado (`index`) | espécie | amizade -1 |
| `evolution` | depois de uma evolução | nova espécie | registra na Pokédex |
| `status_applied` | um Pokémon seu ganha um status em batalha (`index`) | id do status | nada |
| `status_cured` | um Pokémon seu se cura de um status em batalha (`index`) | id do status | nada |
| `badge_earned` | insígnia nova (`amount` = nível) | id da insígnia | **aumenta a obediência** |

`wild_victory`, `caught` e `fled` disparam com `battleSessions().wild` ou com `exploration().finishWild`.

#### Mundo

| Id | Quando | `subject` | O que faz por padrão |
|---|---|---|---|
| `step_taken` | cada passo | id do mapa | creche e ovos |
| `map_enter` | troca de mapa | id do mapa | marca o mapa como visitado |
| `map_exit` | troca de mapa | id do mapa | nada |
| `building_enter`, `building_exit` | prédio | id do prédio | vira o jogador para cima ou para baixo |
| `talk` | diálogo | chave do texto | nada |
| `item_found` | item recolhido (`amount`) | id do item | **mochila**, ou PC se estiver cheia |
| `shiny_found` | selvagem shiny | espécie | nada |
| `field_move_used` | golpe para se mover | id do golpe | nada |
| `fly_to` | Voo | id do mapa | leva o jogador ao destino e o vira para baixo |
| `time_of_day_changed` | mudança de período | id do período | nada |

#### Lugares, coleções e história

| Id | Quando | `subject` | O que faz por padrão |
|---|---|---|---|
| `shop_bought` | `shops().buy` (`amount`) | id do item | **cobra e entrega** |
| `shop_sold` | `shops().sell` (`amount`) | id do item | **retira e paga** |
| `center_healed` | `center().heal` | id do mapa | **cura** e lembra o Centro |
| `pc_opened` | `center().openPc` | id do mapa | **abre o box** com lugar |
| `pc_deposit` | `center().deposit` (`index`) | espécie | **deposita** |
| `pc_withdraw` | `center().withdraw` (`index` box, `amount` espaço) | espécie | **retira** |
| `quest_started` | `quests().start` | id da missão | **inicia** a missão |
| `quest_completed` | `quests().complete` | id da missão | **prêmios** e encerramento |
| `pokemon_received` | `gifts().give` | espécie | Pokédex |
| `starter_chosen` | `gifts().chooseStarter` | espécie | flag `has_starter` |
| `trade_completed` | troca, uma vez por jogador | espécie recebida | Pokédex |
| `egg_hatched` | ovo chocado (`index`) | espécie | Pokédex, amizade 120 |
| `item_used` | `useOnParty` | id do item | nada |
| `friendship_changed` | amizade (`index`) | espécie | nada |
| `story_flag_set` | flag nova | a flag | nada |
| `game_won` | Liga vencida | `champion` | nada |
| `game_saved` | `saveGame` | id do mapa | nada |
| `game_loaded` | carregamento | | se o mapa não existir, leva você ao início |
| `heal_party` | a partir de um mapa | | cura a equipe |
| `hall_of_fame` | a partir de um mapa | | insígnia `champion`, 20000, `game_won` |

Os eventos “nada” existem para serem preenchidos por você (textos, sons, cenas) e podem ser [observados](../guide/02-events.md#observar-os-eventos-a-partir-do-jogo) sem serem substituídos.

### Declaração

```cpp
inline constexpr std::size_t kNoPartyIndex = static_cast<std::size_t>(-1);

struct EventPayload {
    std::string subject;
    std::size_t index = kNoPartyIndex;
    int amount = 0;
};

struct EventContext {
    IGameContext& game;
    Player& player;
    std::string subject;
    std::size_t index = kNoPartyIndex;
    int amount = 0;
};

class IGameEvent {
public:
    std::string id() const;
    void run(EventContext& context);
};
```

### Exemplo

Substituir do zero:

```cpp
class DerrotaSuave final : public IGameEvent {
public:
    std::string id() const override {
        return DefeatEvent::kId;
    }

    void run(EventContext& context) override {
        context.player.healAll();
    }
};
```

```cpp
game.events().replace(std::make_unique<DerrotaSuave>());
```

Manter a regra básica e acrescentar outra:

```cpp
class VitoriaComPremio final : public IGameEvent {
public:
    std::string id() const override {
        return VictoryEvent::kId;
    }

    void run(EventContext& context) override {
        standard_.run(context);
        context.player.bag().add("potion", 1);
    }

private:
    VictoryEvent standard_;
};
```

```cpp
game.events().replace(std::make_unique<VitoriaComPremio>());
```

Para acrescentar algo a um evento que não faz nada, basta substituí-lo:

```cpp
class MusicaDeMapa final : public IGameEvent {
public:
    std::string id() const override {
        return MapEnterEvent::kId;
    }

    void run(EventContext& context) override {
        standard_.run(context);
        std::cout << "música de " << context.subject << "\n";
    }

private:
    MapEnterEvent standard_;
};
```

```cpp
game.events().replace(std::make_unique<MusicaDeMapa>());
```

Há **um único evento por id**. Se você precisar de duas reações, coloque-as na mesma classe.

### Eventos de mapa

São eventos com um id seu, escrito no mapa: disparam no passo ou no botão de ação. O texto é a chave `event.<id>`. `events().missing()` lista os esquecidos. Veja o [guia](../guide/11-places-and-people.md#escrever-um-evento).

### O que você pode fazer com eles

Objetivos, música por mapa, estatísticas, salvamento automático, regras econômicas suas.

## Eventos de batalha

Quem os recebe é `IBattleObserver`. `describeBattleEvent(evento, localization)` os transforma em frases.

| Momento | Chaves |
|---|---|
| início e fim | `start_wild`, `start_trainer`, `battle_won`, `battle_lost`, `ran_away`, `cannot_escape`, `money_gained` |
| campo | `send_out`, `switch_out`, `fainted`, `form_changed`, `transformed`, `move_copied` |
| golpes | `move_used`, `missed`, `no_effect`, `no_moves_left`, `charging`, `hit_count`, `one_hit_ko` |
| dano | `damage`, `critical`, `super_effective`, `not_very_effective`, `drained`, `recoil`, `hurt_itself`, `residual_damage` |
| status | `status_inflicted`, `status_failed`, `status_cured`, `asleep`, `woke_up`, `frozen_solid`, `thawed`, `full_paralysis`, `flinched` |
| status voláteis | `confusion_inflicted`, `confused`, `confusion_ended`, `infatuated`, `in_love`, `immobilized_by_love`, `trapped`, `trap_damage`, `trap_ended` |
| estatísticas | `stat_rose`, `stat_rose_sharply`, `stat_fell`, `stat_fell_sharply`, `stat_cant_go_higher`, `stat_cant_go_lower` |
| proteções | `protect_up`, `protected`, `protect_failed`, `screen_up`, `screen_ended` |
| clima e terreno | `weather_started`, `weather_ended`, `weather_damage`, `terrain_started`, `terrain_ended`, `terrain_heal`, `terrain_blocked` |
| habilidades e itens | `ability_activated`, `ability_immune`, `ability_blocked`, `held_item_used`, `held_item_heal`, `held_item_survived`, `held_item_recoil`, `held_item_contact` |
| mochila e captura | `item_used`, `foe_item_used`, `hp_restored`, `revived`, `ball_thrown`, `ball_shakes`, `broke_free`, `caught`, `sent_to_pc` |
| crescimento | `exp_gained`, `level_up`, `move_learned`, `wants_to_learn` |

Os parâmetros mais comuns são `side`, `slot`, `index`, `species`, `nickname`, `hp`, `maxHp`, `move` e `amount`. Verifique com `has` antes de lê-los.

**Substituir:** as frases são alteradas em `locales/`, na entrada `battle.<chave>`. As chaves são fixas.

## Cenas

Veja [IDescriptiveEventService](05-story-places.md#idescriptiveeventservice-descriptiveevents). Podem ser adicionadas, mas não substituídas. Não há cenas prontas.
