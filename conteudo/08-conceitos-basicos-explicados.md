# 08 — Conceitos básicos explicados do zero

> Objetivo: entender **o vocabulário** antes das fórmulas. Sem jargão sem explicação.

---

## Aula 0 — O problema que o SO resolve

Imagine um **restaurante com UM único cozinheiro** (essa é a **CPU**).

- Chegam vários **pedidos** (os **processos/threads**).
- O cozinheiro só consegue fazer **um prato por vez**.
- Então precisa existir: (a) uma **fila de pedidos** e (b) uma **regra de qual pedido fazer primeiro**.

Essa "regra de qual fazer primeiro" é o **escalonamento**. Se houvesse um cozinheiro por pedido, não precisaríamos de nada disso.

> No computador: a CPU executa **uma instrução por vez por núcleo**. Com dezenas de programas abertos, o SO **alterna** rapidamente entre eles para dar a ilusão de que tudo roda "ao mesmo tempo".

---

## Aula 1 — Processo e thread (revisão rápida)

- **Processo** = um **programa em execução**. Tem sua própria memória isolada (como um apartamento próprio).
- **Thread** = um **fluxo de execução dentro** do processo (vários moradores do mesmo apartamento, usando a mesma cozinha = memória).

O SO precisa **gerenciar** esses fluxos: quem roda, quando, e por quanto tempo. É aí que entram as filas e os estados.

---

## Aula 2 — A fila (bem simples)

**Fila** = lista de quem está esperando a vez. Ex.: fila do banco.

Para o SO, a fila mais importante é a **fila de prontos (ready queue)**: os fluxos que **poderiam rodar agora**, mas ainda não foram escolhidos.

Cuidado com a intuição: a fila **não** é uma fila única e simples em todo caso — há filas de **prontos**, de **bloqueados por E/S**, etc. O escalonador olha as filas certas.

---

## Aula 3 — Os estados: "onde está cada fluxo?"

Cada fluxo está num **estado** que diz o que ele pode fazer agora. Pense numa **fila de atendimento**:

| Estado | Em palavras simples | Analogia |
|---|---|---|
| **New** | acabou de ser criado, ainda sendo "cadastrado" | você chegou e está pegando a senha |
| **Ready** | **pode rodar agora**, só está esperando a vez na fila | senha na mão, esperando ser chamado |
| **Running** | está **rodando agora** na CPU | está no balcão sendo atendido |
| **Blocked** | **não pode** rodar: está esperando um **evento** (E/S, disco, rede) | foi buscar um documento no setor X — não adianta ser chamado |
| **Exit** | terminou | foi embora |

🔑 **A diferença mais importante da prova**:
- **Ready** = falta só a **CPU** (a vez).
- **Blocked** = falta um **evento externo** (a E/S acabar). Dar a CPU a ele **não ajuda**, porque ele não consegue progredir.

### Diagrama de estados
```
        (criado)                        (escalonador escolheu)
 [NEW] ───────────▶ [READY] ─────────────────────────────▶ [RUNNING] ──▶ [EXIT]
                       ▲                                      │  ▲
                       │        preempção / fim de quantum     │  │
                       └───────────────────────────────────────┘  │
                                                                   │ pede E/S (read)
                                                                   ▼
                       ┌───────── E/S terminou ──────────▶ [BLOCKED]
                       └──────────────────────────────────────────┘
```

### Contando como uma história (processo P qualquer)
1. `fork()` cria P → **New**.
2. SO admite P no sistema → **Ready** (entra na fila de prontos).
3. Escalonador escolhe P → **Running** (agora está na CPU).
4. Duas coisas podem acontecer enquanto roda:
   - P pede uma **leitura de arquivo** que não termina na hora → **Blocked** (sai da CPU).
     - Quando a leitura termina → volta para **Ready** (⚠️ **nunca** direto para Running).
   - O **tempo de fatia (quantum)** acaba ou chega algo mais prioritário → volta para **Ready** (isso é *preempção*).
5. P termina (`exit`) → **Exit**.

---

## Aula 4 — O escalonador: o "gerente da fila"

**Escalonador (scheduler)** = módulo do SO que **decide quem usa a CPU e quando**. Há três:

| Escalonador | Decide... | Com que frequência | Analogia |
|---|---|---|---|
| **Curto prazo** (CPU scheduler / **dispatcher**) | qual Ready vira **Running** | milissegundos (muito frequente) | quem o caixa chama **agora** |
| **Médio prazo** | quem sai da memória e vai pro **disco** (e volta) — *swapping* | quando falta memória | mandar alguém esperar no saguão |
| **Longo prazo** (job scheduler) | quais processos **entram** no sistema (New→Ready) | segundos/minutos | quantas senhas liberar na recepção |

- **Dispatcher** é quem **executa a decisão**: salva o contexto de quem sai, restaura o de quem entra e entrega a CPU.
- **Troca de contexto**: guardar "onde o processo parou" (registradores, **PC**) para poder retomar depois. Isso **custa tempo** e é chamado de **overhead** (o SO trabalha, mas o seu programa não avança).

> 💡 Nomes parecidos, papéis diferentes: **scheduler** = *decide*; **dispatcher** = *faz acontecer*.

---

## Aula 5 — Quando tirar a CPU de alguém?

Duas filosofias:
- **Não preemptivo**: o cozinheiro **termina o prato** antes de pegar outro (ninguém interrompe). Simples, poucas trocas. Ex.: FCFS, SJF.
- **Preemptivo**: o gerente pode **tirar o prato da mão** do cozinheiro no meio. Mais justo/responsivo, mais trocas. Ex.: SRTF, Round Robin.

**O que causa uma preempção?**
- acabou o **quantum** (fatia de tempo);
- chegou um processo **mais prioritário**;
- (SRTF) chegou um com **tempo restante menor**.

> Só existe preempção se o **relógio** ou um **evento** interromper. É por isso que "Running → Ready" no diagrama significa **preempção**, e não E/S (E/S é o próprio processo pedindo → vai para **Blocked**).

---

## Aula 6 — Por que isso tudo gera "espera, resposta, turnaround"

Como há **1 CPU para vários fluxos**, cada um passa tempo **esperando**: isso cria as métricas:

- **Espera (waiting)** = quanto tempo o fluxo ficou na **fila de prontos**.
- **Resposta (response)** = quanto tempo até ele **rodar pela 1ª vez** (importante no interativo).
- **Turnaround** = tempo **total** dentro do sistema (chegada → conclusão).

E como existem **várias regras possíveis** de escolher o próximo (FCFS, SJF, RR...), cada uma "vence" em uma métrica diferente. Daí nascem os algoritmos da Parte de escalonamento.

---

## Glossário relâmpago
- **CPU**: o "cozinheiro"; executa uma coisa por vez (por núcleo).
- **Ready queue**: fila de quem pode rodar e espera a vez.
- **Ready**: pode rodar, falta a CPU.
- **Running**: rodando agora.
- **Blocked**: esperando um **evento** (E/S), não a CPU.
- **Escalonador**: quem **decide** a ordem.
- **Dispatcher**: quem **entrega** a CPU (troca de contexto).
- **Quantum**: fatia de tempo no Round Robin.
- **Preempção**: tirar a CPU à força.
- **Overhead**: tempo do SO que não é progresso do seu programa.
- **Race condition**: resultado depende da ordem dos acessos.
- **Deadlock**: todos esperando uns aos outros, ninguém anda.
