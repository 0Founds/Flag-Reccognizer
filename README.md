# Flag-Reccognizer

<div align="center">

**Um reconhecedor de bandeiras de países e territórios feito em C++.**

Identifica bandeiras a partir de uma captura de ecrã ou de uma imagem local,
comparando a seleção com uma base de dados incluída no projeto.

</div>

## Sobre o projeto

O **Flag-Reccognizer** é um projeto para detetar e comparar bandeiras através
da imagem. Cada versão é organizada para o seu sistema operativo e utiliza
técnicas de processamento de imagem para encontrar a correspondência mais
próxima.

> ⚠️ Este projeto ainda está em desenvolvimento. A implementação Linux já está
> disponível; a versão Windows ainda não está incluída.

## Funcionalidades

- Base de dados com **255 bandeiras**
- Suporte para países e territórios com código ISO 3166-1
- Reconhecimento a partir de:
  - captura de ecrã;
  - ficheiro de imagem local.
- Seleção interativa da bandeira
- Apresentação das melhores correspondências
- Implementação em C++17 com OpenCV

## Plataformas

| Plataforma | Estado | Localização |
|---|---|---|
| Linux | Disponível | [`Linux/flag_recognizer/`](Linux/flag_recognizer/) |
| Windows | Por adicionar | [`Windows/`](Windows/) |

## Como funciona

1. O programa obtém uma imagem através de uma captura de ecrã ou de um ficheiro.
2. Quando necessário, o utilizador seleciona a área que contém a bandeira.
3. A seleção é comparada com as bandeiras de referência em várias escalas.
4. O algoritmo devolve o país ou território com melhor correspondência.

No Linux, a correspondência é feita com `cv::matchTemplate`, do OpenCV. Não
usa inteligência artificial nem aprendizagem automática.

## Começar no Linux

Os requisitos, instruções de compilação e exemplos de utilização estão
documentados na versão Linux:

- [Instruções de instalação e utilização](Linux/flag_recognizer/README.md)

## Estrutura do projeto

```text
Flag-Reccognizer/
├── Linux/
│   └── flag_recognizer/
│       ├── data/       # Bandeiras e nomes dos países
│       ├── src/        # Código-fonte C++
│       └── CMakeLists.txt
└── Windows/            # Versão Windows em desenvolvimento
```

## Fonte das bandeiras

A base de dados inclui imagens e nomes obtidos do projeto
[hampusborgos/country-flags](https://github.com/hampusborgos/country-flags),
compilados no projeto no formato necessário para o reconhecedor.

## Contribuir

Contribuições são bem-vindas. Podes contribuir com melhorias no algoritmo,
suporte para novas plataformas, correções de bugs ou expansão da documentação.

Para participar:

1. Faz um *fork* do projeto.
2. Cria uma *branch* para a tua alteração.
3. Submete um *pull request* com uma descrição clara.
