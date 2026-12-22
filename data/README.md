# Dados das bandeiras

Esta pasta contém os dados partilhados por todas as plataformas:

- `countries.csv`: código ISO 3166-1 e nome em inglês;
- `flags/`: uma imagem PNG por código, com o nome `<codigo>.png`.

As imagens e nomes foram adaptados a partir de
[hampusborgos/country-flags](https://github.com/hampusborgos/country-flags).
Verifica a licença desse projeto e as licenças das imagens antes de publicar
uma distribuição deste repositório.

O ficheiro CSV tem uma linha por referência e 255 linhas no estado atual.
Cada código do CSV deve existir em `flags/` como `<codigo>.png`, sem
duplicados.
