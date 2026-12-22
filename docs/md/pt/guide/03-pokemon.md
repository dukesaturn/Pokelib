# 3. Pokémon

[Italiano](../../it/guide/03-pokemon.md) · [English](../../en/guide/03-pokemon.md) · [Français](../../fr/guide/03-pokemon.md) · [Español](../../es/guide/03-pokemon.md) · [Deutsch](../../de/guide/03-pokemon.md) · [日本語](../../ja/guide/03-pokemon.md) · [简体中文](../../zh/guide/03-pokemon.md)

Um `Pokemon` é um objeto completo: tem estatísticas, golpes, experiência e um estado de saúde. Quem o cria é a fábrica, depois você conversa direto com ele.

## Em resumo

| Quero... | Uso |
|---|---|
| criar um Pokémon | `pokemonFactory().create("pikachu", 12)` |
| decidir os detalhes dele | `pokemonFactory().create(spec)` |
| fazê-lo evoluir | `evolutions().evolve(player, 0)` |
| aumentar a amizade | `friendship().change(player, 0, 5)` |
| curá-lo | `pokemon.restoreFully()` |

- **Eventos que disparam:** `level_up`, `evolution`, `friendship_changed`
- **Você pode mudar:** os efeitos de níveis e evoluções com os [eventos](02-events.md); os limites em `game.json`
- **Todos os detalhes:** [serviços](../reference/02-pokemon-trainers.md), [modelo `Pokemon`](../reference/06-models.md)

## Criar um

```cpp
auto& factory = game->pokemonFactory();
pokelib::Pokemon simples = factory.create("charmander", 5);
```

Se você quiser decidir os detalhes (um lendário, um presente, o inicial do rival), preencha um `PokemonSpec`. Tudo o que você não escrever é escolhido por você.

```cpp
pokelib::PokemonSpec spec;
spec.speciesId = "pikachu";
spec.level = 12;
spec.nickname = "Faísca";
spec.natureId = "jolly";
spec.gender = pokelib::Gender::Female;
spec.shiny = true;
spec.heldItemId = "oran_berry";
spec.moves = std::vector<std::string>{"thunder_shock", "quick_attack"};
pokelib::Pokemon faisca = game->pokemonFactory().create(spec);
```

Você também pode fixar `ivs` e `abilityId`. Sem `moves`, ele conhece os últimos quatro golpes que a espécie aprende até aquele nível.

## Lê-lo (para as telas)

| Quer mostrar | Chame |
|---|---|
| nome e espécie | `nickname()`, `species().id` |
| nível e experiência | `level()`, `experience()`, `experienceForNextLevel()` |
| saúde | `hp()`, `maxHp()`, `isFainted()`, `status()` |
| estatísticas | `stat(pokelib::Stat::Attack)`, `ivs()`, `evs()` |
| personalidade | `nature()`, `gender()`, `abilityId()`, `shiny()` |
| golpes | `moves()` (id, PP atuais e máximos) |
| o resto | `heldItemId()`, `friendship()`, `originalTrainerId()` |

Lembre que são **ids**: o texto você obtém na [localização](07-text-and-random.md).

## Saúde e status

```cpp
pokemon.takeDamage(10);   // retorna o dano realmente causado
pokemon.heal(20);
pokemon.setStatus(pokelib::Status::Poison);   // false se não puder recebê-lo
pokemon.restoreFully();                       // HP, status e PP
```

- Um Pokémon tem só um status por vez: queimadura, congelamento, paralisia, veneno, envenenamento grave ou sono.
- Alguns tipos são imunes (um tipo Fogo não se queima). A lista está nos dados.
- Com 0 HP ele está desmaiado; `revive(hp)` o reanima.

## Experiência, níveis e golpes novos

Em batalha a experiência chega sozinha. Fora dela, quem dá é você:

```cpp
pokelib::LevelUpResult subida = pokemon.gainExperience(5000);
for (const std::string& golpe : subida.learnedMoves) {
    /* anuncie: aprendeu... */
}
```

Se os quatro espaços estiverem cheios, o golpe novo fica **em espera**: pergunte ao jogador o que fazer.

```cpp
while (!pokemon.pendingMoves().empty()) {
    const std::string golpe = pokemon.pendingMoves().front();
    if (pokemon.canForgetMove(0))
        pokemon.learnPendingMove(golpe, 0);   // no lugar do primeiro
    else
        pokemon.discardPendingMove(golpe);   // ou desiste
}
```

Golpes de HM não podem ser esquecidos: por isso existe `canForgetMove`.

**Relembrador de golpes:** `relearnableMoves()` lista os golpes que o Pokémon poderia recuperar. Faça disso um personagem no seu jogo, depois use `learnMove` (espaço livre) ou `replaceMove(espaco, golpe)`.

## Evolução

Para os Pokémon da equipe use o serviço `evolutions()`: ele faz evoluir, marca a espécie na Pokédex e executa o evento `evolution`.

```cpp
auto& evolucoes = game->evolutions();
if (auto nova = evolucoes.pending(player, 0)) {   // pode evoluir por nível?
    // mostre a animação, deixe cancelar
    evolucoes.evolve(player, 0);
}
evolucoes.evolveTo(player, 0, "raichu");   // a espécie quem decide é você
```

Para as pedras use o [item](05-items.md). Com o Pokémon em mãos você também pode consultar os outros gatilhos: `itemEvolution("fire_stone")` e `friendshipEvolution("night")`. A evolução por troca é aplicada pelo [serviço de trocas](04-trainers.md#trocas).

**Atenção:** depois de uma batalha que terminou bem (treinador, selvagem, captura, fuga), os eventos padrão fazem evoluir sozinhos os que estiverem prontos. Se você quiser pedir confirmação ao jogador, substitua `victory`, `wild_victory`, `caught` e `fled` ([como fazer](11-places-and-people.md#os-eventos-já-prontos)).

## Afeto

`friendship()` vai de 0 a 255. Sobe sozinha a cada nível ganho, cai 1 quando o Pokémon é nocauteado, e um Pokémon recém-nascido começa com pelo menos 120. São [eventos padrão](11-places-and-people.md#os-eventos-já-prontos): você pode substituí-los.

Para aumentá-la com as suas coisas (massagens, berries, passeios), passe pelo serviço:

```cpp
game->friendship().change(player, 0, 5);
```

## Formas diferentes

Uma forma regional ou alternativa é simplesmente outra espécie com o seu próprio arquivo. As formas que aparecem só em batalha (com chuva, com uma mega pedra, com pouco HP) são explicadas [aqui](09-your-content.md#formas-em-batalha).

Exemplos: `pokemon_factory_example`, `collection_example`.

A seguir: [4. Treinadores](04-trainers.md)
