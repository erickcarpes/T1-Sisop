# 09 — SJF e Round Robin explicados com o "cozinheiro"

> Mesma analogia da base: **CPU = cozinheiro único**; **processo = pedido**; **burst = tempo de preparo**.

---

## SJF — "faça primeiro o prato mais rápido"

**Regra:** entre os pedidos que **já chegaram** e ainda não foram feitos, escolha o de **menor tempo de preparo** e faça-o **até o fim** (não preemptivo).

⚠️ A pegadinha: não é "o menor burst de todos", é **o menor burst entre os que já chegaram**.

### Pedidos
| Pedido | Chega em | Preparo (burst) |
|---|---|---|
| P1 | 0 | 7 |
| P2 | 2 | 4 |
| P3 | 4 | 1 |
| P4 | 5 | 4 |

### Passo a passo (pense como o cozinheiro)
- **t=0:** na bancada só tem **P1**. Sem escolha → começa P1. Vai até **t=7**.
- **t=7:** agora chegaram P2(4), P3(1), P4(4). O **mais rápido é P3 (1)** → faz P3 de **7 a 8**.
- **t=8:** sobram P2(4) e P4(4), empate → **P2**, de **8 a 12**.
- **t=12:** **P4**, de **12 a 16**.

```
P1      | P3 | P2   | P4
0       7  8  12    16
```

### Cálculos (com chegadas: `espera = conclusão − chegada − burst`)
| Pedido | Chega | Burst | Conclusão | Espera |
|---|---|---|---|---|
| P1 | 0 | 7 | 7 | 0 |
| P2 | 2 | 4 | 12 | 6 |
| P3 | 4 | 1 | 8 | 3 |
| P4 | 5 | 4 | 16 | 7 |

**Espera média = (0+6+3+7)/4 = 16/4 = 4.**

### Por que SJF é "ótimo"?
Intuição: fazer os **curtos primeiro** empurra **pouco** os outros; fazer um **longo primeiro** faz todo mundo esperar muito. Trocar um longo na frente por um curto **reduz a soma das esperas**. Por isso SJF minimiza a **espera média** — mas precisa **estimar** o burst e pode **starvar** jobs longos.

---

## Round Robin — "todo mundo tem um tempo máximo na panela"

**Regra:** fila circular. Cada pedido pode rodar no máximo **q** unidades (o **quantum**). Se não terminou, **volta pro fim da fila**. Quem terminar antes, sai.

### Pedidos (todos chegam em t=0, para focar na rotação)
P1 = 5, P2 = 3, P3 = 1, **q = 2**. Fila inicial: **P1, P2, P3**.

### Passo a passo (pense como a fila andando)
- **t=0→2:** P1 roda 2 (sobram 3). Volta pro fim → fila: **P2, P3, P1**.
- **t=2→4:** P2 roda 2 (sobram 1). Fila: **P3, P1, P2**.
- **t=4→5:** P3 roda 1 e **termina** (preparo era 1) — não volta. Fila: **P1, P2**.
- **t=5→7:** P1 roda 2 (sobra 1). Fila: **P2, P1**.
- **t=7→8:** P2 roda 1 e **termina**. Fila: **P1**.
- **t=8→9:** P1 roda 1 e **termina**. Fila vazia.

```
P1 | P2 | P3 | P1 | P2 | P1
0  2  4  5  7  8  9
```

### Cálculos
| Pedido | Chega | Burst | 1º acesso | Conclusão | Espera | Resposta |
|---|---|---|---|---|---|---|
| P1 | 0 | 5 | 0 | 9 | 4 | 0 |
| P2 | 0 | 3 | 2 | 8 | 5 | 2 |
| P3 | 0 | 1 | 4 | 5 | 4 | 4 |

- **Espera média = (4+5+4)/3 = 13/3 ≈ 4,33.**
- **Resposta média = (0+2+4)/3 = 2.**

### Intuição do RR
- Todo mundo **recebe a CPU em intervalos curtos** → **resposta** excelente (ninguém espera muito para começar). Ideal para **sistemas interativos**.
- Jobs longos são **fatiados** → **turnaround** pior.
- **Quantum**: muito pequeno = muitas trocas (overhead); muito grande = vira **FCFS**. (`q → ∞ ⇒ RR ≈ FCFS`.)

⚠️ Detalhe com chegadas: pedidos que **chegam durante o quantum** entram na fila **antes** da reentrada do processo preemptado.

---

## Comparando os dois (o "quem vence em quê")
| | SJF | Round Robin |
|---|---|---|
| Preemptivo? | Não | Sim |
| Ganha em | **espera média** | **resposta** (interatividade) |
| Perde em | starvation de longos / estimar burst | turnaround de longos / overhead |
| Uso típico | batch | tempo compartilhado |
