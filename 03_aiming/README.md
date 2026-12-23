<p align="left">
<img src="imgs/print.png" alt="Resultado esperado">
</p>

# Sobre

Este projeto demonstra como:

- Movimentar um gato na tela.
- Fazer um holofote apontar gradualmente para o gato.
- Desenhar o gato e o efeito luminoso com SpriteBatch.

O gato pode ser controlado por:

- Teclado.
- GamePad
- Clique do mouse.

O movimento é convertido em um vetor normalizado e multiplicado por CatSpeed, de 10 pixels por quadro, limitada aos limites da janela.
Ao clicar com o mouse, o jogo calcula a direção até o ponto clicado e desacelera o gato ao aproximar-se dele.

Em Update, o projeto chama a função TurnToFace que:

- Calcula o vetor entre o holofote e o gato.
- Usa Math.Atan2(y, x) para obter o ângulo desejado.
- Calcula a diferença entre o ângulo atual e o desejado.
- Limita essa diferença a 0.025 radianos por atualização.
- Normaliza o ângulo entre -Pi e Pi.
- Assim, o holofote vira suavemente, em vez de apontar instantaneamente.