# Engenharia reversa e estudo — Physics Lab Playground

## Objetivo e fluxo

Laboratório gráfico de gravidade, colisões e trajetórias. src/main.cpp prepara a simulação gráfica e pausa o relógio ao perder foco, physics.hpp mantém o mundo, e src/physics reúne análise, amostragem e regras em Python.

**Tecnologias identificadas** · Python, C++.

**Revisão de referência** · `863818f7df4d`.

## Mapa do código

| Caminho | Papel de leitura | Símbolos selecionados |
| --- | --- | --- |
| [core.py](../core.py) | Implementação | `finite`, `Body`, `Body.__post_init__`, `World`, `World.reset`, `World.pause`, `World.step` |
| [src/main.cpp](../src/main.cpp) | Ponto de leitura para entrada ou composição | `populate` |
| [src/simulation_clock.hpp](../src/simulation_clock.hpp) | Relógio independente de SFML | `pause`, `toggle_pause`, `reset`, `advance` |
| [src/physics.hpp](../src/physics.hpp) | Implementação | `lab`, `Vec2`, `Ball`, `PhysicsWorld`, `add_ball`, `set_gravity`, `clear`, `step` |
| [src/physics/analysis.py](../src/physics/analysis.py) | Implementação | `TrajectoryPoint`, `TrajectoryPoint.__post_init__`, `TrajectorySummary`, `_validate_points`, `sample_motion`, `sample_force_schedule`, `trajectory_summary`, `interpolate_point`, `crossing_times` |
| [src/physics/collision.py](../src/physics/collision.py) | Implementação | `Circle`, `Circle.__post_init__`, `overlaps`, `_contact_normal`, `_validate_restitution`, `resolve_velocity`, `resolve_contact` |
| [src/physics/forces.py](../src/physics/forces.py) | Implementação | `_nonnegative`, `UniformField`, `UniformField.__post_init__`, `UniformField.force_on`, `UniformField.potential_energy`, `SpringLink`, `SpringLink.__post_init__`, `spring_pair_force`, `spring_potential_energy` |
| [src/physics/motion.py](../src/physics/motion.py) | Implementação | `Body2D`, `Body2D.__post_init__`, `Body2D.momentum`, `Body2D.kinetic_energy`, `_validate_step`, `step`, `step_with_drag`, `step_many`, `total_momentum` |
| [src/physics/vector2.py](../src/physics/vector2.py) | Implementação | `Vector2`, `Vector2.__post_init__`, `Vector2.__add__`, `Vector2.__sub__`, `Vector2.__neg__`, `Vector2.__mul__`, `Vector2.__truediv__`, `Vector2.dot`, `Vector2.cross` |
| [src/physics/world.py](../src/physics/world.py) | Implementação | `Bounds2D`, `Bounds2D.__post_init__`, `Bounds2D.fits`, `WorldSettings`, `WorldSettings.__post_init__`, `WorldSnapshot`, `WorldSnapshot.__post_init__`, `WorldMetrics`, `WorldMetrics.mechanical_energy`, `simulate_world` (histórico limitado) |

## Roteiro de estudo e desenvolvimento

1. Comece pelo fluxo descrito acima e localize seus pontos de entrada no mapa. Acompanhe uma entrada válida até a transformação ou a resposta.
2. Abra um teste relacionado ao fluxo e descreva qual regra ele protege. Compare o tratamento esperado para entradas válidas, inválidas e nos limites.
3. Ao adicionar uma regra, determine qual módulo controla o dado e cubra o caso nesse nível. Em seguida, confira o efeito no comando, na API ou na interface de entrada.

**Pergunta de entrevista**

Como verificar conservação e estabilidade quando o tamanho dos passos de tempo muda?

## Testes versionados

Arquivos para começar a leitura dos cenários de teste: [tests/physics_test.cpp](../tests/physics_test.cpp), [tests/test_analysis.py](../tests/test_analysis.py), [tests/test_collision.py](../tests/test_collision.py), [tests/test_contact_resolution.py](../tests/test_contact_resolution.py), [tests/test_core.py](../tests/test_core.py), [tests/test_forces.py](../tests/test_forces.py), [tests/test_motion.py](../tests/test_motion.py).

Os comandos e versões de runtime usados no CI ficam em [.github/workflows/ci.yml](../.github/workflows/ci.yml), [.github/workflows/python-physics.yml](../.github/workflows/python-physics.yml), [.github/workflows/sfml-laboratory.yml](../.github/workflows/sfml-laboratory.yml).

[Voltar ao README](../README.md).
