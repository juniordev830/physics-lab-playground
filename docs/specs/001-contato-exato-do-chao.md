# Contato exato com o chão no modelo Python inicial

## Comportamento esperado

O modelo de `core.py` usa uma etapa discreta de Euler semi-implícito.
Quando o corpo está descendo e o próximo estado toca ou ultrapassa
a altura zero, a colisão é resolvida nesse mesmo passo. Não se calcula
um instante de impacto entre dois passos.

## Critérios de aceitação

- Um corpo que chega exatamente a zero descendo reage de acordo com a
  restituição, inclusive zero.
- O relógio avança pelo passo inteiro, sem acrescentar um passo para rebater.
- Um corpo no chão que já se move para cima não sofre outra colisão.
- A API, o núcleo Python multicorpos e o laboratório SFML não mudam.

Cobertura de regressão: `tests/test_core.py`.
