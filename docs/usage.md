# Utilização da linha de comandos

Os executáveis Linux e Windows aceitam a mesma interface.

## Executar com captura de ecrã

```text
flag_recognizer
```

O programa tira uma captura de todo o ecrã e abre uma janela para selecionares
o retângulo da bandeira.

## Usar uma imagem local

```text
flag_recognizer --image caminho/para/imagem.png
```

Para usar a imagem inteira sem abrir a janela de seleção:

```text
flag_recognizer --image caminho/para/imagem.png --no-select --no-gui
```

## Usar um retângulo

```text
flag_recognizer --image imagem.png --rect x,y,w,h --no-gui
```

`x,y,w,h` são as coordenadas e dimensões da área da bandeira na imagem
original.

## Opções

| Opção | Descrição |
|---|---|
| `--image <ficheiro>` | Usa uma imagem em vez de capturar o ecrã |
| `--no-select` | Usa toda a imagem como área de pesquisa |
| `--rect x,y,w,h` | Usa um retângulo explícito |
| `--no-gui` | Não abre janelas; exige `--no-select` ou `--rect` |
| `--data <pasta>` | Altera a pasta base dos dados |
| `--top <N>` | Define quantas hipóteses são mostradas |
| `--list` | Lista o número de bandeiras disponíveis |
| `--help` | Mostra a ajuda |
