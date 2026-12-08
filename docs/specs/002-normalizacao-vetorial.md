# Normalização de vetores 2D

A normalização descreve somente a direção de um vetor, sem depender da escala original.

- Uma diagonal com componentes grandes e finitos produz outro vetor finito de norma aproximadamente um, mesmo se a norma do vetor original não couber em um float.
- Uma diagonal com componentes subnormais mantém a direção e produz norma aproximadamente um.
- Preservar o vetor nulo e os casos usuais. Não mudar `magnitude()`, a API ou as regras da simulação.
