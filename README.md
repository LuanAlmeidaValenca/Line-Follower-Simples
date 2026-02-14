# Robô Seguidor de Linha Aranha

Este repositório contém o código-fonte e a documentação técnica de um robô autônomo seguidor de linha desenvolvido como projeto de engenharia. 

O grande diferencial deste projeto está na **mecânica de locomoção** (utilizando pernas articuladas baseadas em mecanismos *linkage* em vez de rodas) e na **solução algorítmica** adotada para superar a restrição de hardware de possuir apenas **um único sensor infravermelho**.

---

## Destaques do Projeto

* **Mecânica Articulada:** Locomoção baseada em pernas (estilo aranha), exigindo maior torque e controle de estabilidade em relação aos robôs de tração diferencial comuns.
* **Alimentação Híbrida:** Separação da lógica e da potência. O microcontrolador é alimentado por uma bateria de 9V, enquanto a Ponte H e os motores recebem carga dedicada de um pack de 6V (4 pilhas de 1.5V) para evitar queda de tensão sob alto atrito.
* **Algoritmo de Varredura Pendular com Memória:** Em vez de usar controle PID ou um zigue-zague cego, o robô memoriza o lado da última correção e executa uma varredura crescente (1T, 2T, 3T...) para reencontrar a linha geometricamente, evitando o acúmulo de erro angular e retornos em 180º.

---

##  Hardware Utilizado

**Processamento e Controle:**
* 1x Arduino UNO
* 1x Driver de Motor Ponte H L298N

**Atuadores e Sensores:**
* 2x Motores DC Dual Shaft
* 1x Sensor de Refletância Infravermelho (HW-201)

**Alimentação:**
* 1x Bateria 9V (Para o Arduino)
* 1x Suporte com 4 Pilhas AA 1.5V (Para a Ponte H)

---

## Esquema de Ligações

A comunicação entre o Arduino e a Ponte H exige o controle dos pinos de direção e das portas PWM para ajuste de velocidade.

| Componente | Pino na Placa | Pino no Arduino | Função |
| :--- | :--- | :--- | :--- |
| **Ponte H (Lado A)** | ENA | D10 (PWM) | Controle de Velocidade (Motor Esquerdo) |
| **Ponte H (Lado A)** | IN1 | D9 | Direção (Motor Esquerdo) |
| **Ponte H (Lado A)** | IN2 | D8 | Direção (Motor Esquerdo) |
| **Ponte H (Lado B)** | IN3 | D7 | Direção (Motor Direito) |
| **Ponte H (Lado B)** | IN4 | D6 | Direção (Motor Direito) |
| **Ponte H (Lado B)** | ENB | D5 (PWM) | Controle de Velocidade (Motor Direito) |
| **Sensor IR** | OUT / DO | A0 | Leitura Analógica da Linha |

---

## Como Funciona o Algoritmo?

Como o robô possui apenas um sensor, ao perder a linha preta, ele não sabe imediatamente para qual lado deve virar. Para resolver isso:

1.  **Memória de Estado:** O robô registra se a última curva bem-sucedida foi para a direita ou esquerda.
2.  **Aposta Estatística:** Ao perder a linha, ele assume que cruzou a pista devido à inércia e testa primeiro o lado oposto à última correção.
3.  **Movimento Pendular:** Para não girar em círculos, ele varre a pista abrindo o arco gradativamente. Ele vira para a esquerda por tempo $T$. Se falhar, vira para a direita por tempo $2T$ (cruzando o eixo central). Se falhar, volta para a esquerda por $3T$, e assim por diante. Isso garante uma busca simétrica e eficiente.

---

## Como Executar

1.  Faça o clone deste repositório:
    `git clone https://github.com/LuanAlmeidaValenca/Line-Follower-Simples.git`
2.  Abra o arquivo `.ino` localizado na pasta principal utilizando a **Arduino IDE**.
3.  Conecte seu Arduino UNO via cabo USB.
4.  Vá em `Ferramentas > Placa` e selecione **Arduino Uno**.
5.  Vá em `Ferramentas > Porta` e selecione a porta correspondente (COMx).
6.  Clique em **Carregar**.
7.  Ajuste a constante `LIMIAR_PRETO` no código caso a iluminação do seu ambiente ou a altura do sensor exijam calibração.

---

## Documentação Completa

Para detalhes aprofundados sobre os desafios mecânicos, calibração e propostas de trabalhos futuros, consulte o documento oficial na pasta `/docs`.
