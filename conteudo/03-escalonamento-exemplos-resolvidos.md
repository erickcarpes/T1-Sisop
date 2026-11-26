# 03 — Escalonamento: exemplos resolvidos passo a passo

## Fórmulas (decore)
```
Turnaround = conclusão − chegada
Waiting    = turnaround − burst      (= tempo total na fila de prontos)
Response   = primeira execução − chegada
```

> **Espera × resposta (dúvida clássica):**
> - A resposta **sempre** subtrai a chegada: `resposta = 1º acesso − chegada`. Só "some" quando todos chegam em t=0.
> - Em algoritmo **não preemptivo** (sem E/S), o processo roda uma vez e até o fim ⇒ `resposta = espera` **por processo** ⇒ **médias iguais**.
> - Em **preemptivo**, o processo pode rodar, ser interrompido e esperar de novo ⇒ `resposta ≤ espera` (resposta = só até a 1ª vez; espera = soma de todas as esperas).
> - Demonstração (SJF não preemptivo, chegadas 0/2/4/5): resposta e espera dão, em cada linha, 0, 6, 3, 7 → média 4 as duas.

---

## 1. FCFS / FIFO (não preemptivo)

Processos (chegada 0): P1 burst 24, P2 burst 3, P3 burst 3.

Timeline (ordem de chegada P1,P2,P3):
```
P1                 | P2 | P3
0                 24   27   30
```
Esperas: P1=0, P2=24, P3=27 → média **(0+24+27)/3 = 17**.

Se a ordem fosse P2,P3,P1:
```
P2 | P3 | P1
0   3    6        30
```
Esperas: P2=0, P3=3, P1=6 → média **3**.

> 😲 O **convoy effect**: um job longo na frente "puxa o comboio" e piora muito a média. FCFS favorece CPU-bound.

---

## 2. SJF não preemptivo

| Processo | Chegada | Burst |
|---|---|---|
| P1 | 0 | 7 |
| P2 | 2 | 4 |
| P3 | 4 | 1 |
| P4 | 5 | 4 |

Passo a passo (escolhe o **menor burst entre os disponíveis**, sem preempção):
- t=0: só P1 → roda **P1 de 0 a 7**.
- t=7: disponíveis P2=4, P3=1, P4=4 → **P3** (1) de 7 a 8.
- t=8: P2=4, P4=4 → **P2** de 8 a 12.
- t=12: **P4** de 12 a 16.

```
P1      | P3 | P2   | P4
0       7  8  12    16
```
Esperas: P1=0, P2=8−2=6, P3=7−4=3, P4=12−5=7 → **(0+6+3+7)/4 = 4**.

---

## 3. SRTF (SJF preemptivo)

Mesmo conjunto (P1 arr0 b7, P2 arr2 b4, P3 arr4 b1, P4 arr5 b4). A cada evento compara **tempo restante**.

```
P1 | P2 | P3 | P2 | P4 | P1
0  2  4  5  7  11    16
```
- P1 roda 0→2; chega P2 (rem 4 < P1 rem 5) → **preempta**.
- P2 roda 2→4; chega P3 (burst 1 < P2 rem 2) → **preempta**.
- P3 roda 4→5 (termina). Disponíveis: P2 rem2, P4 rem4, P1 rem5 → P2 5→7 (termina).
- P4 7→11; por fim P1 11→16.

Esperas: P1=16−0−7=9, P2=7−2−4=1, P3=5−4−1=0, P4=11−5−4=2 → **(9+1+0+2)/4 = 3**.

> SRTF melhora a espera média, mas pode **starvar** jobs longos.

---

## 4. Priority (menor número = maior prioridade)

| Processo | Burst | Prioridade |
|---|---|---|
| P1 | 10 | 3 |
| P2 | 1 | 1 |
| P3 | 2 | 4 |
| P4 | 1 | 5 |
| P5 | 5 | 2 |

Ordem por prioridade: P2(1) → P5(2) → P1(3) → P3(4) → P4(5).
```
P2 | P5   | P1        | P3  | P4
0  1      6          16   18   19
```
Esperas: P2=0, P5=1, P1=6, P3=16, P4=18 → **(0+1+6+16+18)/5 = 8,2**.
> Problema clássico: **starvation** de baixa prioridade → mitigar com **aging**.

---

## 5. Round Robin (preemptivo, quantum q)

### 5.1 Exemplo simples (chegada 0) — q=2

P1=5, P2=3, P3=1 (fila inicial P1,P2,P3).

```
P1 | P2 | P3 | P1 | P2 | P1
0  2  4  5  7  8  9
```
Conclusões: P1=9, P2=8, P3=5.
- Espera = conclusão − chegada − burst → P1=4, P2=5, P3=4 → média **13/3 ≈ 4,33**.
- Resposta = 1º acesso − chegada → P1=0, P2=2, P3=4 → média **2**.

### 5.2 Workload da atividade do professor (com chegadas), q=3

| Proc | Arrival | Burst | 1ª CPU | Finish | Waiting | Turnaround | Response |
|---|---|---|---|---|---|---|---|
| P1 | 0 | 8 | 0 | 25 | 17 | 25 | 0 |
| P2 | 1 | 4 | 3 | 18 | 13 | 17 | 2 |
| P3 | 2 | 9 | 6 | 28 | 17 | 26 | 4 |
| P4 | 3 | 5 | 9 | 23 | 15 | 20 | 6 |
| P5 | 6 | 2 | 15 | 17 | 9 | 11 | 9 |

Ordem de despacho: `P1 → P2 → P3 → P4 → P1 → P5 → P2 → P3 → P4 → P1 → P3`. Total: **11 despachos, 10 trocas, término t=28**.

Médias: **Waiting 14,2 | Turnaround 19,8 | Response 4,2**.

Interpretação (cai na prova):
- P1 começa já em t=0 (response=0), mas **só termina em t=25** pela rotação.
- P5 tem burst curto (2) mas chega em t=6 e só roda em t=15 → **response alto (9)**.
- RR dá oportunidades periódicas, **mas não privilegia jobs curtos que chegam depois**.
- `q muito grande → RR ≈ FCFS`; `q muito pequeno → muitas trocas (overhead)`.
- Regra prática: **as chegadas durante um quantum entram na fila ANTES da reentrada do processo preemptado**.

---

## 6. Exercícios rápidos (com resposta)

**a)** 4 processos chegam em t=0: bursts 7, 3, 5, 2. **SJF não preemptivo** → espera média?
> Ordem P4,P2,P3,P1 → esperas 0,2,5,10 → **17/4 = 4,25**.

**b)** RR q=2, chegadas em t=0: P1=5, P2=3, P3=1 → espera e resposta médias?
> Espera **13/3**; resposta **2**.

**c)** FCFS(P1=24,P2=3,P3=3) com ordem P1,P2,P3 vs P2,P3,P1 → médias?
> **17** vs **3** (mostra o convoy effect).

**d)** SJF não preemptivo (P1 arr0 b7, P2 arr2 b4, P3 arr4 b1, P4 arr5 b4) → espera média?
> **4**.

**e)** SRTF com o mesmo conjunto de (d) → espera média?
> **3**.
