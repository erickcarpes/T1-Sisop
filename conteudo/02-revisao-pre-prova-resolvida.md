# 02 — Revisão Pré-prova (resolvida e comentada)

Fonte: `Pre_Prova_Sistemas_Operacionais_Processos_2026_II_v01.pdf` (Semana 10) — gabarito oficial do professor.

> **Tente resolver antes de ler o gabarito.** Respostas no fim de cada questão.

## Gabarito rápido
`1-C | 2-E | 3-B | 4-A | 5-D | 6-E | 7-C | 8-A | 9-B | 10-E`

---

### Questão 1 — Processos × Threads
**Diferença correta entre processos e threads?**

- A) Threads do mesmo processo têm espaços de endereçamento totalmente isolados.
- B) Processos compartilham globais automaticamente; threads usam pipes.
- C) Threads do mesmo processo compartilham código e dados globais, mas têm registradores e pilhas próprios.
- D) Uma thread sempre existe sem pertencer a processo.
- E) Processos têm menor custo de criação e menor isolamento que threads.

✅ **C.** Threads compartilham código/dados, mas cada uma tem sua **pilha e registradores**. (A confunde com processos isolados; B inverte o mecanismo; D errada — toda thread pertence a um processo; E inverte custo/isolamento.)

---

### Questão 2 — Estados de processos
**Processo em execução pede E/S que não pode concluir imediatamente. Sequência até voltar a disputar a CPU?**

- A) Running → Ready → Terminated
- B) Running → Blocked → Running (sem escalonamento)
- C) Running → Terminated → Ready
- D) Running → Ready → Blocked
- E) Running → Blocked → Ready, podendo retornar a Running quando selecionado.

✅ **E.** Pedir E/S → **Blocked**; ao terminar o evento → **Ready**; só então pode ser despachado para **Running**. (B está errada porque a volta a Running **não é automática**.)

---

### Questão 3 — `fork()`
**Qual a saída?**
```c
int x = 5;
pid_t pid = fork();
if (pid == 0) { x += 10; printf("F:%d\n", x); }
else if (pid > 0) { wait(NULL); x *= 2; printf("P:%d\n", x); }
```
- A) F:15 e depois P:30
- B) F:15 e depois P:10
- C) P:10 e depois F:15
- D) F:5 e depois P:10
- E) F:15 e depois P:15

✅ **B.** Pai e filho têm **cópias independentes** de `x=5`. Filho imprime **15**. O pai **espera** (`wait`) o filho e imprime `5*2=10`, sem o incremento do filho. (C contraria a ordem do `wait`; A pressupõe compartilhamento; E confunde estados.)

---

### Questão 4 — IPC com pipes
**4 filhos calculam parciais; o pai precisa receber, somar e recolher os filhos. Estratégia correta?**

- A) Pipe(s) entre filhos e pai; ler os resultados; depois recolher término com `wait()/waitpid()`.
- B) Variável global atualizada automaticamente em todos os processos.
- C) Apenas `wait(NULL)`, que devolve o número calculado pelo filho.
- D) `pthread_join()` para transportar dados entre processos independentes.
- E) Sinais POSIX convencionais, que transportam resultados estruturados.

✅ **A.** Pipes transportam os parciais; `wait/waitpid` recolhe os filhos (fechar descritores não usados). (B: globais não cruzam processos; C: `wait` não devolve resultado; D: `join` é para threads; E: sinais comuns não carregam estruturas arbitrárias.)

---

### Questão 5 — Mutex e região crítica
**Qual sequência protege corretamente o incremento?**
- A) UNLOCK; contador++; LOCK
- B) LOCK; UNLOCK; contador++
- C) contador++; LOCK; UNLOCK
- D) LOCK; contador++; UNLOCK
- E) LOCK; contador++; LOCK

✅ **D.** `lock → atualização → unlock` delimita a região crítica. (E pode bloquear a própria thread — mutex normal não recursivo.)

---

### Questão 6 — SJF e espera média (🧮)
**4 processos chegam em t=0, CPU única, SJF não preemptivo.**

| Processo | Chegada | Burst |
|---|---|---|
| P1 | 0 | 7 |
| P2 | 0 | 3 |
| P3 | 0 | 5 |
| P4 | 0 | 2 |

- A) 3,25  B) 3,75  C) 4,00  D) 5,25  **E) 4,25**

✅ **E.** Ordem SJF: **P4(2), P2(3), P3(5), P1(7)**.
Esperas: P4=0, P2=2, P3=5, P1=10 → soma 17 → **17/4 = 4,25**.

---

### Questão 7 — Interleaving / atualização perdida
`x=4`. T1 faz `x+=2`, T2 faz `x+=3`. Ordem exata: (1) T1 lê x; (2) T2 lê x; (3) T2 calcula 4+3 e escreve; (4) T1 calcula 4+2 e escreve. **Valor final?**

- A) 9 (ambas preservadas)
- B) 7 (escrita de T2 prevalece)
- C) 6 (T1 sobrescreve com leitura antiga)
- D) 4 (SO descarta)
- E) indeterminável

✅ **C.** T2 escreve **7**; depois T1, usando a leitura **antiga (4)**, escreve **6** → atualização perdida.

---

### Questão 8 — Deadlock e ordem de aquisição
M1 e M2 livres. T1 pega M1; antes de pegar M2, T2 pega M2; então cada uma espera o mutex da outra. **Risco e prevenção válida?**

- A) Deadlock por **espera circular**; impor **mesma ordem global** de aquisição previne.
- B) Starvation; aumentar prioridade resolve sempre.
- C) Deadlock impossível, cada mutex é pego uma vez por thread.
- D) Remover os mutexes.
- E) Só existe por falta de `pthread_join()`.

✅ **A.** Configura-se espera circular; uma **ordem global** de aquisição elimina a circularidade.

---

### Questão 9 — Round Robin (🧮)
RR, **quantum = 2**, todos chegam em t=0, fila inicial P1, P2, P3, sem E/S e sem custo de troca.

| Processo | Chegada | Burst |
|---|---|---|
| P1 | 0 | 5 |
| P2 | 0 | 3 |
| P3 | 0 | 1 |

- A) 4 e 3  **B) 13/3 e 2**  C) 13/3 e 4  D) 5 e 2  E) 11/3 e 2

✅ **B.** Gantt: `P1[0,2) P2[2,4) P3[4,5) P1[5,7) P2[7,8) P1[8,9)`.
Conclusões: P1=9, P2=8, P3=5.
Espera = conclusão−chegada−burst → P1=4, P2=5, P3=4 → média **13/3**.
Resposta = 1º acesso−chegada → P1=0, P2=2, P3=4 → média **2**.

---

### Questão 10 — Consolidação paralela de componentes conexos
Região superior {A,B,C}, inferior {D,E,F}. Fronteira: A≡D; B≡D; B≡E; C≡F. **Quantidade de objetos globais e estratégia?**

- A) 6 — locais sempre independentes
- B) 4 — cada conexão é um objeto
- C) 1 — memória compartilhada conecta tudo
- D) 3 — cada componente superior = um objeto
- **E) 2 objetos; consolidar classes de equivalência (Union-Find), sincronizando modificações concorrentes.**

✅ **E.** Por transitividade: **A ≡ D ≡ B ≡ E** e **C ≡ F** → classes `{A,B,D,E}` e `{C,F}` → **2 objetos globais**. Use **Union-Find** (com sincronização ou consolidação sequencial após os joins).
