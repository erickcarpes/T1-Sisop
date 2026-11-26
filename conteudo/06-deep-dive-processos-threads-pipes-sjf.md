# 06 — Deep dive: Processos × Threads, Pipes e SJF

Material para os 3 pontos que você marcou: **processos × threads**, **pipes (IPC)** e **SJF + métricas de espera/resposta**.

---

# PARTE A — Processos × Threads

## A.1 A ideia central

Pense num **prédio**:
- cada **processo** é um **apartamento**: tem endereço próprio, chave própria, água/luz próprios. Se um apartamento pega fogo (crash), os outros não sentem.
- cada **thread** é um **morador do mesmo apartamento**: todos usam a **mesma cozinha, geladeira e sala** (memória do processo), mas cada um tem sua **cama e escova de dentes** (pilha e registradores).

> **Frase-chave (cai na prova):** threads do mesmo processo **compartilham** código e dados globais, mas têm **pilha e registradores próprios**.

## A.2 O que é compartilhado e o que é privado (threads)

| Recurso | Processo | Thread |
|---|---|---|
| Código (text) | próprio | **compartilhado** |
| Variáveis globais / heap | próprio | **compartilhado** |
| Arquivos abertos, sinais | próprio | **compartilhado** |
| **Pilha (stack)** | — | **privada** |
| **Registradores (PC, SP…)** | — | **privados** |

👉 Consequência prática: para uma thread **comunicar** com outra do mesmo processo, basta usar uma **variável global**. Para **processos** (apartamentos diferentes), isso **não** funciona — precisa de **IPC** (Parte B).

## A.3 Custo e isolamento

| | Processo | Thread |
|---|---|---|
| Isolamento de falhas | **alto** (uma falha não derruba as outras) | **baixo** (uma thread derruba o processo todo) |
| Custo de criação | alto (novo espaço de endereçamento/tabela de páginas) | **baixo** (~100× mais rápido) |
| Troca de contexto | pesada | leve |
| Comunicação | difícil (via kernel/IPC) | fácil (globais) |

## A.4 Criação: `fork()` vs `pthread_create()`

### Processos — `fork()`
Cria um **novo processo** que é uma **cópia** do pai. Retornos:
- **filho**: `0`
- **pai**: o **PID do filho** (> 0)
- **erro**: `-1`

⚠️ Pai e filho têm **cópias independentes** das variáveis — mudar uma **não** muda a outra.

### Threads — POSIX `pthread`
```c
pthread_create(&t, NULL, func, NULL);   // "liga" uma função em paralelo
pthread_join(t, NULL);                  // main espera a thread terminar
```
⚠️ Sem `pthread_join`, se o `main` terminar, **o processo morre e derruba todas as threads**.

## A.5 O perigo das threads: condição de corrida

Como threads **compartilham** globais, dois fluxos incrementando o mesmo `x` sem sincronização podem se sobrescrever:
```
sem mutex:            Thread1 lê x=10
                      Thread2 lê x=10      ← mesma leitura!
                      Thread1 escreve 11
                      Thread2 escreve 11   → x=11 (errado, queria 12)
```
A solução é a **região crítica** protegida por **mutex** (Parte D do guia 01).

## A.6 Quando usar cada um?
- **Threads** → quando os fluxos **compartilham muitos dados** e você quer **desempenho** (ex.: processar uma matriz em partes).
- **Processos** → quando você quer **segurança/isolamento** (ex.: uma parte instável que pode falhar sem derrubar o resto).

---

# PARTE B — Pipes (IPC)

## B.1 O que é um pipe?

Um **pipe** é um **canal de bytes unidirecional** mantido pelo **kernel**, ligando dois processos (normalmente pai e filho).

🖼️ **Analogia:** um **cano de água** entre dois cômodos. De um lado você **joga água** (escreve), do outro **sai água** (lê). É **1 sentido só**: se quiser conversa nos dois sentidos, precisa de **dois canos**.

## B.2 Os dois descritores

`pipe(fd)` devolve **dois descritores de arquivo** num vetor de 2 posições:

| Descritor | Usa-se para |
|---|---|
| `fd[0]` | **ler** (a "boca" de saída do cano) |
| `fd[1]` | **escrever** (a "boca" de entrada) |

A chamada `pipe(fd)` cria o cano; depois do `fork()`, **pai e filho herdam os mesmos dois descritores** — por isso conseguem usar o cano para conversar.

## B.3 A regra de ouro: feche a ponta que não usa

Cada processo fecha a extremidade que **não** vai usar:
- quem vai **escrever** fecha `fd[0]`;
- quem vai **ler** fecha `fd[1]`.

⚠️ Por que? Porque `read()` **bloqueia** esperando dados e só retorna **0 (fim/EOF)** quando **todas** as extremidades de **escrita** estiverem fechadas. Se o leitor deixar sua cópia de `fd[1]` aberta, nunca vê o fim → **trava**.

## B.4 Comportamento do `read()`
- Se há dados → devolve o que leu.
- Se **não** há dados mas alguém ainda pode escrever → **bloqueia**.
- Se não há dados e **todas as pontas de escrita fecharam** → devolve **0** (fim de arquivo).

## B.5 Exemplo completo (compilável) — filho escreve, pai lê

```c
#include <stdio.h>
#include <unistd.h>
#include <string.h>
#include <sys/wait.h>

int main(void) {
    int fd[2];
    pipe(fd);                       // cria o canal

    if (fork() == 0) {              // FILHO
        close(fd[0]);               // não vai ler -> fecha a leitura
        const char *msg = "ola pai, sou o filho";
        write(fd[1], msg, strlen(msg)); // joga bytes no cano
        close(fd[1]);               // terminou de escrever -> fecha
    } else {                        // PAI
        close(fd[1]);               // não vai escrever -> fecha a escrita
        char buf[64];
        ssize_t n = read(fd[0], buf, sizeof(buf) - 1); // lê do cano
        buf[n] = '\0';
        printf("Pai recebeu: %s\n", buf);
        close(fd[0]);
        wait(NULL);
    }
    return 0;
}
```
> Esse é o **padrão de prova** (Q4 da revisão): filhos produzem parciais → `pipe` leva ao pai → `wait` recolhe os filhos.

## B.6 Pipes anônimos × FIFOs (nomeados)
- **`pipe()` (anônimo)** — só existe entre processos com **parentesco** (herdado do `fork`). Simples e local.
- **FIFO / `mkfifo()`** — tem nome no sistema de arquivos; permite processos **sem parentesco** se comunicarem.

## B.7 Limitações e alternativas de IPC

| Mecanismo | Característica |
|---|---|
| **Pipe/FIFO** | fluxo de **bytes**, **1 direção**, sem estrutura |
| **Memória compartilhada** | rápido (baixo overhead), mas **exige sincronização** |
| **Fila de mensagens** | mensagens **discretas/estruturadas** via kernel |
| **Sockets** | local ou **rede**; stream ou datagrama |
| **Sinais** | notificação simples (não carrega estrutura) |

✅ **Resumo:** IPC resolve **comunicação**; mutex/semáforo resolvem **coordenação**.

---

# PARTE C — SJF e cálculos de espera/resposta

## C.1 As 3 fórmulas (decore!)

```
Turnaround (retorno) = conclusão − chegada
Waiting    (espera)  = turnaround − burst      (= tempo total na fila de prontos)
Response   (resposta)= primeira execução − chegada   (= 1º acesso à CPU)
```

🧠 **Intuição:**
- **Espera** = quanto tempo o processo ficou **parado esperando**.
- **Resposta** = quanto tempo até ele **começar a rodar pela 1ª vez** (importante em sistemas interativos).
- **Turnaround** = tempo **total** dentro do sistema (espera + execução + qualquer nova espera).

## C.2 Método para resolver QUALQUER questão de escalonamento
1. Monte a **timeline** (diagrama de Gantt) aplicando a política ao conjunto.
2. Para cada processo, anote: **chegada**, **burst**, **1º acesso**, **conclusão**.
3. Aplique as 3 fórmulas.
4. Tire as **médias** (some e divida por N).

## C.3 SJF — Shortest Job First (não preemptivo)
Regra: entre os processos **já disponíveis**, escolha o de **menor CPU burst** e rode-o **até terminar**.

### Exemplo 1 — todos chegam em t = 0
P1=7, P2=3, P3=5, P4=2.

Ordem (menor burst primeiro): **P4(2) → P2(3) → P3(5) → P1(7)**.
```
P4 | P2  | P3    | P1
0  2    5       10        17
```
- Esperas (início − chegada, chegada=0): P4=0, P2=2, P3=5, P1=10.
- **Espera média = (0+2+5+10)/4 = 17/4 = 4,25.**

### Exemplo 2 — chegadas diferentes
| Proc | Chegada | Burst |
|---|---|---|
| P1 | 0 | 7 |
| P2 | 2 | 4 |
| P3 | 4 | 1 |
| P4 | 5 | 4 |

Passo a passo:
- t=0: só P1 → **P1 roda 0→7**.
- t=7: disponíveis P2(4), P3(1), P4(4) → menor = **P3** roda 7→8.
- t=8: P2(4), P4(4) → empate, **P2** roda 8→12.
- t=12: **P4** roda 12→16.

Espera = conclusão − chegada − burst:
- P1 = 7−0−7 = 0
- P2 = 12−2−4 = 6
- P3 = 8−4−1 = 3
- P4 = 16−5−4 = 7
- **Espera média = (0+6+3+7)/4 = 4.**

> Compare com **FCFS** no mesmo conjunto: P1 0→7, P2 7→11, P3 11→12, P4 12→16 → esperas 0, 5, 7, 7 → média 4,75. **SJF ganhou.**

### C.3.1 SRTF — a versão **preemptiva** do SJF
Mesmo conjunto do Exemplo 2, mas a cada evento compara o **tempo restante** e pode **interromper**:
```
P1 | P2 | P3 | P2 | P4 | P1
0  2  4  5  7  11    16
```
Esperas: P1=9, P2=1, P3=0, P4=2 → **média (9+1+0+2)/4 = 3.** Ainda melhor, mas pode **starvar** jobs longos.

⚠️ **Cuidado nº1 do SRTF: o processo preemptado VOLTA.** Ele não é descartado — fica na fila com o **tempo restante**.

Segundo exemplo: P1 arr0 b8; P2 arr1 b4; P3 arr2 b9; P4 arr3 b5.
- t=1 chega P2 (restante 4 < P1 restante 7) → P1 é interrompido e **guardado com 7**.
- P2 roda 1→5. Em t=5 os restantes são P1=7, P4=5, P3=9 → menor = **P4**.
- P4 roda 5→10; depois **P1 volta** 10→17; por fim **P3** 17→26.
```
P1 | P2   | P4    | P1      | P3
0  1  5       10        17        26
```
Espera = conclusão − chegada − burst: P1=17−0−8=9, P2=5−1−4=0, P3=26−2−9=15, P4=10−3−5=2
→ **média = 26/4 = 6,5** (melhor que o SJF não preemptivo do mesmo conjunto: 7,75).

✅ **Teste de sanidade do Gantt:** a soma dos pedaços de cada processo **tem que bater com o burst**. Aqui: P1 = 1 + 7 = 8 ✓.

### C.3.2 O ponto fraco do SJF
- Precisa **estimar** o próximo burst (na prática): `τ(n+1) = α·t(n) + (1−α)·τ(n)`.
- Job longo pode **nunca** rodar se sempre chegam jobs curtos (starvation).

## C.4 Tabela-resumo das políticas
| Algoritmo | Preemptivo? | Vence em | Fraqueza |
|---|---|---|---|
| FCFS | Não | simplicidade | convoy effect |
| **SJF** | Não | **menor espera média** | estimar burst / starvation |
| SRTF | Sim | curtos | starvation |
| Priority | Ambos | prioridade | starvation (→ aging) |
| RR | Sim | resposta (interativos) | overhead × quantum |

## C.5 Exercícios (tente antes de ver a resposta)

**1)** P1=6, P2=8, P3=7, P4=3, todos em t=0, SJF não preemptivo. Espera média?
<details><summary>Resposta</summary>Ordem P4(3), P1(6), P3(7), P2(8). Esperas 0,3,9,16 → média **28/4 = 7**.</details>

**2)** P1 arr0 b7, P2 arr2 b4, P3 arr4 b1, P4 arr5 b4, SJF não preemptivo. Espera média?
<details><summary>Resposta</summary>**4** (Exemplo 2 acima).</details>

**3)** P1=5, P2=3, P3=1, todos em t=0, RR quantum=2. Espera média e resposta média?
<details><summary>Resposta</summary>Gantt: P1[0,2) P2[2,4) P3[4,5) P1[5,7) P2[7,8) P1[8,9). Espera média **13/3**; resposta média **2**.</details>
