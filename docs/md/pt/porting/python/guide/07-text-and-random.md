# 7. Texto, idiomas e aleatoriedade

[Italiano](../../../../it/porting/python/guide/07-text-and-random.md) · [English](../../../../en/porting/python/guide/07-text-and-random.md) · [Français](../../../../fr/porting/python/guide/07-text-and-random.md) · [Español](../../../../es/porting/python/guide/07-text-and-random.md) · [Deutsch](../../../../de/porting/python/guide/07-text-and-random.md) · [日本語](../../../../ja/porting/python/guide/07-text-and-random.md) · [简体中文](../../../../zh/porting/python/guide/07-text-and-random.md)

## Em resumo

| Quero... | Uso |
|---|---|
| um texto traduzido | `localization.text("move.ember")` |
| mudar de idioma | `localization.set_language("it")` |
| jogar um dado | `random.next_int(1, 6)` |

- **Eventos que disparam:** nenhum
- **Você pode mudar:** os textos em `locales/*.json`; a seed com `random_seed`
- **Todos os detalhes:** [textos e aleatoriedade](../reference/01-context-data.md)

## Entram ids, sai texto

No código não há frases para o jogador. Os objetos dão a você ids (`charmander`, `ember`), e a localização os traduz.

```python
loc = game.localization

loc.text("species." + pokemon.species.id)
loc.text("move.thunderbolt")
loc.text("message.item.hp_restored", pokemon="Pikachu", amount="20")

loc.language = "en"    # mude quando quiser
```

Para o menu de idiomas: `loc.languages()` e `loc.language_name("it")`.

## As chaves

| O quê | Chave |
|---|---|
| espécie, golpe, item | `species.<id>`, `move.<id>`, `item.<id>` |
| descrição da espécie, grupo de ovo | `species_description.<id>`, `egg_group.<id>` |
| habilidades | `ability.<id>`, `ability_description.<id>` |
| tipo, natureza, estatística, status, sexo | `type.<id>`, `nature.<id>`, `stat.<id>`, `status.<id>`, `gender.<id>` |
| bolsos da mochila | `category.<id>` |
| mapas, prédios, tiles | `map.name.<id>`, `building.name.<id>`, `building_kind.<tipo>`, `tile.<id>` |
| hora do dia, clima, terreno | `time_of_day.<id>`, `weather.<id>`, `terrain.<id>` |
| treinadores | `trainer.name.<id>`, `trainer_class.<classe>` |
| missões | `quest.name.<id>`, `quest.description.<id>`, `quest.objective.<id>.<meta>` |
| lojas | `shop.name.<id>` |

Você pode adicionar **as suas chaves** (menus, diálogos) nos mesmos arquivos e lê-las com `text`.

Se uma chave faltar no idioma escolhido, usa-se o inglês; se faltar lá também, você vê a chave na tela. Nenhum crash, e o erro salta aos olhos.

## Aleatoriedade

Todo o acaso passa por um único serviço. Use-o também para as suas coisas:

```python
acaso = game.random
acaso.next_int(1, 6)  # extremos incluídos
acaso.chance(25)  # verdadeiro uma vez em quatro
acaso.next_double()  # entre 0 e 1
```

Com a mesma `random_seed` e as mesmas escolhas, a partida se repete idêntica: precioso para testes, replays e para reproduzir um bug.

Exemplos: `localization_example`, `random_example`.

A seguir: [8. Salvar](08-saving.md)
