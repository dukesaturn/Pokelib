# 8. Salvar e carregar

[Italiano](../../../../it/porting/python/guide/08-saving.md) · [English](../../../../en/porting/python/guide/08-saving.md) · [Français](../../../../fr/porting/python/guide/08-saving.md) · [Español](../../../../es/porting/python/guide/08-saving.md) · [Deutsch](../../../../de/porting/python/guide/08-saving.md) · [日本語](../../../../ja/porting/python/guide/08-saving.md) · [简体中文](../../../../zh/porting/python/guide/08-saving.md)

## Em resumo

| Quero... | Uso |
|---|---|
| salvar | `save_service.save_game(state, file)` |
| carregar | `save_service.load_state(file)` |
| vários slots | `save_slots("saves").list()` |
| dados seus | `state.set_setting("chave", "valor")` |

- **Eventos que disparam:** `game_saved`, `game_loaded`
- **Você pode mudar:** onde escrever, com `serialize`; o formato não
- **Todos os detalhes:** [salvamentos](../reference/01-context-data.md)

## Uma linha para salvar, uma para carregar

```python
game.save_service.save(state, "salvamento.json")
retomada = game.save_service.load_state("salvamento.json")
```

Salva-se tudo: equipe, PC, mochila, dinheiro, insígnias, Pokédex, creche, posição, arbustos cortados, flags de história, missões, tempo de jogo, relógio e configurações. Os NPCs não são necessários: são reconstruídos a partir dos dados. **A batalha em andamento não é salva**: salve antes ou depois.

A escrita é atômica: se acabar a luz, o arquivo antigo continua inteiro.

Se você quiser reagir ao salvamento (uma mensagem, um som), use `save_game`: escreve o mesmo arquivo e executa o evento `game_saved`.

```python
game.save_service.save_game(state, "salvamento.json")
```

`save` e os slots não executam o evento. Ao carregar, `game_loaded` sempre dispara.

## Vários slots

Para o clássico menu “Continuar / Novo jogo”:

```python
slots = game.save_slots("salvamentos")
slots.save("um", state)

for info in slots.list():  # do mais recente
    if not info.valid:
        continue  # info.error diz por quê
    print(f"{info.slot}: {info.summary.player_name}, insígnias {info.summary.badges}")

carregada = slots.load("um")
slots.remove("um")
```

`list()` não carrega as partidas: lê apenas o resumo (nome, dinheiro, insígnias, equipe, capturados, tempo, mapa). Os nomes dos slots têm de 1 a 32 letras, dígitos, `_` ou `-`.

## As suas configurações

`GameState` tem um pequeno dicionário para o que você quiser lembrar:

```python
state.set_setting("velocidade_texto", "alta")
state.setting("velocidade_texto", "normal")  # "normal" se não existir
```

## Quando algo dá errado

```python
try:
    partida = game.save_service.load_state("save.json")
except pokelib.SaveError as error:
    print(error)    # diz qual campo está errado
```

O arquivo é verificado por inteiro: um salvamento adulterado ou com conteúdo que não existe mais é recusado, não carregado pela metade. Atenção se você **remover** espécies, golpes ou itens dos dados depois de publicar o jogo.

Salvamentos de versões anteriores do formato (de 1 a 5) ainda são lidos.

## Sem arquivos

Para a nuvem ou um console com as suas próprias APIs, trabalhe com strings:

```python
texto = game.save_service.serialize(state)
retomada = game.save_service.deserialize_state(texto)
```

Exemplos: `save_service_example`, `save_slots_example`, `game_state_example`.

A seguir: [9. O seu conteúdo](09-your-content.md)
