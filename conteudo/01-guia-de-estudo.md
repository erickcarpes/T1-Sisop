# 01 — Guia de Estudo (Processos, Threads, IPC, Sincronização, Deadlock e Escalonamento)

> Baseado nas aulas do Prof. Filipo Mór (2026/2) e na revisão pré-prova. Símbolos: ✅ definição que cai; ⚠️ pegadinha; 🧮 cálculo.

---

## 1. Programa × Processo

✅ **Programa** = entidade **estática** (arquivo de instruções em disco).
✅ **Processo** = entidade **dinâmica**: uma instância de programa **em execução**, com estado corrente e recursos associados (uma *trace* = sequência de instruções executadas).

Composição da memória de um processo:
- **Código (Text)** — instruções binárias.
- **Dados** — variáveis globais/estáticas.
- **Pilha (Stack)** — chamadas de função e variáveis locais.
- **Heap** — memória alocada dinamicamente.

---

## 2. Bloco de Controle de Processo (BCP / PCB)

✅ Estrutura de dados (registro) que o S.O. mantém para **controlar a execução** de cada processo. Três categorias de informação:

1. **Identificação**: PID do processo, PID do pai, ID do usuário.
2. **Estado do processador (contexto de execução)**: registradores visíveis ao usuário + registradores de controle/estado — **Program Counter (PC)**, **Stack Pointer (SP)**, Frame Pointer (FP), **ALU flags** (sign/zero/carry/equal/overflow), modo supervisor×usuário.
3. **Controle do processo**: estado atual, prioridade, tempo de espera/execução (accounting), ponteiros para tabelas de memória (páginas/segmentos), arquivos abertos, identificadores p/ IPC.

O S.O. também mantém tabelas auxiliares: **memória, I/O e arquivos**.

⚠️ O PC guarda o **endereço da próxima instrução** — não é contagem de processos nem prioridade.

---

## 3. Estados de Processo

### Modelo clássico de 5 estados
| Estado | Significado |
|---|---|
| **New** | sendo criado |
| **Ready (Pronto)** | pronto para executar, aguardando a CPU |
| **Running (Executando)** | usando a CPU |
| **Blocked (Bloqueado)** | aguardando um **evento** (ex.: término de E/S) |
| **Exit (Terminado)** | finalizado |

### Transições (memorize!)
- **New → Ready** — admitido pelo escalonador de longo prazo.
- **Ready → Running** — despacho (dispatcher) escolheu o processo.
- **Running → Ready** — **preempção** (expirou a fatia de tempo / chegou algo mais prioritário). ⚠️ *não* é por E/S.
- **Running → Blocked** — o processo pediu um evento/E/S que não pode completar agora (*event wait*).
- **Blocked → Ready** — o evento ocorreu (E/S terminou). ⚠️ **Nunca vai direto para Running** — precisa ser re-escalonado.
- **Running → Exit** — término (exit/erro fatal).

### Estados de suspensão (swapping)
Além dos 5, existem os estados **suspensos**, que ficam na **memória secundária (disco)**:
- **Ready/Suspend** → no disco, pronto para rodar assim que for carregado.
- **Blocked/Suspend** → no disco, aguardando evento.

🧠 Macete: *Suspend* = "está no disco"; *Ready* = "pode rodar".

---

## 4. Escalonadores e Troca de Contexto

| Escalonador | Decide | Frequência |
|---|---|---|
| **Curto prazo** (dispatcher / CPU scheduler) | qual processo **Ready → Running** (o próximo a usar a CPU) | milissegundos |
| **Médio prazo** | **swapping**: move processos entre memória e disco | conforme pressão de memória |
| **Longo prazo** (job scheduler) | quais processos entram na fila (New → Ready); controla o grau de multiprogramação | segundos/minutos |

- **Dispatcher**: transfere efetivamente a CPU para o processo escolhido (troca de contexto).
- **Troca de contexto**: salvar contexto do que sai → atualizar BCP → mover para fila correta → escolher outro → restaurar contexto. Gera **overhead** (tempo do S.O. que **não** é progresso do usuário).

⚠️ Overhead ⬆ quando há muitas trocas (ex.: Round Robin com quantum minúsculo).

---

## 5. Perfil da carga: CPU-bound × I/O-bound

| | **CPU-bound** | **I/O-bound** |
|---|---|---|
| Perfil | bursts longos de CPU, pouca E/S | bursts curtos + espera frequente por E/S |
| Devolve a CPU | raramente | com frequência (fica Blocked) |
| Exemplo | cálculo pesado, render | editor, shell, rede |

✅ Implicação: **não existe algoritmo "melhor" sem definir a carga e o objetivo**. Uma política boa para um perfil pode ser ruim para outro. (FCFS favorece CPU-bound e prejudica I/O-bound — *convoy effect*.)

---

## 6. Threads

✅ **Thread** = "Lightweight Process": um **fluxo de execução dentro de um processo**.

| Recurso | Processos | Threads (do mesmo processo) |
|---|---|---|
| Memória (código/dados globais) | **isolada** | **compartilhada** |
| Pilha e registradores | próprios | **privados por thread** |
| Arquivos abertos e sinais | próprios | compartilhados |
| Comunicação | difícil (via kernel / IPC) | fácil (variáveis globais) |
| Troca de contexto | pesada | leve |
| Isolamento de falhas | alto (uma falha não derruba as outras) | **baixo** (uma thread derruba o processo todo) |
| Custo de criação | alto | baixo (≈100× mais rápido; não cria tabela de páginas nova) |

✅ Diferença que mais cai: **threads de um mesmo processo compartilham código e dados globais, mas têm pilha e registradores próprios.**

**POSIX threads (pthreads):** `pthread_create(&t, NULL, func, NULL)` e `pthread_join(t, NULL)`.
⚠️ Se o `main` terminar **sem `pthread_join`**, o processo inteiro morre e as threads são encerradas abruptamente.

---

## 7. Criação e Coordenação de Processos (fork/wait/exec/exit)

### `fork()`
- Clona o processo pai → cria o **filho** (cópia do espaço de memória).
- Retorno (o valor "decide" quem é quem):
  - **pai** → recebe o **PID do filho** (> 0);
  - **filho** → recebe **0**;
  - **erro** → **-1**.
- Pai e filho têm **cópias logicamente independentes** das variáveis. ⚠️ Alterar `x` no filho **não** altera o `x` do pai.

🧮 **Trace de `fork`** (padrão de prova — Questão 3 da revisão):
```c
int x = 5;
pid_t pid = fork();
if (pid == 0) { x += 10; printf("F:%d\n", x); }   // filho → F:15
else if (pid > 0) { wait(NULL); x *= 2; printf("P:%d\n", x); } // pai → P:10
```
Saída: `F:15` e depois `P:10` (o pai **espera** o filho; o filho multiplica/usa o próprio x).

### `wait()` / `waitpid()`
- Pai **bloqueia** até um filho terminar e **recolhe** o término (evita filhos zumbis).
- ⚠️ `wait()` retorna **informações de término**, **não** o valor calculado pelo filho.

### `exec()`
- **Substitui** a imagem do processo atual por outro programa (não cria novo processo; o PID se mantém).

### `exit()`
- Termina o processo; o S.O. fecha arquivos abertos e libera recursos descritos no BCP.

---

## 8. IPC — Inter-Process Communication

Como processos têm memória **isolada**, o **kernel** media a comunicação. Mecanismos:

| Mecanismo | Característica |
|---|---|
| **Pipes / FIFOs** | fluxo **unidirecional de bytes**; simples para comunicação local (ex.: `pipe(fd)` + `read`/`write`) |
| **Memória compartilhada** | baixo overhead de cópia, mas **exige sincronização** |
| **Filas de mensagens** | mensagens discretas/estruturadas via kernel |
| **Sockets** | local ou rede; stream ou datagrama |
| **Sinais** | notificação assíncrona simples |

✅ **Ideia-chave: IPC resolve comunicação; sincronização resolve coordenação.**

⚠️ Padrão de prova (Questão 4 da revisão): pai com **4 filhos** deve usar **pipe(s)** para receber os parciais + `wait()/waitpid()` para recolher os filhos. Nunca variável global (não compartilha entre processos), nem `pthread_join` (isso é para threads), nem sinais comuns (não carregam estruturas).

---

## 9. Concorrência e Sincronização

Conceitos base:
- **Interleaving**: ordens diferentes de execução produzem estados intermediários diferentes.
- **Race condition**: o resultado **depende** da ordem/timing dos acessos concorrentes.
- **Região crítica**: trecho que acessa estado compartilhado e precisa de exclusão.
- ⚠️ `contador++` **não é atômico** → `LOAD → ADD → STORE`. Um interleaving pode causar **atualização perdida**.

Mecanismos:
| Mecanismo | Para que serve |
|---|---|
| **Mutex** | exclusão mútua; `lock`/`unlock` delimitam a região crítica |
| **Semáforo** | contador sinalizador (exclusão p/ N, ou sinalização) |
| **Variável de condição** | esperar por uma condição (`wait`/`signal`) entre threads |
| **Operações atômicas** | instruções indivisíveis (CAS, fetch-and-add) |

✅ **Ordem correta do mutex** (Questão 5 da revisão): `LOCK(mutex); contador++; UNLOCK(mutex);`.
⚠️ `UNLOCK` antes de `LOCK`, ou proteção que deixa a escrita **fora** do par lock/unlock, são **erradas**. Mutex **normal (não recursivo)** re-travado pela mesma thread **bloqueia a si mesma**.

### Padrão de atualização perdida (Questão 7 da revisão)
T1 e T2 leem o mesmo `x=4` antes de qualquer escrita:
```
1) T1 lê x=4
2) T2 lê x=4
3) T2 calcula 4+3=7 e escreve
4) T1 calcula 4+2=6 e escreve   ← usa leitura antiga, "perde" o +3 do T2
```
Resultado final: **x = 6**. (Se as escritas fossem protegidas por mutex, seria 9.)

### Seção crítica mínima (desempenho)
Manter o **trabalho pesado FORA** do lock e proteger só a **agregação** do estado compartilhado → menos contenção, mesma correção. `join` sincroniza **ciclo de vida**; `mutex` sincroniza **acesso ao estado**.

---

## 10. Deadlock

✅ **Deadlock** = conjunto de fluxos bloqueados, cada um esperando um recurso preso por outro → **nenhum progride**. Ex.: T1 tem M1 espera M2; T2 tem M2 espera M1.

### As 4 condições de Coffman (todas simultâneas para haver deadlock)
1. **Exclusão mútua** — recurso não compartilhável.
2. **Hold and wait** — segura recursos enquanto espera por outros.
3. **Sem preempção** — o recurso não é retirado à força.
4. **Espera circular** — ciclo de dependências.

✅ **Prevenção** = quebrar deliberadamente ≥1 dessas condições. Ex.: impor **ordem global de aquisição** de locks → quebra a **espera circular**.

### Formas de tratar
| Estratégia | Ideia |
|---|---|
| **Prevenção** | projetar para impedir uma condição necessária |
| **Avoidance (evitação)** | decidir alocações mantendo estado **seguro** (ex.: Algoritmo do Banqueiro) |
| **Detecção** | permitir e procurar ciclos/impasses |
| **Recuperação** | abortar, preemptar ou reverter após detectar |

⚠️ **Deadlock ≠ starvation ≠ livelock**:
- *Deadlock*: impasse por ciclo de dependências.
- *Starvation*: espera indefinida por **falta de oportunidade** (ex.: prioridade baixa) — **não** exige ciclo.
- *Livelock*: os fluxos continuam ativos/trocando estado, mas sem progredir.

⚠️ Remover os mutexes "para resolver deadlock" está **errado** — introduz race conditions.

---

## 11. Escalonamento da CPU

### 11.1 Métricas (🧮 decore)
- **Utilização da CPU** = tempo ocupado / tempo total.
- **Throughput** = processos concluídos por unidade de tempo.
- **Turnaround (retorno)** = `conclusão − chegada`.
- **Waiting time (espera)** = `turnaround − burst` = tempo total na fila de prontos.
- **Response time (resposta)** = `primeira execução − chegada`.
- **Fairness** = distribuição razoável do acesso à CPU.

⚠️ Não confunda: **resposta** mede o **primeiro** acesso à CPU; **espera** soma os intervalos na fila.

### 11.2 Preemptivo × Não preemptivo
- **Não preemptivo**: a tarefa fica na CPU até terminar o burst ou bloquear. Menos overhead; pior para tarefas curtas/urgentes. (FCFS, SJF clássico)
- **Preemptivo**: o S.O. pode tirar a CPU antes de terminar. Mais responsivo; mais context switches. (SRTF, RR)

### 11.3 Algoritmos
| Algoritmo | Preemptivo? | Ponto forte | Risco/limitação |
|---|---|---|---|
| **FCFS/FIFO** | Não | simples | *convoy effect* (job longo atrasa curtos) |
| **SJF/SPN** | Não | **menor espera média** (ótimo sob o modelo) | precisa **estimar** o próximo burst |
| **SRTF** | Sim | favorece jobs curtos | **starvation** de jobs longos |
| **Priority** | Ambos | importância explícita | starvation → mitigar com **aging** |
| **HRRN** | Não | resposta justa (razão de resposta) | mais cálculo |
| **Round Robin** | Sim | **responsividade** (justo, tempo compartilhado) | overhead depende do **quantum** |
| **Multinível** | Ambos | filas por classe (foreground RR / background FCFS) | definir política entre filas; **não** migra por padrão |
| **Multinível com Feedback (MLFQ)** | Sim | adapta-se ao comportamento (prioridade dinâmica, aging) | complexidade/tuning |

Detalhes que caem:
- **SJF**: predição exponencial `τ(n+1) = α·t(n) + (1−α)·τ(n)`.
- **Priority**: convenção comum — **menor número = maior prioridade**; **aging** aumenta a prioridade de quem espera muito (evita starvation).
- **RR**: fila circular (FIFO), quantum `q`; quem não termina **volta ao fim da fila**. `q → ∞` ⇒ RR ≈ FCFS. `q` muito pequeno ⇒ muitas trocas de contexto (overhead).
- **Multinível**: cada fila com sua política; entre filas usa-se **prioridade fixa** ou **time slice** (ex.: 80% foreground RR, 20% background FCFS).
- **MLFQ**: novos jobs entram na fila de maior prioridade; se consomem todo o quantum, **descem** de fila; boost periódico evita starvation.

⚠️ Sistemas reais (ex.: Linux) **combinam** ideias (multicore, afinidade, prioridades, balanceamento) — não usam um algoritmo didático puro.

---

## 12. Pegadinhas recorrentes de prova

1. **Running → Ready** é por **preempção/time-out**, não por E/S (E/S → Blocked).
2. **Blocked → Ready** (nunca direto para Running).
3. `fork()` no **filho** retorna **0**; no **pai**, o **PID do filho**.
4. Pai e filho **não compartilham** variáveis (cópias independentes).
5. Threads compartilham **código/dados**, mas **não** pilha/registradores.
6. Threads exigem `pthread_join`; processos usam `wait`.
7. `contador++` **não é atômico** → atualização perdida / race condition.
8. Deadlock exige as **4 condições de Coffman** simultâneas; quebrar **uma** previne.
9. Deadlock ≠ starvation ≠ livelock.
10. `wait()` **não** devolve resultado de cálculo — só dados de término.
11. IPC entre **processos** via pipe/memória compartilhada/mensagens/socket; **não** via variáveis globais nem `pthread_join`.
12. **FCFS** favorece CPU-bound (convoy effect); **RR** ajuda interativos (responsividade).
13. Em SJF/SRTF, ordem = **menor burst primeiro** (chegadas simultâneas); em RR, reentre na **fila**.
14. Fórmulas de **espera** e **resposta** são diferentes — não troque.
