# 13. O editor de dados

[Italiano](../../../../it/porting/python/guide/13-data-editor.md) · [English](../../../../en/porting/python/guide/13-data-editor.md) · [Français](../../../../fr/porting/python/guide/13-data-editor.md) · [Español](../../../../es/porting/python/guide/13-data-editor.md) · [Deutsch](../../../../de/porting/python/guide/13-data-editor.md) · [日本語](../../../../ja/porting/python/guide/13-data-editor.md) · [简体中文](../../../../zh/porting/python/guide/13-data-editor.md)

`pokelib_editor` é uma ferramenta desktop em Qt para modificar os dados do jogo sem mexer no JSON. Fica em `tools/editor/` e não faz parte da biblioteca: um jogo nunca a linka.

## Compilar e executar

Requer Qt 6 (ou Qt 5) Widgets, por exemplo `qt6-qtbase-devel` no Fedora. Sem o Qt, o CMake o pula e todo o resto compila como sempre. `-DPOKELIB_BUILD_TOOLS=OFF` exclui a pasta `tools` inteira.

```
build/Debug/tools/editor/pokelib_editor data/
```

Passe qualquer pasta de dados: `data/` (a base, sem conteúdo de jogo), `tests/data/` (o mundo de teste completo, útil para ver como um jogo é feito) ou a pasta de override do seu jogo (`data_override_directory`). Para criar o seu jogo, parta de `data/` e adicione mapas, prédios, lojas, treinadores e missões com as páginas do editor. Sem argumento, use **File > Open data folder...**.

## Uma página por categoria

A barra lateral agrupa os dados do jeito que você pensa em um jogo. Cada categoria tem o seu formulário, construído para o que ela contém.

| Grupo | Categoria | O que a página oferece |
|--------|-----------|----------------------|
| Pokémon | **Pokémon** | Tipos, habilidades e habilidades ocultas como listas suspensas, seis estatísticas base, curva de crescimento, EVs concedidos, tabela dos golpes aprendidos (nível + golpe), evoluções (nível ou item) e onde vive (mapa, terreno, níveis, peso, hora do dia) |
| | **Moves** | Tipo, categoria, poder, precisão, PP, prioridade, alvo e uma lista de efeitos em que cada tipo mostra só os próprios campos |
| | **Abilities** | Os efeitos (bônus com pouco HP, status ao contato, imunidade a um tipo, imunidade a um status) com os seus campos |
| | **Items** | Categoria, preço, pilha, efeitos quando é usado e o que faz quando segurado |
| Pessoas | **Trainers** | Classe, sexo, IA, prêmio, uma equipe de fichas (espécie, nível, natureza, habilidade, item segurado, golpes, IVs), a mochila e as falas |
| Mundo | **Quests** | Condições, metas e recompensas |
| | **Shops** | Uma tabela de mercadoria: item e preço opcional |
| | **Buildings** | Tipo, loja, serviços, interior; uma grade **Footprint and door** e uma aba **Interior** com o mapa interno como grade de tiles |
| | **Maps** | O editor em grade (veja abaixo) |
| Regras e configurações | **World** | Posição inicial, tipos de tile, momentos do dia, flags de história, tipos de prédio, porcentagem de venda |
| | **Game limits**, **Battle rules**, **Natures**, **Growth rates** | Os números do jogo, cada um com rótulo e intervalo válido |
| | **Types** | A tabela de eficácias como matriz colorida: clique em uma célula para alternar x1, x2, x1/2, 0 |
| Textos | **Texts and languages** | Cada texto lado a lado em todos os idiomas, com filtro e botão “somente faltantes” |
| Avançado | **Raw JSON files** | Um editor em árvore para qualquer arquivo, para o que os formulários não cobrem |

Tudo o que aponta para outra coisa é uma **lista suspensa** preenchida com os seus dados: a lista de golpes mostra os seus golpes, a de mapas os seus mapas, as flags vêm das configurações do mundo. Um golpe novo aparece em todos os menus assim que você o salva.

## Novo, duplicar, excluir

Cada lista tem **New Pokémon** (ou move, item, trainer...), **Duplicate** e **Delete**.

- **New** pede um id, cria o arquivo com valores iniciais válidos e coloca o id como nome provisório em todos os idiomas, assim os textos já existem. Depois você preenche os detalhes e aperta **Save**.
- **Duplicate** copia a entidade e os seus textos com um novo id.
- **Delete** apaga o arquivo e os seus textos. A confirmação lista os outros arquivos que citam o id. Eles não são alterados; **Tools > Validate data** (`F5`) os lista.

O id de uma entidade existente é fixo: para renomeá-la, duplique e exclua.

## Os nomes junto dos dados

Cada formulário termina com **Names and texts**: um campo por idioma para o nome, a descrição da habilidade, as falas do treinador e assim por diante. São salvos em `locales/*.json` junto com a entidade, então você nunca edita à mão um arquivo de idioma.

## Mapas e prédios

O editor de mapas é uma grade com uma célula por tile.

- **Tiles**: escolha um na paleta (colorida por tipo) e clique ou arraste para pintar.
- **Prédios, treinadores, saídas**: arraste um id da paleta para a grade. O prédio é desenhado no tamanho real com a porta escurecida. Posições fora do mapa ou sobrepostas a outro prédio ou marcador são recusadas.
- **Mova** um elemento colocado arrastando-o. **Edit selected...** abre um formulário com menus de mapa, treinador, prédio e flag. **Add event marker...** coloca um id de evento; os eventos são escritos no seu jogo.
- **Map size...** redimensiona a grade. **New map** cria um mapa com uma grade caminhável.

Um prédio não tem um mapa próprio no mundo; a aba **Footprint and door** define o tamanho dele em tiles e onde fica a porta (clique em uma célula). Com a ferramenta **Paint the facade** você arrasta tiles sobre a área ocupada para desenhar como o prédio é visto de fora (`facade` no arquivo dele); **Clear facade** a remove. A fachada também é desenhada na grade do mapa. A aba **Interior** é o mapa interno como uma grade que você pinta com tiles, exatamente como qualquer outro mapa. **Create interior map** cria `maps/<prédio>_inside.json` e o conecta.

## Salvar e validar

**Edit > Undo** (`Ctrl+Z`) e **Redo** (`Ctrl+Shift+Z`) percorrem as alterações da entidade aberta (campos do formulário, grade do mapa, área ocupada e fachada), até 200 passos, enquanto você não abrir outra entidade. Os textos escritos nos campos de nomes permanecem como estão quando você desfaz. Dentro de um campo de texto, enquanto você digita, vale o desfazer do próprio campo.

**Save** grava a entidade e os seus textos. A barra lateral marca com `*` as páginas com alterações não salvas, e trocar de entidade ou fechar pede confirmação antes de descartá-las. **Tools > Validate data** (`F5`) salva e carrega a pasta inteira com o carregador da biblioteca, portanto aponta os mesmos erros, indicando o arquivo. Os arquivos mantêm a ordem das chaves, então salvar o que você não mudou o deixa idêntico.
