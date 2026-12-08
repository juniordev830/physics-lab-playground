# Relógio da pausa e do reinício

O laboratório começa em execução. Pausar ou retomar descarta a medição do
quadro onde o controle aconteceu, porque ela começou antes da ação. A pausa
mantém o resto de passo já acumulado, mas não acumula tempo novo. Reiniciar
retoma a execução, descarta o resto e também ignora a medição daquele quadro,
mesmo se estava pausado ou se mais de um controle aconteceu no mesmo quadro.
O próximo quadro volta a consumir tempo normalmente, com o mesmo passo fixo
de 1/120 s e limite de 0,10 s por quadro.
