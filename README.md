# Flag-Reccognizer

Reconhecedor de bandeiras de países e territórios escrito em C++17 e OpenCV.

O programa recebe uma captura de ecrã ou uma imagem local, permite selecionar
a bandeira e apresenta as correspondências mais próximas. Este projeto não usa
inteligência artificial nem aprendizagem automática.

## Estado

| Plataforma | Estado | Começar |
|---|---|---|
| Linux | Disponível | [`platforms/linux/README.md`](platforms/linux/README.md) |
| Windows | Disponível em desenvolvimento | [`platforms/windows/README.md`](platforms/windows/README.md) |

## Funcionalidades

- 255 bandeiras partilhadas por todas as plataformas;
- códigos ISO 3166-1 e nomes dos países ou territórios;
- captura de ecrã;
- imagem local;
- seleção manual da área da bandeira;
- modo não interativo para scripts;
- várias hipóteses ordenadas por pontuação.

## Estrutura

```text
Flag-Reccognizer/
├── data/                 Base partilhada
│   ├── flags/            255 imagens PNG
│   └── countries.csv     Código ISO e nome
├── platforms/
│   ├── linux/            Implementação Linux
│   └── windows/          Implementação Windows
├── docs/
│   ├── algorithm.md      Como funciona o algoritmo
│   └── usage.md          Opções da linha de comandos
└── README.md
```

## Instalação rápida no Linux

```sh
sudo pacman -S cmake opencv grim   # Arch/CachyOS
# ou usa maim/scrot em X11

cmake -S platforms/linux -B build/linux
cmake --build build/linux -j
cd build/linux
./flag_recognizer
```

Para Wayland, X11, Windows, ficheiros locais e opções completas, consulta:

- [Linux](platforms/linux/README.md)
- [Windows](platforms/windows/README.md)
- [Utilização](docs/usage.md)

## Limitações

O método compara padrões de cor e forma com `cv::matchTemplate`. Bandeiras
visualmente semelhantes podem ser confundidas. A pontuação não representa uma
confiança probabilística e o resultado correto pode não ser a primeira
hipótese. Para detalhes e ideias de melhoria, consulta
[Como funciona o algoritmo](docs/algorithm.md).

## Fonte dos dados

Imagens e nomes foram adaptados a partir de
[hampusborgos/country-flags](https://github.com/hampusborgos/country-flags).

Consulta [`data/README.md`](data/README.md) antes de redistribuir ou publicar
o projeto, especialmente para verificar as licenças aplicáveis.
