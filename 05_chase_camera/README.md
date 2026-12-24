<p align="left">
<img src="imgs/print.png" alt="Resultado esperado">
</p>

# Sobre

Este exemplo é uma conversão do projeto CameraChase do XNA 4.0 para xnpp. Segue
abaixo o texto original com a explicação do projeto.

# Exemplo de Câmera de Perseguição (Chase Camera Sample)

Neste exemplo, você pode pilotar uma nave do jogo Spacewar a partir de uma visão de câmera de perseguição em terceira pessoa. O movimento tanto da nave quanto da câmera é regido por uma física simples. Quando a nave acelera, a câmera se afasta. Quando a nave faz uma curva, a câmera atrasa um pouco no movimento para mostrar uma visão parcial do perfil da nave. Quando a nave para de se mover, a câmera desliza gradualmente de volta para o lugar.

Ao pressionar um botão, você pode comparar e contrastar a câmera baseada em mola com uma câmera rígida e de deslocamento fixo. Você notará que a câmera baseada em mola proporciona uma maior sensação de velocidade e a nave parece mais natural de controlar.

### Controles do Exemplo

Este exemplo utiliza os seguintes controles de teclado, gamepad e toque:

| Ação | Controle no Teclado (Windows) | Controle no Gamepad | Windows Phone |
| :--- | :--- | :--- | :--- |
| Direção (Steer) | SETA PARA CIMA, SETA PARA BAIXO, SETA PARA A ESQUERDA e SETA PARA A DIREITA | Analógico esquerdo | Toque (Borda da Tela) |
| Acelerar | BARRA DE ESPAÇO | Gatilho direito | Toque (Centro) |
| Ativar/desativar a mola da câmera | **A** | **A** | Toque (Canto Superior Esquerdo) |
| Sair do exemplo | ESC ou ALT+F4 | **BACK** | **BACK** |

---

## Como o Exemplo Funciona

As três classes neste exemplo são `ChaseCameraGame`, `ChaseCamera` e `Ship`. A classe do jogo demonstra o padrão de uso para a classe `ChaseCamera`. A classe `ChaseCamera` implementa o comportamento físico e pode ser facilmente reutilizada como está em seus próprios jogos. A classe `Ship` existe apenas para que haja algo para perseguir.

### Usando a Classe ChaseCamera

Durante a inicialização, o jogo cria um objeto `Ship` e um `ChaseCamera`. A câmera é inicializada com valores que não mudarão ao longo do exemplo, como a distância dos planos próximo e distante (*near* e *far planes*). Nesse ponto, o posicionamento da câmera também é definido. As propriedades **DesiredPositionOffset** e **LookAtOffset** determinam o local de repouso da câmera, bem como o ponto para o qual ela olhará. Ambos os valores são relativos à posição da câmera e são especificados no espaço do objeto (*object space*). Isso significa que um deslocamento de `(0, 1, 1)` ficará uma unidade atrás e uma unidade acima do objeto perseguido, independentemente da direção para a qual o objeto e a câmera estejam voltados.

Toda vez que a nave se move (uma vez na inicialização e durante cada quadro), a câmera deve ser informada sobre os novos alvos a perseguir. Isso é feito pelo método **UpdateCameraChaseTarget** do jogo, que simplesmente copia os vetores de posição, direção e "para cima" (*up*) da nave para as propriedades apropriadas do objeto `ChaseCamera`.

Assim que os novos alvos de perseguição são definidos, o método **Update** da câmera é chamado para aplicar a lógica de física. O método **Update** também atualiza as matrizes de visualização (*view*) e projeção (*projection*) da câmera, que devem ser usadas ao desenhar a cena.

### Entendendo a Implementação da Classe ChaseCamera

À primeira vista, a classe `ChaseCamera` tem muitas propriedades, o que pode ser bastante intimidador. A figura a seguir, que mapeia as propriedades principais, pode parecer igualmente intimidadora, mas depois de estudá-la cuidadosamente, você verá que o comportamento da câmera é menos misterioso.

Essas propriedades são descritas em detalhes em seus comentários associados. Tome cuidado especial para entender qual sistema de coordenadas ou unidades cada uma das propriedades utiliza.

Observe que a câmera está presa a uma mola ancorada na posição desejada (que é um deslocamento a partir da posição de perseguição). Essa mola puxa a câmera em direção à posição desejada. Quando a nave para, a mola consequentemente traz a câmera ao repouso também. O comportamento exato da mola depende tanto da rigidez (*stiffness*) e do amortecimento (*damping*) da mola quanto da massa, posição e velocidade da câmera.

### Física de Mola

Quando você estica ou comprime uma mola, ela exerce uma força nos corpos presos a ela que é diretamente proporcional ao alongamento ou compressão da mola. Essa força atua na direção oposta ao alongamento ou compressão. Você pode representar o deslocamento da posição de repouso como um vetor que se origina na posição atual da câmera e se estende até a posição desejada da câmera:

```csharp
Vector3 stretch = position - desiredPosition;
```

Você calcula a força da mola usando a Lei de Hooke, que formaliza a proporção direta entre o alongamento de uma mola e a força que ela exerce. Faça isso usando um coeficiente que representa a rigidez (*stiffness*) da mola. Como a força da mola atua na direção oposta ao alongamento, esse coeficiente de rigidez é negado:

```csharp
Vector3 force = -stiffness * stretch;
```

Dada apenas essa força na ausência de resistência do ar, atrito interno e outras forças que atuam contra um objeto em movimento, uma mola alongada oscilaria infinitamente. Para combater esse comportamento, uma força de amortecimento linear simples (*damping*) é empregada no cálculo da força. O cálculo é estendido para o seguinte:

```csharp
Vector3 force = -stiffness * stretch - damping * velocity;
```

Depois de calcular a força, você a aplica ao corpo calculando a aceleração usando a segunda lei de movimento de Newton. Em seguida, você integra a aceleração para obter a velocidade e integra a velocidade para identificar a nova posição da câmera. Este exemplo usa a integração de Euler simplesmente multiplicando pelo tempo decorrido (*elapsed time*):

```csharp
// Aplicar aceleração
Vector3 acceleration = force / mass;
velocity += acceleration * elapsed;

// Aplicar velocidade
position += velocity * elapsed;
```