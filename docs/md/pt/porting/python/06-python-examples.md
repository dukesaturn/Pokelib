# Python: exemplos e testes

[Italiano](../../../it/porting/python/06-python-examples.md) · [English](../../../en/porting/python/06-python-examples.md) · [Français](../../../fr/porting/python/06-python-examples.md) · [Español](../../../es/porting/python/06-python-examples.md) · [Deutsch](../../../de/porting/python/06-python-examples.md) · [日本語](../../../ja/porting/python/06-python-examples.md) · [简体中文](../../../zh/porting/python/06-python-examples.md) · [Python](01-python.md) · [Índice](../../00-index.md)

## Exemplos

`porting/Python/examples/` tem **um script para cada serviço**, em paralelo com `examples/` da biblioteca C++. Cada um roda sozinho e imprime o que faz:

```bash
export PYTHONPATH=$PWD/porting/Python/build/Release/python
porting/Python/.venv/bin/python porting/Python/examples/exploration_example.py
```

Todos carregam o mundo de exemplo (`tests/data`: mapas, treinadores, uma loja, uma liga) com `example_world.create_game()`, então a saída é a mesma a cada execução: as seeds são fixas.

| Script | Serviço | O que mostra |
|---|---|---|
| `data_repository_example.py` | `data` | tipos, naturezas, curvas de crescimento, espécies e golpes; dados inválidos (passe uma pasta como argumento) |
| `random_example.py` | `random` | geradores com seed e sequências reproduzíveis |
| `localization_example.py` | `localization` | idiomas, textos com marcadores |
| `pokemon_factory_example.py` | `pokemon_factory` | espécie e nível, `PokemonSpec`, restauração de um estado salvo |
| `item_service_example.py` | `item_service`, `Bag` | poção, antídoto, uma pedra evolutiva e um doce raro usados a partir da mochila |
| `trainer_factory_example.py` | `trainer_factory` | o jogador e um NPC a partir dos dados |
| `battle_engine_example.py` | `battle_engine` | uma batalha inteira com um controller e um observador |
| `battle_mechanics_example.py` | `battle_engine` | Transform e histórico da batalha lido pelo controller |
| `battle_session_example.py` | `battle_sessions` | consultar uma batalha quadro a quadro |
| `status_effects_example.py` | `status_effects`, `events` | substituir o comportamento da queimadura; um observador de eventos |
| `save_service_example.py` | `save_service` | salvar e carregar um jogador, o resumo de um salvamento, um arquivo corrompido |
| `save_slots_example.py` | `save_slots` | slots com nome, listagem, exclusão |
| `world_service_example.py` | `world` | andar, prédios, golpes de campo, voo |
| `time_of_day_example.py` | `time_of_day` | os períodos do dia |
| `clock_example.py` | `clock` | fazer o relógio do jogo avançar |
| `encounter_service_example.py` | `encounters` | tabelas de encontros e sorteios |
| `encounter_modifiers_example.py` | `encounters` | encontros por passo, com e sem repelente; pesca |
| `shop_service_example.py` | `shops` | comprar, vender e os resultados de erro |
| `center_service_example.py` | `center` | cura e PC |
| `story_service_example.py` | `story` | flags e condições |
| `quest_example.py` | `quests` | iniciar, fazer avançar e completar missões |
| `interaction_example.py` | `interactions` | conversar e recolher itens |
| `trainer_encounter_example.py` | `trainer_encounters` | ser notado e desafiar um treinador |
| `event_service_example.py` | `events` | adicionar e substituir eventos, dispará-los |
| `descriptive_event_example.py` | `descriptive_events` | uma cena que encadeia outra |
| `defeat_example.py` | `defeat` | o que acontece quando o jogador perde |
| `game_state_example.py` | `GameState` | tempo de jogo, configurações, relógio do jogo e um estado salvo |
| `trade_example.py` | `pokemon_trade` | uma troca com evolução, e evoluções por amizade |
| `breeding_example.py` | `breeding` | a creche, os ovos, a eclosão |
| `collection_example.py` | `Bag`, `item_service` | itens de estatísticas e PP, golpes repetíveis, um Pokémon shiny |
| `exploration_example.py` | `exploration` | as chamadas do ciclo do jogo: step, view, confirm |
| `standard_rules_example.py` | `events`, `evolutions`, `obedience`, `center`, `pokedex` | substituir os eventos padrão e observá-los |

`console.py` contém os controllers e o observador que os exemplos de batalha compartilham; `example_world.py` é o auxiliar que aponta o contexto para `tests/data`.

## Testes

```bash
ctest --test-dir porting/Python/build/Release --output-on-failure
```

executa `python -m unittest discover` em `porting/Python/tests/`:

| Arquivo | O que verifica |
|---|---|
| `test_bindings.py` | cada exemplo roda, tempo de vida dos objetos, vistas da equipe, vistas de batalha expiradas, callbacks que lançam exceções, uma IA Python, formas em batalha, estado de transformação |
| `test_flow.py` | `Status` como valor, um `StatusEffect` personalizado, conteúdo dos eventos e observadores, exploração, sessões de batalha (com as batalhas embutidas, com uma batalha Python, uma batalha que falha, uma sessão abandonada), presentes, evoluções, amizade, Pokédex, obediência, PC, missões, lojas, salvamentos, configuração |
| `test_docs.py` | cada bloco de código do [guia e referência Python](00-index.md) é Python válido, em todos os idiomas |

Quando você adicionar um binding, adicione o exemplo (um serviço novo sempre tem um), um teste e a linha nas páginas da API (execute `python3 scripts/build_python_stubs.py` e depois `python3 scripts/build_python_api.py`).
