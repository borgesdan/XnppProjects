<p align="left">
<img src="imgs/print.png" alt="Resultado esperado">
</p>

# Exemplo de Billboard

Esse projeto reproduz o projeto de exemplo Billboard do XNA 4.0. O projeto original
utilizava um processador personalizado para o geração de conteúdo. Reproduzimos aqui
adicionando um subprojeto `billboard-content-cli`, com os códigos em `ContentPipeline`
contendo o `main.cpp` e a classe `VegetationProcessor`.
Extendemos o pipeline do xnpp utilizando esse subprojeto, como normalmente era feito no XNA.
Para isso, no arquivo gerenciador dos conteúdos adicionamos `"Processor": "VegetationProcessor"` ao
arquivo `landscape.x`. Ao executar o projeto obtemos um terreno preenchido com vegetação,
árvores e alguns gatos. A descrição a seguir é da descrição contida no projeto original do XNA 4.0.

## Tutorial e explicações do projeto original

Este exemplo demonstra como renderizar com eficiência grandes
quantidades de sprites *billboard*.

Um *billboard* é uma técnica que permite simular objetos complexos sem
precisar renderizar um modelo 3D completo. A ideia é renderizar um
sprite 2D no local em que o objeto 3D estaria, aplicando a ele uma
textura com a imagem do objeto. Quando o jogador se movimenta ao redor
do objeto para observá-lo de outra direção, o sprite é rotacionado para
ficar sempre voltado para a câmera. Dessa forma, o jogador nunca o vê de
perfil (*edge-on*) e não percebe que se trata apenas de uma imagem 2D.

Como esta implementação de billboard é executada inteiramente no *vertex
shader*, ela não adiciona carga à CPU em comparação com a renderização
de geometria estática convencional. Isso torna viável renderizar
quantidades muito grandes de billboards mantendo uma boa taxa de quadros
por segundo.

## Controles do exemplo

Este exemplo utiliza os seguintes controles de teclado e de controle
(gamepad).

| Ação | Teclado | Controle (gamepad) |
|------|---------|--------------------|  
|Rotacionar a câmera| Setas |Analógico direito|                               
|Movimentar a câmera| W e S|Analógico esquerdo|
|Deslocamento lateral| A e D| --- |    
|Redefinir a câmera|R|---|                       
|Sair| ESC ou ALT+F4| BACK |
  

## Como o exemplo funciona

O `VegetationProcessor` recebe uma malha simples de terreno e cria
aleatoriamente polígonos billboard espalhados por sua superfície. Esses
novos polígonos são configurados para serem renderizados usando o efeito
`Xna::Pipeline::EffectMaterialContent`, e diferentes texturas e tamanhos de billboard são
selecionados aleatoriamente.

No *vertex shader*, o efeito de billboard calcula as posições dos
vértices analisando a matriz de visualização (*view matrix*), garantindo
que o sprite esteja sempre voltado para a câmera. Ele também utiliza um
número aleatório específico para cada billboard, fazendo com que cada um
tenha um formato ligeiramente diferente. Além disso, as texturas são
espelhadas aleatoriamente em metade dos billboards, acrescentando
variedade ao resultado.

Por fim, o shader utiliza um padrão de onda senoidal para movimentar os
dois vértices superiores de cada billboard, simulando o efeito do vento
sobre a vegetação. A intensidade desse movimento é controlada por um
parâmetro do efeito. Assim, alguns tipos de billboard podem balançar
mais do que outros ou permanecer completamente imóveis.

A iluminação dos billboards é calculada usando a normal da geometria do
terreno subjacente. Isso significa que a vegetação ficará mais clara ou
mais escura dependendo da inclinação da encosta onde está posicionada,
mantendo sempre uma iluminação coerente com a superfície do terreno. Em
uma engine de terreno mais sofisticada, seria possível fazer cada
billboard consultar a textura do terreno para obter automaticamente uma
cor apropriada com base no solo abaixo dele.

Os billboards são renderizados em duas passagens, utilizando diferentes
configurações de teste alfa (*alpha test*) e do buffer de profundidade
(*depth buffer*). Essa técnica permite obter uma ordenação de
profundidade quase correta para sprites com mistura alfa (*alpha
blending*), sem exigir que eles sejam previamente ordenados pela CPU. Os
comentários do método `BillboardGame.Draw` explicam essa técnica em
detalhes.

