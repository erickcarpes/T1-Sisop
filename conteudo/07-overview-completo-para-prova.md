# 07 — Overview completo para a prova (base: Revisão Pré-prova)

> **Documento-mestre de revisão.** Estrutura = os temas da Revisão Pré-prova do professor, expandidos com todo o conteúdo correlacionado das aulas. Use junto com `05-cheatsheet.md` (colinha) e `02-revisao-pre-prova-resolvida.md` (as 10 questões).

## Escopo e formato
- **Cai:** processos, threads, estados, criação e coordenação, IPC, sincronização, **deadlock**, **escalonamento da CPU**.
- **NÃO cai:** gerenciamento de memória (paging, segmentação, memória virtual, substituição de páginas).
- Formato: múltipla escolha (5 alternativas, 1 correta). Pseudocódigo ≈ C. Chamadas de sistema bem-sucedidas. Desconsidere overhead quando dito.

## Mapa: questão da revisão → tema → onde estudar
| Q | Tema | Seção aqui |
|---|---|---|
| 1 | Processos × Threads | §1, §2 |
| 2 | Estados de processos | §3 |
| 3 | Criação com `fork()` | §4 |
| 4 | IPC com pipes | §5 |
| 5 | Mutex e região crítica | §6 |
| 6 | SJF e tempo de espera | §8 |
| 7 | Interleaving / atualização perdida | §6 |
| 8 | Deadlock e ordem de aquisição | §7 |
| 9 | Round Robin | §8 |
| 10 | Consolidação paralela + sincronização | §9 |

---

## §1. Processos

- **Programa** = estático (arquivo). **Processo** = **dinâmico**: instância de programa em execução, com **estado corrente** e recursos.
- **Memória do processo**: Código (text) · Dados (globais/estáticas) · Pilha (stack) · Heap.
- **PCB/BCP** (Process Control Block): registro com o que o SO precisa para controlar o processo.
  - **Identificação**: PID, PID do pai, ID do usuário.
  - **Estado do processador (contexto)**: registradores visíveis + de controle/estado — **PC**, **SP/FP**, **flags ALU**, modo supervisor×usuário.
  - **Controle**: estado, prioridade, accounting (tempo de CPU), ponteiros para tabelas de memória, arquivos abertos, recursos/IO.
- **Tabelas do SO**: memória, I/O, arquivos, processos.
- **Tipos**: **CPU-bound** (bursts longos, pouca E/S) × **I/O-bound** (bursts curtos, devolve a CPU com frequência).
- **Escalonadores**: **curto prazo** (Ready→Running, ms), **médio prazo** (*swapping* memória↔disco), **longo prazo** (New→Ready, controla multiprogramação). **Dispatcher** faz a troca de contexto.
- **Troca de contexto** = salvar contexto → atualizar BCP → trocar filas → restaurar contexto de outro. Gera **overhead** (não é progresso do usuário).

⚠️ Pegadinhas: PC = endereço da **próxima instrução**; "processo" não é o arquivo; overhead = tempo de gerência do SO.

---

## §2. Threads

- **Thread** = "Lightweight Process": fluxo de execução **dentro** de um processo.
- **Compartilhado** entre threads do mesmo processo: **código, dados globais, heap, arquivos abertos, sinais**.
- **Privado de cada thread**: **pilha** e **registradores**.
- **POSIX**: `pthread_create(...)` / **`pthread_join(...)`**. Sem `join`, se o `main` acabar o processo morre e leva as threads.

| Critério | Processo | Thread |
|---|---|---|
| Memória | isolada | compartilhada |
| Custo criar/trocar | alto/pesado | baixo/leve |
| Falha | isolada | derruba o processo |
| Comunicação | IPC via kernel | variáveis globais |

- **Vantagem de processo**: isolamento/segurança. **Vantagem de thread**: desempenho/compartilhamento barato.
- **Risco de thread**: race condition ao compartilhar estado.

✅ Diferença que mais cai: *threads compartilham código e dados globais, mas têm pilha e registradores próprios.*

---

## §3. Estados de processos

**5 estados**: New · Ready · Running · Blocked · Exit. (+ suspensos no disco: Ready/Suspend, Blocked/Suspend)

Transições:
- New → Ready (admitido)
- Ready → Running (despacho)
- **Running → Ready** (preempção / fim de quantum)
- **Running → Blocked** (espera evento/E/S)
- **Blocked → Ready** (evento ocorreu) — **nunca** direto p/ Running
- Running → Exit

⚠️ Pegadinhas: Running→Ready é **preempção**, não E/S. Blocked→Ready, nunca →Running. Suspend = no **disco**.

---

## §4. Criação e coordenação de processos

### `fork()`
- Cria filho **cópia** do pai. Retorno: **filho=0**, **pai=PID do filho**, **erro=−1**.
- **Cópias independentes** das variáveis (alterar no filho **não** afeta o pai).
- `fork(); fork();` ⇒ **4 processos** (2^k após k forks); cada um executa a continuação.

### `wait()` / `waitpid()`
- Pai **bloqueia** até um filho terminar; **recolhe o término** (evita zumbis).
- ⚠️ Não devolve o **resultado** do cálculo do filho.

### `exec()`
- **Substitui** a imagem do processo por outro programa (mesmo PID; não cria processo).

### `exit()`
- Termina o processo; SO fecha arquivos e libera recursos do BCP.

🧮 Padrão de trace (`fork`):
```c
int x = 5;
pid_t pid = fork();
if (pid == 0) { x += 10; printf("F:%d\n", x); }   /* F:15 */
else if (pid > 0) { wait(NULL); x *= 2; printf("P:%d\n", x); } /* P:10 */
```
→ **F:15 e depois P:10**.

---

## §5. IPC — Inter-Process Communication

Motivo: processos têm **memória isolada** → precisam do **kernel** para trocar dados.

| Mecanismo | Característica |
|---|---|
| **Pipe / FIFO** | **1 direção**, fluxo de **bytes**; FIFO tem nome (permite processos sem parentesco) |
| **Memória compartilhada** | baixo overhead, **exige sincronização** |
| **Fila de mensagens** | mensagens **discretas/estruturadas** via kernel |
| **Sockets** | local ou rede; stream/datagrama |
| **Sinais** | notificação simples (não carrega estrutura) |

**Pipe — detalhes que caem:**
- `pipe(fd)` cria 2 descritores: **`fd[0]` = ler**, **`fd[1]` = escrever**.
- Após `fork()`, pai e filho **herdam** os descritores.
- **Feche a ponta que não usa** (senão `read` nunca vê o fim → trava).
- `read` **bloqueia** sem dados e devolve **0 (EOF)** quando **todas** as pontas de escrita fecham.
- **Padrão de prova**: filhos produzem parciais → `pipe` leva ao pai → `wait/waitpid` recolhe os filhos.

⚠️ Variável global **não** cruza processos; `pthread_join` **não** serve para processos; sinais comuns **não** transportam resultados estruturados.

---

## §6. Concorrência e sincronização

- **Interleaving**: ordens diferentes → estados intermediários diferentes.
- **Race condition**: resultado depende da ordem/timing dos acessos concorrentes.
- **Região crítica**: trecho que acessa estado compartilhado e exige coordenação.
- ⚠️ **`contador++` NÃO é atômico**: `LOAD → ADD → STORE` → pode haver **atualização perdida**.

**Mecanismos**:
- **Mutex**: `lock` / `unlock`; ordem correta = **`lock → região crítica → unlock`**.
  - Mutex **normal (não recursivo)** re-travado pela mesma thread = bloqueio de si mesma.
- **Semáforo**: contador (exclusão para N / sinalização).
- **Variável de condição**: esperar/sinalizar condição entre threads.
- **Operações atômicas**: `CAS`, `fetch-and-add`.

**Atualização perdida (Q7 da revisão)**: T1 e T2 leem `x=4`; T2 escreve 7; T1 usa a leitura antiga e escreve **6** → o `+3` some.

**Seção crítica mínima**: mantenha o **trabalho pesado fora** do lock; proteja só a **agregação** → menos contenção, mesma correção.
- **`join` = ciclo de vida** (espera a thread terminar); **`mutex` = acesso a estado** (durante a execução). Não confunda os papéis.

---

## §7. Deadlock

- **Deadlock**: conjunto de fluxos **bloqueados por dependência circular** de recursos → nenhum progride.
- Exemplo: T1 segura M1 espera M2; T2 segura M2 espera M1.

**4 condições de Coffman (todas simultâneas):**
1. **Exclusão mútua** — recurso não compartilhável.
2. **Hold and wait** — segura recursos enquanto pede outros.
3. **Sem preempção** — recurso não é retirado à força.
4. **Espera circular** — ciclo de dependências.

**Estratégias:**
- **Prevenção** = quebrar ≥1 condição (ex.: **ordem global de aquisição** ⇒ quebra espera circular).
- **Evitação (avoidance)** = manter **estado seguro** (Algoritmo do Banqueiro).
- **Detecção** = procurar ciclos.
- **Recuperação** = abortar/preemptar/reverter.

⚠️ **Deadlock ≠ starvation ≠ livelock**. Starvation = espera indefinida **sem** necessariamente ciclo (ex.: prioridade). Livelock = ativo, mas sem progresso.
⚠️ Remover os mutexes "para resolver deadlock" está **errado** (cria race conditions).

---

## §8. Escalonamento da CPU

### 8.1 Métricas (🧮 decore)
```
Turnaround = conclusão − chegada
Espera     = turnaround − burst
Resposta   = 1º acesso − chegada
```
(Utilização da CPU, throughput, fairness = métricas de sistema.)

### 8.2 Preemptivo × não preemptivo
- **Não preemptivo**: só solta a CPU ao terminar o burst ou **bloquear**. Menos overhead. (FCFS, SJF)
- **Preemptivo**: o SO pode **tomar** a CPU (quantum expirou / chegou mais prioritário / restante menor). Mais responsivo, mais trocas. (SRTF, RR)

### 8.3 Algoritmos
| Algoritmo | Preemptivo | Forte | Fraco |
|---|---|---|---|
| FCFS/FIFO | Não | simples | convoy effect |
| SJF/SPN | Não | **menor espera média** | estimar burst |
| SRTF | Sim | favorece curtos | starvation |
| Priority | Ambos | prioridade | starvation → aging |
| HRRN | Não | razão de resposta | cálculo extra |
| RR | Sim | **resposta**/interativos | overhead × quantum |
| Multinível | Ambos | classes (fg RR / bg FCFS) | política entre filas |
| MLFQ | Sim | prioridade dinâmica/feedback | complexidade |

- **SJF predição**: `τ(n+1) = α·t(n) + (1−α)·τ(n)`.
- **Priority**: menor número = maior prioridade (convenção da aula); **aging** evita starvation.
- **RR**: fila circular; quem não termina **volta ao fim**; **chegadas durante o quantum entram antes da reentrada**; `q→∞ ⇒ ≈FCFS`; `q` minúsculo ⇒ overhead.
- **Multinível**: cada fila com sua política; entre filas = prioridade fixa ou time slice (ex.: 80/20).
- **MLFQ**: novos jobs na fila top; se usam todo o quantum, **descem**; boost periódico evita starvation.

### 8.4 Método de resolução (infalível)
1. Monte o **Gantt** aplicando a política.
2. Anote chegada, burst, 1º acesso, conclusão.
3. Aplique as 3 fórmulas.
4. Tire as médias.

⚠️ Em **preemptivo**, o processo interrompido **volta** com o tempo restante (teste de sanidade: a soma dos pedaços = burst).

### 8.5 Exemplos resolvidos (resumo)
- Todos em t=0, bursts 7/3/5/2, **SJF**: ordem P4,P2,P3,P1 → espera **17/4 = 4,25**.
- Chegadas 0/2/4/5, bursts 7/4/1/4, **SJF não preemptivo**: espera **4**; **SRTF**: espera **3**.
- RR q=2, todos t=0, bursts 5/3/1: espera **13/3**; resposta **2**.
- SRTF (P1 b8 arr0, P2 b4 arr1, P3 b9 arr2, P4 b5 arr3): `P1[0,1) P2[1,5) P4[5,10) P1[10,17) P3[17,26)` → espera **26/4 = 6,5**.

---

## §9. Consolidação paralela e sincronização (Q10 da revisão)

Contexto: matriz binária processada por 2 threads; cada uma acha componentes **locais** (conectividade 8). Conexões de **fronteira** dizem que componentes locais são o **mesmo objeto global**.

- **Transitividade**: se `A≡D`, `B≡D`, `B≡E` → `{A,B,D,E}`; e `C≡F` → `{C,F}` ⇒ **2 objetos**.
- Ferramenta natural: **Union-Find** (classes de equivalência).
- **Cuidados**: evitar **contagem duplicada** e **condições de corrida** ao unir classes → sincronizar (ou consolidar **sequencialmente após os joins**).
- Boa prática de desempenho: **seção crítica mínima** (cada worker calcula local; só a agregação é serializada).
- `join` garante que o `main` só prossiga após todos os workers.

---

## §10. Checklist final (marque o que já domina)

**Processos/estados**
- [ ] programa × processo · composição de memória
- [ ] PCB/BCP (3 categorias) · PC/SP/flags
- [ ] 5 estados + suspensos · **todas** as transições
- [ ] CPU-bound × I/O-bound

**Threads**
- [ ] compartilhado × privado
- [ ] pthread create/join · sem join o main mata tudo
- [ ] tabela processo × thread

**Criação/coordenação**
- [ ] `fork` retornos + cópias independentes + `fork();fork()` = 4
- [ ] `wait/waitpid` (não devolve resultado) · `exec` · `exit`
- [ ] trace do `fork` (F/P)

**IPC**
- [ ] por que IPC · 5 mecanismos
- [ ] pipe: `fd[0]`/`fd[1]`, fechar pontas, EOF, bloqueio
- [ ] padrão pipe+wait com N filhos

**Sincronização**
- [ ] interleaving/race/região crítica
- [ ] `contador++` não atômico · atualização perdida
- [ ] mutex (ordem) · semáforo · condvar · atômica
- [ ] seção crítica mínima · join × mutex

**Deadlock**
- [ ] definição + exemplo
- [ ] 4 condições de Coffman
- [ ] prevenção/evitação/detecção/recuperação
- [ ] ordem global · deadlock ≠ starvation ≠ livelock

**Escalonamento**
- [ ] métricas + 3 fórmulas
- [ ] preemptivo × não preemptivo
- [ ] FCFS/SJF/SRTF/Priority/HRRN/RR/Multinível/MLFQ
- [ ] montar Gantt e calcular médias (SJF e RR na mão)

## §11. Banco de pegadinhas (rapid-fire)
1. Running→Ready = preempção (não E/S); E/S → Blocked.
2. Blocked→Ready, nunca →Running.
3. `fork` filho = 0; pai = PID do filho.
4. Pai/filho **não** compartilham variáveis.
5. Threads **não** compartilham pilha/registradores.
6. `wait` ≠ resultado de cálculo; `join` ≠ IPC entre processos.
7. `++` não é atômico.
8. Deadlock exige **4** condições; quebrar **1** previne.
9. starvar/livelock ≠ deadlock.
10. Espera ≠ resposta.
11. SJF = menor espera média; RR = melhor resposta.
12. Preemptivo: processo interrompido **volta** com o restante.
13. Qualquer não preemptivo só solta a CPU ao terminar/bloquear.
