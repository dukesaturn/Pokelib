# 3. Pokémon

[Italiano](../../../../it/porting/python/guide/03-pokemon.md) · [English](../../../../en/porting/python/guide/03-pokemon.md) · [Français](../../../../fr/porting/python/guide/03-pokemon.md) · [Español](../../../../es/porting/python/guide/03-pokemon.md) · [Deutsch](../../../../de/porting/python/guide/03-pokemon.md) · [日本語](../../../../ja/porting/python/guide/03-pokemon.md) · [简体中文](../../../../zh/porting/python/guide/03-pokemon.md)

Um `Pokemon` é um objeto completo: tem estatísticas, golpes, experiência e um estado de saúde. Quem o cria é a fábrica, depois você conversa direto com ele.

## Em resumo

| Quero... | Uso |
|---|---|
| criar um Pokémon | `pokemon_factory.create("pikachu", 12)` |
| decidir os detalhes dele | `pokemon_factory.create(spec)` |
| fazê-lo evoluir | `evolutions.evolve(player, 0)` |
| aumentar a amizade | `friendship.change(player, 0, 5)` |
| curá-lo | `pokemon.restore_fully()` |

- **Eventos que disparam:** `level_up`, `evolution`, `friendship_changed`
- **Você pode mudar:** os efeitos de níveis e evoluções com os [eventos](02-events.md); os limites em `game.json`
- **Todos os detalhes:** [serviços](../reference/02-pokemon-trainers.md), [modelo `Pokemon`](../reference/06-models.md)

## Criar um

```python
factory = game.pokemon_factory
simples = factory.create("charmander", 5)
```

Se você quiser decidir os detalhes (um lendário, um presente, o inicial do rival), preencha um `PokemonSpec`. Tudo o que você não escrever é escolhido por você.

```python
spec = pokelib.PokemonSpec()
spec.species_id = "pikachu"
spec.level = 12
spec.nickname = "Scintilla"
spec.nature_id = "jolly"
spec.gender = pokelib.Gender.FEMALE
spec.shiny = True
spec.held_item_id = "oran_berry"
spec.moves = ["thunder_shock", "quick_attack"]
scintilla = game.pokemon_factory.create(spec)
```

Você também pode fixar `ivs` e `ability_id`. Sem `moves`, ele conhece os últimos quatro golpes que a espécie aprende até aquele nível.

## Lê-lo (para as telas)

| Quer mostrar | Chame |
|---|---|
| nome e espécie | `nickname`, `species.id` |
| nível e experiência | `level`, `experience`, `experience_for_next_level` |
| saúde | `hp`, `max_hp`, `is_fainted`, `status` |
| estatísticas | `stat(pokelib.Stat.ATTACK)`, `ivs`, `evs` |
| personalidade | `nature`, `gender`, `ability_id`, `shiny` |
| golpes | `moves` (id, PP atuais e máximos) |
| o resto | `held_item_id`, `friendship`, `original_trainer_id` |

Lembre que são **ids**: o texto você obtém na [localização](07-text-and-random.md).

## Saúde e status

```python
pokemon.take_damage(10)  # retorna o dano realmente causado
pokemon.heal(20)
pokemon.set_status(pokelib.Status.POISON)  # False se não puder recebê-lo
pokemon.restore_fully()  # HP, status e PP
```

- Um Pokémon tem só um status por vez: queimadura, congelamento, paralisia, veneno, envenenamento grave ou sono.
- Alguns tipos são imunes (um tipo Fogo não se queima). A lista está nos dados.
- Com 0 HP ele está desmaiado; `revive(hp)` o reanima.

## Experiência, níveis e golpes novos

Em batalha a experiência chega sozinha. Fora dela, quem dá é você:

```python
su = pokemon.gain_experience(5000)
for golpe in su.learned_moves:
    ...  # annuncia: ha imparato...
```

Se os quatro espaços estiverem cheios, o golpe novo fica **em espera**: pergunte ao jogador o que fazer.

```python
while pokemon.pending_moves:
    golpe = pokemon.pending_moves[0]
    if pokemon.can_forget_move(0):
        pokemon.learn_pending_move(golpe, 0)  # no lugar do primeiro
    else:
        pokemon.discard_pending_move(golpe)  # ou desiste
```

Golpes de HM não podem ser esquecidos: por isso existe `can_forget_move`.

**Relembrador de golpes:** `relearnable_moves()` lista os golpes que o Pokémon poderia recuperar. Faça disso um personagem no seu jogo, depois use `learn_move` (espaço livre) ou `replace_move(espaco, golpe)`.

## Evolução

Para os Pokémon da equipe use o serviço `evolutions`: ele faz evoluir, marca a espécie na Pokédex e executa o evento `evolution`.

```python
evolucoes = game.evolutions
nova = evolucoes.pending(player, 0)  # pode evoluir por nível?
if nova:
    # mostre a animação, deixe cancelar
    evolucoes.evolve(player, 0)
evolucoes.evolve_to(player, 0, "raichu")  # a espécie quem decide é você
```

Para as pedras use o [item](05-items.md). Com o Pokémon em mãos você também pode consultar os outros gatilhos: `item_evolution("fire_stone")` e `friendship_evolution("night")`. A evolução por troca é aplicada pelo [serviço de trocas](04-trainers.md#trocas).

**Atenção:** depois de uma batalha que terminou bem (treinador, selvagem, captura, fuga), os eventos padrão fazem evoluir sozinhos os que estiverem prontos. Se você quiser pedir confirmação ao jogador, substitua `victory`, `wild_victory`, `caught` e `fled` ([como fazer](11-places-and-people.md#os-eventos-já-prontos)).

## Afeto

`friendship` vai de 0 a 255. Sobe sozinha a cada nível ganho, cai 1 quando o Pokémon é nocauteado, e um Pokémon recém-nascido começa com pelo menos 120. São [eventos padrão](11-places-and-people.md#os-eventos-já-prontos): você pode substituí-los.

Para aumentá-la com as suas coisas (massagens, berries, passeios), passe pelo serviço:

```python
game.friendship.change(player, 0, 5)
```

## Formas diferentes

Uma forma regional ou alternativa é simplesmente outra espécie com o seu próprio arquivo. As formas que aparecem só em batalha (com chuva, com uma mega pedra, com pouco HP) são explicadas [aqui](09-your-content.md#formas-em-batalha).

Exemplos: `pokemon_factory_example`, `collection_example`.

A seguir: [4. Treinadores](04-trainers.md)
