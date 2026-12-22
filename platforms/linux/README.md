# flag_recognizer

Programa em C++ que tira um screenshot do ecrã, deixa-te selecionar a
bandeira com o rato, e diz o nome do país em inglês.

Base de dados incluída: **255 bandeiras** (todos os países/territórios com
código ISO 3166-1, incluindo casos como Kosovo e as "nações" da Grã-Bretanha),
com imagens e nomes de domínio público retirados de
[hampusborgos/country-flags](https://github.com/hampusborgos/country-flags).

## Como funciona

1. `grim` (Wayland) ou `maim`/`scrot`/`import` (X11) tiram um screenshot de
   todo o ecrã.
2. O programa abre uma janela (OpenCV) e deixas-te arrastar um retângulo à
   volta da bandeira.
3. Essa seleção é comparada com as 255 bandeiras de referência: para cada
   bandeira, experimentamos várias escalas e procuramos (com
   `cv::matchTemplate`) onde é que ela melhor encaixa dentro da tua seleção.
   A bandeira com melhor encaixe é o resultado.

Isto **não é um modelo de IA/machine learning** — é comparação direta de
padrão de cor e forma. Funciona bem na prática (tolera alguma margem à volta
da bandeira e algum fundo atrás dela), mas tem limites, ver abaixo.

## Dependências

- CMake ≥ 3.10, um compilador C++17
- OpenCV (módulos core, imgproc, imgcodecs, **highgui** — este último
  precisa de suporte GTK ou Qt para a janela de seleção funcionar)
- Uma ferramenta de screenshot para o teu *display server*:
  - **Wayland**: `grim` — confirmado a funcionar no **niri**, e também em
    Sway, Hyprland, River, Wayfire (qualquer compositor com o protocolo
    `zwlr_screencopy_manager_v1`)
  - **X11**: `maim`, `scrot`, ou `import` (ImageMagick) — o programa tenta
    por esta ordem

### CachyOS / Arch (pacman)

```sh
sudo pacman -S cmake opencv grim          # Wayland/niri
# ou, em X11:
sudo pacman -S cmake opencv maim
```

(O pacote `opencv` do Arch já vem com o módulo `highgui`; se a janela de
seleção não aparecer, confirma com `pacman -Qi opencv` se tens suporte GTK.)

### Void Linux (xbps)

```sh
sudo xbps-install -S cmake opencv opencv-devel grim   # ou maim/scrot em X11
```

### Gentoo (portage)

```sh
sudo emerge media-libs/opencv media-gfx/grim
```

Nomes de pacotes podem variar um pouco entre versões/repos — se algum não
existir, procura com `xbps-query -Rs <nome>` / `emerge --search <nome>` /
`pacman -Ss <nome>`.

## Compilar

```sh
cmake -S platforms/linux -B build/linux
cmake --build build/linux -j
```

Executa os comandos a partir da raiz do repositório. A compilação copia
automaticamente a pasta partilhada `data/` para junto do executável.

## Usar

```sh
cd build/linux
./flag_recognizer
```

Tira o screenshot, abre a janela de seleção (arrasta um retângulo à volta
da bandeira e carrega ENTER), e imprime o país.

Outras opções úteis:

```sh
./flag_recognizer --image foto.png        # usa um ficheiro em vez de screenshot
./flag_recognizer --image foto.png --no-select   # usa a imagem toda, sem seleção
./flag_recognizer --list                  # lista quantas bandeiras há na base de dados
./flag_recognizer --help                  # todas as opções
```

## Limitações conhecidas

- **Bandeiras muito parecidas confundem-se facilmente**, porque o método só
  olha para cor/forma: por exemplo a Indonésia e o Mónaco (vermelho/branco
  em faixas iguais), ou a Roménia e o Chade (tricolor azul/amarelo/vermelho
  quase idêntico). O programa mostra sempre as 2ª e 3ª hipóteses mais
  prováveis (`--top`) exatamente por causa disto.
- **Fundo muito "ocupado" à volta da bandeira** (ex: muitas outras cores
  fortes bem perto dela) pode baixar a pontuação correta. Uma seleção mais
  apertada à volta da bandeira ajuda.
- Se quiseres **melhorar a precisão**, as próximas ideias que valem a pena
  tentar, por ordem de esforço: (1) deteção de contornos/formas internas
  (ex: estrelas, cruzes, brasões) em vez de só cor; (2) *feature matching*
  (ORB/SIFT) para emblemas; (3) treinar um classificador pequeno (ex: uma
  CNN simples) com as 255 imagens de referência com data augmentation
  (rotação ligeira, ruído, recortes aleatórios) para generalizar melhor a
  fotos/screenshots reais.

## Notas de teste

Foi compilado e testado neste ambiente com OpenCV 4.6 (self-match exato em
várias bandeiras, e também bandeiras coladas sobre fundos cinzentos/ruidosos
com margens assimétricas, para simular uma seleção imperfeita). A
**captura de ecrã ao vivo e a janela de seleção interativa não foram
testadas aqui** (este ambiente não tem ecrã) — testa essa parte na tua
própria máquina.
