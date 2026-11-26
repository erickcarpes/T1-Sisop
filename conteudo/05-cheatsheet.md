# 05 — Cheatsheet (revisão de véspera)

## Escopo
Processos • Threads • Estados • Criação/coordenação • IPC • Sincronização • **Deadlock** • **Escalonamento da CPU**.
❌ **Sem gerência de memória.**

## Fórmulas de escalonamento
```
Turnaround = conclusão − chegada
Waiting    = turnaround − burst            (tempo total na fila de prontos)
Response   = primeira execução − chegada    (1º acesso à CPU)
```
Métricas de sistema: utilização da CPU, throughput (processos/tempo), fairness.

## Estados (modelo de 5)
`New → Ready → Running → Exit`, com `Running ⇄ Ready` (preempção) e `Running → Blocked → Ready` (E/S).
- Running→Ready: **time-out/preempção**. Running→Blocked: **pedido de E/S**.
- Blocked→Ready (evento), **nunca** Blocked→Running.
- Suspensos (swapping, no disco): Ready/Suspend, Blocked/Suspend.

## Processo × Thread
- **Thread** = fluxo dentro do processo. Compartilha **código/dados/arquivos**; tem **pilha e registradores próprios**.
- Processo: isolado, criação cara, IPC via kernel, falha não propaga.
- Thread: compartilhada, criação barata (~100×), comunicação por globais, falha derruba tudo.
- `pthread_create` + **`pthread_join`** (sem join no main → processo morre).

## fork / wait / exec / exit
- `fork()` → pai recebe **PID do filho**; filho recebe **0**; erro **-1**.
- Pai e filho: **cópias independentes** das variáveis.
- `wait/waitpid`: bloqueia o pai e recolhe o término (não devolve resultado de cálculo).
- `exec`: substitui a imagem do processo (mesmo PID). `exit`: termina e libera recursos.

## IPC
`pipes/FIFO` (bytes, 1 direção) • `memória compartilhada` (baixo overhead, precisa sincronizar) • `filas de mensagens` (estruturado) • `sockets` (local/rede) • `sinais`.
> IPC resolve comunicação; **sincronização** resolve coordenação.

## Sincronização
- `contador++` = `LOAD; ADD; STORE` → **não atômico** → race condition / **atualização perdida**.
- Mutex correto: **`lock; seção crítica; unlock`**.
- Mutex normal: re-travar pela mesma thread = **deadlock de si mesma**.
- Seção crítica **mínima**: trabalho pesado **fora** do lock; sincronizar só a agregação.
- `join` = ciclo de vida; `mutex` = acesso a estado.
- Mecanismos: mutex, semáforo, variável de condição, operações atômicas (CAS).

## Deadlock
**4 condições de Coffman (todas simultâneas):** 1) exclusão mútua · 2) hold and wait · 3) sem preempção · 4) espera circular.
- **Prevenção** = quebrar ≥1 condição (ex.: **ordem global de locks** → quebra espera circular).
- **Evitação** = manter estado seguro (Banqueiro) · **Detecção** = procurar ciclos · **Recuperação** = abortar/preemptar/reverter.
- **deadlock ≠ starvation ≠ livelock** (starvation não exige ciclo).

## Algoritmos de escalonamento
| Algoritmo | Preemptivo | Forte | Fraco |
|---|---|---|---|
| FCFS | Não | simples | **convoy effect** |
| SJF | Não | **menor espera média** | estimar burst |
| SRTF | Sim | favorece curtos | starvation |
| Priority | Ambos | prioridade | starvation → **aging** |
| RR | Sim | responsividade | overhead × quantum |
| Multinível | Ambos | classes (fg RR / bg FCFS) | política entre filas |
| MLFQ | Sim | adapta (prioridade dinâmica) | complexidade |

- **SJF/SRTF**: menor burst/restante primeiro. Predição: `τ(n+1)=α·t(n)+(1−α)·τ(n)`.
- **RR**: fila circular; quem não termina **volta ao fim**; **chegadas durante o quantum entram antes da reentrada**; `q→∞ ⇒ ≈FCFS`; `q` minúsculo ⇒ overhead.
- **Priority**: menor número = maior prioridade (convenção da aula).

## Decisões rápidas
| Pergunta | Resposta |
|---|---|
| E/S bloqueante | Running → **Blocked** |
| Fim da E/S | Blocked → **Ready** |
| Time-out / preempção | Running → **Ready** |
| Filho do `fork()` recebe | **0** |
| Threads compartilham | código + dados globais |
| Threads NÃO compartilham | pilha + registradores |
| Evitar deadlock de 2 locks | **mesma ordem de aquisição** |
| Minimizar espera média (teórico) | **SJF** |
| Favorecer interativos | **RR / MLFQ** |
| Prevenir starvation de prioridade | **aging** |

## Pegadinhas finais
1. Running→Ready ≠ E/S. 2. Blocked→Ready, nunca Running. 3. `fork` filho = 0. 4. pai/filho não compartilham variáveis. 5. threads não compartilham pilha/registradores. 6. `wait` ≠ resultado de cálculo. 7. `++` não é atômico. 8. Coffman: quebrar **uma** condição previne. 9. espera ≠ resposta. 10. FCFS favorece CPU-bound.
