# flag_recognizer

Programa em C++ que tira um screenshot do ecrã, deixa-te selecionar a
bandeira com o rato, e diz o nome do país em inglês.

Base de dados incluída: **255 bandeiras** (todos os países/territórios com
código ISO 3166-1, incluindo casos como Kosovo e as "nações" da Grã-Bretanha),
com imagens e nomes de domínio público retirados de
[hampusborgos/country-flags](https://github.com/hampusborgos/country-flags).

## Como funciona

1. O programa captura um screenshot de todo o ecrã usando a API nativa do
   Windows (GDI, `BitBlt`) — não precisa de nenhuma ferramenta externa.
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

- CMake ≥ 3.10
- Visual Studio 2019 ou 2022 (com o workload "Desktop development with C++"),
  ou o compilador MSVC sozinho com as *Build Tools for Visual Studio*
- OpenCV (módulos core, imgproc, imgcodecs, **highgui**), instalado via
  [vcpkg](https://github.com/microsoft/vcpkg)
- Não é preciso nenhuma ferramenta de screenshot externa — a captura é feita
  diretamente pelo programa através da API do Windows

### Instalar o OpenCV com vcpkg

```powershell
git clone https://github.com/microsoft/vcpkg.git
cd vcpkg
.\bootstrap-vcpkg.bat
.\vcpkg install opencv:x64-windows
```

(Se preferires, também podes instalar um pacote OpenCV pré-compilado, mas o
vcpkg garante que o `highgui` vem com suporte de janela já ativo.)

## Compilar

Num **Developer PowerShell for VS** (ou com o `vcpkg` integrado):

```powershell
cmake -S platforms/windows -B build/windows `
  -DCMAKE_TOOLCHAIN_FILE=C:/caminho/para/vcpkg/scripts/buildsystems/vcpkg.cmake
cmake --build build/windows --config Release
```

Ajusta `C:/caminho/para/vcpkg` ao local onde clonaste o vcpkg.

Executa os comandos a partir da raiz do repositório. A compilação copia
automaticamente a pasta partilhada `data/` para `build/windows/Release/data/`.
O executável fica em `build/windows/Release/flag_recognizer.exe`.

## Usar

```powershell
cd build/windows/Release
.\flag_recognizer.exe
```

Tira o screenshot, abre a janela de seleção (arrasta um retângulo à volta
da bandeira e carrega ENTER), e imprime o país.

Outras opções úteis:

```powershell
.\flag_recognizer.exe --image foto.png        # usa um ficheiro em vez de screenshot
.\flag_recognizer.exe --image foto.png --no-select   # usa a imagem toda, sem seleção
.\flag_recognizer.exe --list                  # lista quantas bandeiras há na base de dados
.\flag_recognizer.exe --help                  # todas as opções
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
- Em sistemas com **escalonamento de ecrã (DPI scaling)** ativado no Windows,
  a captura pode sair com uma resolução diferente da esperada — se notares
  isso, experimenta desativar o escalonamento para a aplicação (Propriedades
  do `.exe` → Compatibilidade → Alterar definições de PPP elevado).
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
