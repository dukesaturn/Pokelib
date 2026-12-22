# 8. Salvar e carregar

[Italiano](../../it/guide/08-saving.md) · [English](../../en/guide/08-saving.md) · [Français](../../fr/guide/08-saving.md) · [Español](../../es/guide/08-saving.md) · [Deutsch](../../de/guide/08-saving.md) · [日本語](../../ja/guide/08-saving.md) · [简体中文](../../zh/guide/08-saving.md)

## Em resumo

| Quero... | Uso |
|---|---|
| salvar | `saveService().saveGame(state, arquivo)` |
| carregar | `saveService().loadState(arquivo)` |
| vários slots | `saveSlots("saves")->list()` |
| dados seus | `state.setSetting("chave", "valor")` |

- **Eventos que disparam:** `game_saved`, `game_loaded`
- **Você pode mudar:** onde escrever, com `serialize`; o formato não
- **Todos os detalhes:** [salvamentos](../reference/01-context-data.md)

## Uma linha para salvar, uma para carregar

```cpp
game->saveService().save(state, "salvamento.json");
pokelib::GameState retomada = game->saveService().loadState("salvamento.json");
```

Salva-se tudo: equipe, PC, mochila, dinheiro, insígnias, Pokédex, creche, posição, arbustos cortados, flags de história, missões, tempo de jogo, relógio e configurações. Os NPCs não são necessários: são reconstruídos a partir dos dados. **A batalha em andamento não é salva**: salve antes ou depois.

A escrita é atômica: se acabar a luz, o arquivo antigo continua inteiro.

Se você quiser reagir ao salvamento (uma mensagem, um som), use `saveGame`: escreve o mesmo arquivo e executa o evento `game_saved`.

```cpp
game->saveService().saveGame(state, "salvamento.json");
```

`save` e os slots não executam o evento. Ao carregar, `game_loaded` sempre dispara.

## Vários slots

Para o clássico menu “Continuar / Novo jogo”:

```cpp
auto slots = game->saveSlots("salvamentos");
slots->save("um", state);

for (const pokelib::SaveSlotInfo& info : slots->list()) {   // do mais recente
    if (!info.valid)
        continue;   // info.error diz por quê
    std::cout << info.slot << ": " << info.summary.playerName << ", insígnias "
              << info.summary.badges << '\n';
}

pokelib::GameState carregada = slots->load("um");
slots->remove("um");
```

`list()` não carrega as partidas: lê apenas o resumo (nome, dinheiro, insígnias, equipe, capturados, tempo, mapa). Os nomes dos slots têm de 1 a 32 letras, dígitos, `_` ou `-`.

## As suas configurações

`GameState` tem um pequeno dicionário para o que você quiser lembrar:

```cpp
state.setSetting("velocidade_texto", "alta");
state.setting("velocidade_texto", "normal");   // "normal" se não existir
```

## Quando algo dá errado

```cpp
try {
    auto partida = game->saveService().loadState("salvamento.json");
} catch (const pokelib::SaveError& erro) {
    std::cerr << erro.what() << '\n';   // diz qual campo está errado
}
```

O arquivo é verificado por inteiro: um salvamento adulterado ou com conteúdo que não existe mais é recusado, não carregado pela metade. Atenção se você **remover** espécies, golpes ou itens dos dados depois de publicar o jogo.

Salvamentos de versões anteriores do formato (de 1 a 5) ainda são lidos.

## Sem arquivos

Para a nuvem ou um console com as suas próprias APIs, trabalhe com strings:

```cpp
const std::string texto = game->saveService().serialize(state);
auto retomada = game->saveService().deserializeState(texto);
```

Exemplos: `save_service_example`, `save_slots_example`, `game_state_example`.

A seguir: [9. O seu conteúdo](09-your-content.md)
