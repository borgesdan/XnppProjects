<p align="left">
<img src="imgs/print.png" alt="Resultado esperado">
</p>

# Sobre
Esse é um projeto básico que exibe uma janela padrão do XNA com fundo de cor CornflowerBlue,
com a classe Game1 e seus métodos Initialize(), Load(), Update() e Draw().

A classe Game1 contém dois campos, SpriteBatch e GraphicsDeviceManager, que é inicializado no construtor
de Game1 com diferença do XNA no número dos argumentos. SpriteBatch é criado em LoadContent, espera uma referência
a um objeto GraphicsDevice, como no XNA, e usamos a função da classe base GraphicsDevice(), que retorna um ponteiro.

O objeto `game1` está dentro de chaves para ser destruído assim que sair do escopo, útil para verificação de destrutores
no debug.

```
{
	auto game1 = Game1();
	game1.Run();
}
```
