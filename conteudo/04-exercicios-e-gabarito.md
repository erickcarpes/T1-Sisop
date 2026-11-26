# 04 — Exercícios, listas e gabaritos

Todos os PDFs originais estão em [`_pdfs/`](_pdfs) e o texto extraído em [`_txt/`](_txt).

## Inventário do material baixado do Moodle

| Arquivo (em `_pdfs/`) | Conteúdo | Relevância p/ prova |
|---|---|---|
| `revisao_pre_prova_processos.pdf` | **Revisão pré-prova + gabarito** (10 questões) | ⭐⭐⭐ (fonte principal) |
| `aula_sincronizacao_deadlock_ipc.pdf` | Aula: gerência do processador, sincronização, **deadlock**, IPC, algoritmos | ⭐⭐⭐ |
| `escalonamento_de_processos.pdf` | Slides de escalonamento (FCFS/SJF/SRTF/Priority/RR/Multinível) | ⭐⭐⭐ |
| `processos_e_threads_posix.pdf` | Processos, PCB, `fork`, threads POSIX, mutex, IPC | ⭐⭐⭐ |
| `processos_threads_aprofundamento.pdf` | Aprofundamento processos/threads (48 pág.) | ⭐⭐ |
| `processos_v1.pdf` | Slides de processos | ⭐⭐ |
| `processos_estruturas_controle.pdf` | BCP, estados, escalonadores, troca de contexto | ⭐⭐⭐ |
| `ctrl_processos_unix.pdf` | Controle de processos no Unix | ⭐⭐ |
| `silberschatz_ch3_processos.pdf` | Cap. 3 (Processes) do Silberschatz | ⭐⭐ |
| `lista_100_exercicios.pdf` | **100 questões** de Processos/IPC/Sincronização/Deadlock + gabarito | ⭐⭐⭐ |
| `aula04_revisao_com_gabarito.pdf` | Lista Processos/Estruturas de Controle + **gabarito** | ⭐⭐ |
| `aula04_pratica_com_gabarito.pdf` | Atividade prática (dinâmica) + gabarito | ⭐⭐ |
| `revisao_programacao_c.pdf` / `_gabarito.pdf` | 20 exercícios de C (fork/wait/exec/FCFS/SJF/RR) + soluções | ⭐ |
| `atividade_pratica_gerencia_memoria.pdf` | Atividade de memória (Semana 10) | fora do escopo da prova |
| `gm_exercicios_revisao.pdf`, `gm_esquemas.pdf`, `gm_memoria_virtual.pdf` | Materiais de Gerência de Memória | fora do escopo da prova |

---

## A) Lista 100 Exercícios (a mais próxima do estilo da prova)

Escopo: processos, estados, estruturas de controle, `fork/wait`, threads POSIX, IPC, memória compartilhada, pipes, sockets, filas de mensagens, sinais, race conditions, regiões críticas, mutexes, semáforos, variáveis de condição, operações atômicas e deadlock.

**Seções (numeração das questões):**
- **1. Processos e Threads** → Q1–Q35
- **2. Comunicação entre Processos (IPC)** → Q36–Q65
- **3. Sincronização de Threads** → Q66–Q79
- **4. Deadlock e padrões de seção crítica** → Q80–Q100

### Gabarito rápido (1–100)
```
1 C   2 E   3 E   4 D   5 C   6 D   7 E   8 C   9 C   10 D
11 D  12 B  13 A  14 B  15 D  16 E  17 A  18 C  19 B  20 E
21 C  22 D  23 B  24 E  25 E  26 C  27 E  28 A  29 A  30 C
31 A  32 A  33 C  34 D  35 A  36 B  37 A  38 C  39 E  40 E
41 B  42 D  43 C  44 A  45 B  46 B  47 E  48 B  49 C  50 E
51 E  52 A  53 A  54 D  55 A  56 D  57 D  58 E  59 B  60 E
61 B  62 A  63 B  64 E  65 E  66 A  67 B  68 B  69 C  70 E
71 E  72 A  73 A  74 D  75 B  76 E  77 C  78 A  79 B  80 A
81 A  82 E  83 A  84 E  85 D  86 D  87 D  88 C  89 E  90 A
91 B  92 E  93 D  94 D  95 A  96 E  97 A  98 B  99 C  100 C
```
> Os comentários completos de cada resposta estão no PDF `lista_100_exercicios.pdf` (seção "Parte II — Gabarito Comentado", a partir da pág. 20) e em `_txt/lista_100_exercicios.txt` (linha 1006+).

**Temas-chave comentados no gabarito (vale reler):**
- Q79–81: threads → memória compartilhada; deadlock = impasse por dependências mútuas; espera circular A↔B.
- Q82–86: as 4 condições de Coffman e a ideia de **prevenção** (impedir ≥1 condição).
- Q87: **deadlock ≠ starvation ≠ livelock**.
- Q88–90: seção crítica mínima; ordem global de locks previne espera circular.
- Q95–100: padrão **"calcular localmente e sincronizar só a agregação"** (seção crítica mínima).

---

## B) Lista "Processos e Estruturas de Controle" (Aula 04, 15 questões)

**Gabarito:** `1-B | 2-C | 3-B | 4-C | 5-C | 6-B | 7-C | 8-D | 9-C | 10-B | 11-B | 12-C | 13-B | 14-C | 15-B`

Pontos cobertos: diferença programa×processo (B), função do BCP (C), contexto de execução = registradores/PC/SP (B), estado Blocked = espera evento (C), **Running→Ready por time-out/preempção** (C), escalonador de curto prazo (B), overhead da troca de contexto (C), I/O-bound (D), swapping = curto→disco (C), PC = próxima instrução (B), Ready/Suspend = no disco (B), `fork()` cria cópia (C), tabelas de memória (B), **Event Wait: Running→Blocked** (C), PID identifica o processo (B).

---

## C) Atividade Prática "O Elo do Processamento" (Aula 04) — gabarito resumido

1. `fork()` → filho nasce em **New**; no BCP criam-se PID, PID do pai, ID do usuário.
2. `read()` bloqueante → **Blocked**; registra na I/O Table / File Table.
3. Time-out → expirou a **fatia de tempo** (preempção); salva **PC, registradores e flags** no BCP.
4. Swapping → **Ready/Suspend** ou **Blocked/Suspend**; ponteiros p/ tabelas de páginas/segmentos.
5. Prioridade → decide o **escalonador de curto prazo**; prioridade fica nas informações de controle do BCP.
6. Término de E/S → **Blocked → Ready** (nunca direto para Running).
7. Pouca E/S → **CPU-bound**; histórico de accounting no BCP.
8. `exit()` → **Exit**; S.O. fecha arquivos e libera recursos do BCP.
9. Dispatcher restaura o **PC** a partir do valor salvo no **BCP** do processo escolhido.
10. Muitas trocas (ex.: 1000/s) → **alto overhead** (tempo do S.O. subtrai tempo útil do usuário).

---

## D) Revisão de Programação em C (20 exercícios práticos)

Lista em `revisao_programacao_c.pdf`; soluções comentadas em `revisao_programacao_c_gabarito.pdf` (também em `_txt/revisao_programacao_c_gabarito.txt`). Cobre par/ímpar, vetores, ponteiros, `malloc`/`realloc`, `struct Processo`, arquivos, `fork()`, `wait()`, `exec()` e implementação de **FCFS, SJF e Round Robin** — ótimo para treinar a parte de código da prova.

---

## E) "Lista de Exercícios de Revisão" da Semana 09

⚠️ É de **gerência de memória** (Semana 09), **fora do escopo** desta prova. Se quiser, os PDFs estão em `_pdfs/gm_*.pdf`.
