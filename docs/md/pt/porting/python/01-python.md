# Python

[Italiano](../../../it/porting/python/01-python.md) · [English](../../../en/porting/python/01-python.md) · [Français](../../../fr/porting/python/01-python.md) · [Español](../../../es/porting/python/01-python.md) · [Deutsch](../../../de/porting/python/01-python.md) · [日本語](../../../ja/porting/python/01-python.md) · [简体中文](../../../zh/porting/python/01-python.md) · [Índice](../../00-index.md)

`porting/Python/` encapsula **toda a API pública** do Pokélib (`include/pokelib/`) com pybind11, para que um jogo possa ser escrito em Python sobre as mesmas regras, os mesmos dados e os mesmos arquivos de salvamento do C++. Tudo o que o guia diz sobre a biblioteca vale também em Python: este capítulo explica só como mudam os nomes e o que é diferente.

| Página | O que contém |
|---|---|
| **Python** (esta página) | build, primeiro programa, regras de nomes, posse dos objetos, threads, erros, tipos |
| [Guia e referência Python](00-index.md) | todo o guia e a referência do C++ reescritos para Python: mesmos capítulos, mesmas explicações, código Python |
| [API: serviços](03-python-api-services.md) | cada serviço e cada membro, gerados a partir do pacote |
| [API: modelos](04-python-api-model.md) | `Pokemon`, `Player`, `Bag`, `GameState`, a vista da batalha e os tipos valor |
| [API: dados, valores e enums](05-python-api-data.md) | espécies, golpes, itens, mapas, configuração, resultados, enums, funções |
| [Exemplos e testes](06-python-examples.md) | os scripts de `porting/Python/examples/` e como se testa o pacote |

## Build

É preciso o mesmo que a biblioteca exige (GCC, CMake, Conan 2, Ninja) mais um Python com os headers de desenvolvimento: um Python do `uv`, ou o do sistema com o seu pacote `-devel`. Testado com Python 3.13 no Linux.

```bash
cd porting/Python
uv venv -p 3.13 .venv
conan install . -s build_type=Release -s compiler.cppstd=23 --build=missing
cmake --preset conan-release -DPython_EXECUTABLE=$PWD/.venv/bin/python
cmake --build --preset conan-release
ctest --test-dir build/Release --output-on-failure
```

O pacote é criado em `build/Release/python/pokelib`. Adicione a pasta pai dele ao `PYTHONPATH`:

```bash
export PYTHONPATH=$PWD/build/Release/python
.venv/bin/python examples/battle_engine_example.py
```

A pasta do pacote contém `_native.*.so` (os bindings), `__init__.py` (as classes a estender), `_native.pyi` e `py.typed` (os tipos, veja [Tipos](#tipos-e-autocompletar)).

## Um pequeno programa

```python
import pokelib


class PrimeiroGolpe(pokelib.BattleController):
    def choose_action(self, battle):
        return pokelib.BattleAction.fight(0)

    def choose_switch(self, battle):
        return battle.first_able_index(0)


class Imprimir(pokelib.BattleObserver):
    def __init__(self, text):
        self.text = text

    def on_event(self, event):
        print(pokelib.describe_battle_event(event, self.text))


game = pokelib.create_game_context()
state = game.new_game("player", "Red")
state.player.receive_pokemon(game.pokemon_factory.create("charmander", 8))

wild = game.pokemon_factory.create("pidgey", 5)
setup = pokelib.BattleSetup.against_wild(state.player, wild)
game.battle_engine.run(setup, PrimeiroGolpe(), Imprimir(game.localization))

game.save_service.save(state, "save.json")
```

`create_game_context()` aceita apenas argumentos nomeados: `data_override_directory` (o seu conteúdo, veja o [capítulo 9](guide/09-your-content.md)), `language` e `random_seed`.

## Regras de nomes

A correspondência é mecânica, então você pode ler um capítulo de C++ e escrever a linha em Python sem consultar uma tabela.

| C++ | Python |
|---|---|
| `createGameContext(options)` | `create_game_context(data_override_directory=..., language=..., random_seed=...)` |
| `game->pokemonFactory()` | `game.pokemon_factory`: cada serviço é uma propriedade somente leitura |
| `takeDamage`, `maxHp()`, `isFainted()` | `take_damage`, `max_hp`, `is_fainted`: os métodos são em `snake_case`, os getters sem argumentos são **propriedades** |
| `setNickname(nome)` | `set_nickname(nome)`; em alguns objetos também uma propriedade gravável (`player.location = location`) |
| `Status::BadPoison`, `Direction::Up` | `Status.BAD_POISON`, `Direction.UP`: os membros dos enums são em `MAIÚSCULAS_COM_SUBLINHADOS` |
| `OptionalRef<const T>`, `std::optional<T>` | o valor ou `None` |
| `std::vector<T>`, `std::map<K, V>` | `list`, `dict` (cópias) |
| `std::filesystem::path` | `str` ou `pathlib.Path` |
| `raise(player, level)` (`raise` é uma palavra reservada do Python) | `raise_level(player, level)` |
| `TimePeriod::from`, `to` (`from` é uma palavra reservada) | `start_hour`, `end_hour` |
| `IBattleController`, `IBattleObserver`, `IBattleAI` | estenda `BattleController`, `BattleObserver`, `BattleAI` |
| `IGameEvent`, `IDescriptiveEvent`, `IStatusEffect` | estenda `GameEvent`, `DescriptiveEvent`, `StatusEffect` |
| `createAiController(game->battleAis().create(id))` | `game.battle_ais.create_controller(id)` |
| `BattleSetup::againstWild(p, w).withWeather(id)` | `BattleSetup.against_wild(p, w, weather=id)` |
| `EventPayload{subject, index, amount}` | argumentos `subject=`, `index=`, `amount=` de `events.run`; `index` é `None` se faltar |
| `DataError`, `SaveError`, `WorldError` | exceções com os mesmos nomes, todas derivadas de `RuntimeError` |
| `std::out_of_range`, `std::invalid_argument` | `IndexError`, `ValueError` |

Cada serviço tem a sua seção nos capítulos da API, com os seus membros e o nome do método C++ que cada um encapsula, para que se possa procurar na [referência](reference/00-index.md).

## O que está exposto

Todos os serviços de `IGameContext`: `data`, `localization`, `random`, `pokemon_factory`, `item_service`, `trainer_factory`, `battle_ais`, `battle_engine`, `battle_sessions`, `time_of_day`, `clock`, `defeat`, `pokemon_trade`, `breeding`, `evolutions`, `gifts`, `friendship`, `pokedex`, `obedience`, `status_effects`, `world`, `encounters`, `story`, `events`, `descriptive_events`, `interactions`, `exploration`, `quests`, `shops`, `center`, `trainer_encounters`, `save_service`, mais `new_game` e `save_slots`.

Você pode **substituir ou adicionar** comportamento a partir do Python em todos os lugares onde o C++ permite: eventos de jogo (`events.add`, `events.replace`), eventos descritivos, controllers e observadores de batalha, IAs adversárias (`battle_ais.add`) e comportamento dos status (`status_effects.add`, `status_effects.replace`). Os observadores de eventos (`events.add_observer`) também funcionam. Veja o [capítulo Batalhas em Python](guide/06-battles.md).

Não expostos: `core/`, a base privada da biblioteca, e as classes de implementação C++ (`src/`). Os serviços não podem ser substituídos por inteiro por um objeto Python; substitua os eventos e os status que os usam.

## O que muda em relação ao C++

- **Cópias.** Dar um Pokémon a uma equipe, ao PC ou à creche guarda uma *cópia* dele. Mudar depois a sua variável não muda a guardada.
- **Os slots da equipe são vistas vivas.** `player.party[i]` é uma vista do **slot** `i`: modifica a equipe e, depois de uma troca ou remoção, mostra o que há naquele slot (`IndexError` se estiver vazio). Use `.copy()` para guardar um Pokémon.
- **Os Pokémon que saem de um serviço são cópias**: os de batalha, PC, creche, `encounters.roll`, `exploration.step`. Leia-os; não espere que as alterações permaneçam. Para ficar com um, entregue-o ao jogador.
- **A vista `battle` expira.** O `battle` passado a um controller ou a uma IA só é válido durante aquela chamada. Usá-lo depois lança `RuntimeError`.
- **Listas e estruturas são cópias.** O que uma propriedade retorna (`player.badges`, `map.trainers`, `player.location`) é uma cópia: mude o jogador com os métodos dele ou atribua a propriedade (`player.location = location`).
- **Os tempos de vida são gerenciados para você.** Cada objeto mantém vivo o contexto de onde veio, então `species = create_game_context().data.species("pikachu")` é seguro.
- **Sobrecargas.** Onde o C++ tem uma sobrecarga mais curta, o Python tem um argumento opcional: `onInteract(player)` e `onInteract(player, direction)` viram `on_interact(player, direction=None)`. Onde as duas sobrecargas recebem coisas diferentes, as duas permanecem: `encounters.on_step(player, hour)` e `encounters.on_step(state)`.

## Erros

As exceções C++ viram exceções Python com o mesmo nome: `pokelib.DataError`, `pokelib.SaveError`, `pokelib.WorldError`, todas derivadas de `RuntimeError`. `std::out_of_range` é `IndexError`, `std::invalid_argument` é `ValueError`.

Uma exceção lançada **dentro de um callback seu** (um controller, uma IA, um evento, um observador, um status) atravessa o código C++ e chega à linha que iniciou o trabalho: `game.battle_engine.run(...)` lança o seu `KeyError`. Já uma sessão de batalha a informa em `BattleFinished.error`, porque roda em uma thread própria.

## Threads

`game.battle_sessions` faz cada batalha rodar em uma **thread em segundo plano** (como no C++). O pacote Python libera o GIL enquanto o motor trabalha e o retoma sempre que chama o seu código, portanto:

- os seus callbacks (eventos, IA, observadores) podem rodar nessa thread: não mexa em outro estado Python a partir dela sem cuidado;
- não leia nem modifique o `Player` que está em uma sessão até ela terminar: a batalha é dona dele;
- deixar cair o objeto sessão para a batalha sem esperar uma decisão.

`battle_engine.run` e `trainer_encounters.challenge` rodam de forma síncrona na sua thread. Todo o resto da biblioteca é single-thread: chame-o de uma thread por vez.

## Tipos e autocompletar

O pacote inclui `_native.pyi` e um marcador `py.typed`, então editores e o `mypy` conhecem cada classe, propriedade e assinatura. O stub é gerado a partir do módulo compilado:

```bash
python3 scripts/build_python_stubs.py
```

O mesmo stub alimenta as páginas da API desta documentação (`python3 scripts/build_python_api.py`). Execute ambos depois de mudar os bindings, depois reconstrua o HTML com `python3 scripts/build_docs.py`.

O stub é gerado com o `pybind11-stubgen`, que se instala uma vez no ambiente do pacote:

```bash
uv pip install --python porting/Python/.venv/bin/python pybind11-stubgen
```

No Windows o interpretador é `porting\Python\.venv\Scripts\python.exe`: passe-o para `uv pip install --python` e para a variável `PYTHON`, e use `py` no lugar de `python3`.

## Limites

- O pacote Python precisa que os dados carreguem: sem `data_override_directory` você tem os dados básicos da biblioteca (regras, Pokémon, golpes) e nenhum mapa nem treinador. Os exemplos usam `tests/data`, o mundo de teste mais rico.
- Os serviços não podem ser substituídos por inteiro, apenas os eventos, os status, as IAs e os controllers listados acima.
- O objeto `Battle` é um instantâneo somente leitura; só o motor modifica uma batalha.
