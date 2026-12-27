# Relógio da pausa e do reinício

O laboratório começa em execução. Pausar ou retomar descarta a medição do
quadro onde o controle aconteceu, porque ela começou antes da ação. A pausa
mantém o resto de passo já acumulado, mas não acumula tempo novo. Reiniciar
retoma a execução, descarta o resto e também ignora a medição daquele quadro,
mesmo se estava pausado ou se mais de um controle aconteceu no mesmo quadro.
O próximo quadro volta a consumir tempo normalmente, com o mesmo passo fixo
de 1/120 s e limite de 0,10 s por quadro.

A perda de foco aciona a pausa idempotente: múltiplos eventos, inclusive durante
uma pausa manual, nunca retomam o laboratório. Recuperar o foco não retoma
automaticamente; Espaço retoma e R inicia um novo cenário. A repetição
automática de teclas fica desativada, e fechar a janela interrompe o loop antes
de atualizar ou desenhar outro quadro. O comportamento do relógio é testado
sem dependência do ambiente gráfico. Os eventos e a configuração de teclado
seguem a [documentação SFML 3](https://www.sfml-dev.org/tutorials/3.0/window/events/)
e a [referência de janela](https://www.sfml-dev.org/documentation/3.0.2/classsf_1_1WindowBase.html).

O título deve refletir a pausa/retomada já no quadro em que o estado muda,
mostrando a ação disponível na tecla Espaço. O primeiro quadro também atualiza
o título; sem mudança de pausa, a frequência permanece uma vez a cada 30
quadros. A política é testável isoladamente em `window-title-tests`.
