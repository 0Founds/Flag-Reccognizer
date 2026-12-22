# Como funciona o reconhecedor

## Entrada

O programa obtém uma imagem por:

1. captura de todo o ecrã;
2. ficheiro local;
3. retângulo selecionado pelo utilizador.

## Comparação

Cada bandeira é comparada com a área selecionada usando `cv::matchTemplate` e
`TM_CCOEFF_NORMED`. O código experimenta várias larguras reduzidas da imagem de
referência, preservando o seu rácio de aspeto.

A pontuação do melhor encaixe encontrada para cada referência é usada para
ordenar os resultados. São devolvidas as primeiras hipóteses configuradas com
`--top`; o valor padrão é 3.

## Limitações

O algoritmo mede padrões locais de cor e forma, mas não compreende símbolos,
brasões ou significado. Por isso:

- bandeiras quase idênticas podem trocar de posição;
- fundos ocupados perto da seleção podem reduzir a pontuação;
- diferenças de brilho, escala e compressão podem afetar o resultado;
- a pontuação não é uma probabilidade;
- uma seleção apertada à volta da bandeira normalmente melhora os resultados.

## Próximas melhorias recomendadas

1. Mostrar a pontuação e indicar quando o resultado é incerto.
2. Remover ou mascarar o fundo da seleção.
3. Adicionar correspondência de contornos e características internas.
4. Usar uma base de dados aumentada com ruído, escala e recortes.
5. Treinar um classificador pequeno se houver dados de teste representativos.
