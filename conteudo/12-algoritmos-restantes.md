# 12 — Algoritmos de escalonamento que faltam (FCFS, SRTF, Priority, HRRN, Multinível, MLFQ)

> Já vimos **SJF** e **Round Robin** (em `09`). Aqui vão os demais, com a mesma analogia (CPU = cozinheiro único).

---

## 1. FCFS / FIFO — "ordem de chegada"

**Regra:** faz na **ordem em que chegaram**. **Não preemptivo**.

🖼️ O cozinheiro atende os pedidos rigorosamente na ordem da fila.

- **Vence em:** simplicidade.
- **Problema:** **convoy effect** — um prato **longo** na frente faz **todos os curtos** esperarem. Favorece quem usa muito a CPU (CPU-bound) e **prejudica** os interativos (I/O-bound).
- Exemplo clássico: P1=24, P2=3, P3=3 (chegam em ordem) → espera média **17**. Se a ordem fosse P2,P3,P1 → média **3**. Mesmo conjunto, resultado muito diferente só pela ordem!

---

## 2. SRTF — "SJF preemptivo"

**Regra:** a cada evento, escolhe o **menor tempo restante**. Se chega alguém com restante menor, **interrompe** o atual. **Preemptivo**.

- **Vence em:** favorecer jobs curtos (boa espera média).
- **Problema:** pode causar **starvation** de jobs longos.
- ⚠️ Lembrete de ouro: o processo interrompido **volta** com o tempo restante (a soma dos pedaços = burst).
- Ex.: P1 arr0 b7, P2 arr2 b4, P3 arr4 b1, P4 arr5 b4 → espera média **3** (SJF não preemptivo do mesmo conjunto dá 4).

---

## 3. Priority — "quem tem mais prioridade"

**Regra:** cada processo tem uma **prioridade**; o escalonador escolhe a de **maior prioridade**. Pode ser **preemptivo ou não**.

🖼️ Uma "fila VIP": quem é prioritário passa na frente.

- Convenção da aula: **menor número = maior prioridade**.
- **Problema clássico:** **starvation** das de baixa prioridade (nunca chega a vez).
- **Solução:** **aging** — aumentar **gradualmente** a prioridade de quem espera muito. Assim o "ficar esperando" por si só melhora a prioridade.

---

## 4. HRRN — "razão de resposta"

**Regra:** não preemptivo. Escolhe o de **maior razão de resposta**:
```
razão = (espera + burst) / burst = 1 + espera/burst
```
- Quem tem burst **pequeno** ganha razão alta (como SJF).
- Mas quem **espera muito** também ganha razão alta (o `espera` cresce) → **evita starvation** dos longos.
- É um **meio-termo esperto** entre SJF e FCFS.

---

## 4.5 Interativo × Batch (o que são essas "classes")

| | **Interativo** | **Batch (lote)** |
|---|---|---|
| Interage com usuário? | Sim (espera teclado/mouse/tela) | Não (roda sozinho) |
| Perfil | **I/O-bound** (bursts curtos) | **CPU-bound** (bursts longos) |
| Exemplos | editor, navegador, terminal, IDE, jogo | compilar, renderizar vídeo, script noturno, simulação |
| Métrica que importa | **response time** (1º acesso, baixa latência) | **turnaround/throughput** (só terminar) |
| Fila típica | foreground (RR) | background (FCFS) |

➡️ É por isso que FCFS prejudica o interativo (um batch longo na frente = sensação de "travou") e que existem filas separadas / MLFQ.

## 5. Multinível (Multilevel Queue) — "filas por categoria"

**Regra:** a fila de prontos é dividida em **filas separadas** por **classe** de trabalho, cada uma com **sua política**:
- **foreground/interativo** → **RR** (ex.: q=4)
- **background/batch** → **FCFS**

Entre as filas, escolhe-se:
- **prioridade fixa** (atende toda a fila de cima antes da de baixo), ou
- **time slice** (cada fila recebe uma fatia de CPU, ex.: 80% foreground / 20% background).

⚠️ Por padrão, processos **não migram** entre filas.

---

## 6. MLFQ — Multilevel **Feedback** Queue

Como o multinível, **mas o processo pode mudar de fila** com base no comportamento (feedback):
- Novos jobs começam na **fila de maior prioridade** (topo).
- Se consomem **todo o quantum**, são **rebaixados** (descem de fila).
- Se **bloqueiam cedo** (interativos), **permanecem** no topo.
- **Boost periódico** evita starvation.

É o mais próximo dos **SOs reais** (combina ideias, adapta-se). Parâmetros: nº de filas, política de cada fila, critério para subir/descer, fila de entrada.

---

## Tabela-resumo (todas juntas)
| Algoritmo | Preemptivo? | Vence em | Fraqueza |
|---|---|---|---|
| FCFS | Não | simplicidade | convoy effect |
| SJF | Não | menor espera média | estimar burst / starvation |
| SRTF | Sim | curtos | starvation |
| Priority | Ambos | prioridade explícita | starvation → **aging** |
| HRRN | Não | equilíbrio | mais cálculo |
| RR | Sim | **resposta** | overhead × quantum |
| Multinível | Ambos | separar classes | política entre filas |
| MLFQ | Sim | **adaptação** | complexidade/tuning |

## Pegadinhas
- **FCFS** favorece CPU-bound (convoy). **RR/MLFQ** ajudam os interativos.
- **SRTF preemptivo**: processo interrompido **volta** com o restante.
- **Priority**: starvation → **aging**.
- **HRRN** não starva porque o **tempo de espera conta a favor**.
- **Multinível** não migra por padrão; **MLFQ** migra (feedback).
- "Melhor algoritmo" **não existe** sem definir **carga + métrica**.
