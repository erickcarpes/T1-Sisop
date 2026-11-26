# Visão geral da disciplina — 98700-04 Sistemas Operacionais

> Fonte: `_pdfs/plano_de_ensino.pdf` (Plano de Ensino oficial) + estrutura do Moodle da turma 330 (2026/2).
> Turma 330 · Prof. Filipo Novo Mór · 4 créditos · 60 h · presencial · TDE 6 h.

## Identificação

- **Disciplina:** Sistemas Operacionais (98700-04)
- **Escola:** Politécnica — PUCRS
- **Professor:** Filipo Novo Mór (`Filipo.mor@pucrs.br` · filipomor.com)
- **Repositório da disciplina:** `github.com/ProfessorFilipo/Aulas_SisOp`

## Ementa

Organização básica de sistemas operacionais; evolução da estrutura e funcionamento; processos e mecanismos de sincronização entre processos que compartilham memória e sua implementação; exemplos práticos de criação e sincronização; algoritmos de escalonamento; comunicação inter-processos; **deadlock**; **gerenciamento de memória**, **gerenciamento de entrada e saída** e **gerenciamento de arquivos**, com análise e discussão de problemas relacionados.

## Objetivos de aprendizagem

1. Compreender as funcionalidades e abstrações providas por um SO.
2. Compreender a estrutura de um SO a partir do gerenciamento de recursos.
3. Conhecer componentes, algoritmos e técnicas de construção de um SO.
4. Compreender mecanismos de suporte à concorrência (comunicação e sincronização).
5. Refletir sobre o desempenho observado a partir das técnicas e algoritmos empregados.

## Conteúdo programático (unidades)

| Unidade | Tema | Onde está documentado |
|---|---|---|
| **01** | Introdução a SO: definição, evolução, estrutura, serviços, chamadas de sistema, interrupções, proteção/segurança | `01-guia-de-estudo.md`, `08-conceitos-basicos-explicados.md` |
| **02** | Gerência de processos: estados, PCB, escalonadores, troca de contexto, algoritmos, criação/finalização (zumbis/órfãos) | `01-`, `03-`, `06-`, `09-` |
| **03** | Suporte a concorrência: threads e modelos, Pthreads, condição de corrida, exclusão mútua, TSL, semáforos, IPC (memória compartilhada, mensagens, pipes, sockets) | `06-`, `10-` |
| **04** | Gerência de memória: swapping, alocação contígua, segmentação, paginação (multinível/invertida/segmentada), memória virtual, demanda, copy-on-write, substituição de páginas | `13-gerencia-memoria.md`, `14-memoria-virtual.md` |
| **05** | Gerência de arquivos: arquivos, diretórios, implementação de sistemas de arquivos, proteção, segurança | `16-sistema-arquivos.md` |
| **06** | Gerência de E/S: dispositivos, controladores, drivers | `15-entrada-saida.md` |

Detalhes do plano que valem revisão:
- Unidade 02 inclui **escalonadores de curto, médio e longo prazo** e algoritmos monoprocessados/multiprocessados (melhor esforço e tempo real).
- Unidade 03 inclui **modelos multithreads** (1:1, N:1, N:N) e Pthreads (IEEE 1003.1c).
- Unidade 04 inclui **paginação multinível, invertida e segmentação paginada**, além de **copy-on-write**.
- Unidade 05 pede estudar um sistema de arquivos real de domínio público (ex.: Linux).
- Unidade 06 pede estudo de caso real do subsistema de E/S do Linux.

## Avaliação

```
G1 = (P1 + P2 + TP) / 3
```

- **P1** — unidades 01, 02 e 03.
- **P2** — unidades 04, 05 e 06.
- **TP** — média dos trabalhos práticos (Trabalho 01 e Trabalho 02 no Moodle).

## Cronograma observado no Moodle (2026/2)

| Semana | Período | Conteúdo/atividade |
|---|---|---|
| 01 | 04/08–06/08 | Introdução |
| 02 | 11/08–13/08 | Processos |
| 03 | 18/08–20/08 | Threads |
| 04 | 25/08–27/08 | Concorrência/sincronização |
| 05 | 01/09–03/09 | Sincronização/IPC |
| 06 | 08/09–10/09 | Deadlock · **Trabalho 01** |
| 07 | 15/09–17/09 | Escalonamento |
| 08 | 22/09–24/09 | Revisão/lista |
| 09 | 29/09–01/10 | Fechamento P1 |
| 10 | 06/10–08/10 | **Revisão P1** |
| — | — | **P1** (idêntica à revisão) |
| 12 | 27/10–29/10 | **Gestão de E/S** (cap. 13) |
| 13 | 03/11–05/11 | **Gerenciamento de Arquivos** (cap. 11) + prática IO/arquivos · **Trabalho 02** (entrega 26/11) |
| 14–15 | (seções ocultas) | Gerência de memória e memória virtual |
| 16 | 24/11–26/11 | **Revisão P2** + gabarito + material adicional |
| — | 26/11/2026 | **P2** |

## Material da disciplina

- Slides de E/S: `_pdfs/gestao_io.pdf` (cap. 13, Silberschatz).
- Slides de arquivos: `_pdfs/gestao_arquivos.pdf` (cap. 11, Silberschatz).
- Slides de memória: `_pdfs/gm_esquemas.pdf` e `_pdfs/gm_memoria_virtual.pdf`.
- Listas: `_pdfs/gm_exercicios_revisao.pdf`, `_pdfs/arquivos_exercicios_revisao.pdf`, `_pdfs/lista_100_exercicios.pdf`.
- Práticas: `_pdfs/atividade_pratica_gerencia_memoria.pdf`, `_pdfs/atividade_pratica_arquivos_es.pdf`.
- Revisão P2: `_pdfs/p2_revisao.pdf`, `_pdfs/p2_revisao_gabarito.pdf`, `_pdfs/p2_material_adicional_*.pdf`.
- Repositório: práticas `Gestao_IO` (`01_hardware.py`, `02_polling_vs_interrupcao.py`, `03_dispositivos_ioctl.py`), `Pratica_Arquivos_ES`, `Pratica_Deteccao_Virus`, `Trabalho_IO_2026II`, além de `simuladorLRU.c`, `simuladorSwap.c`, `fifo_pages.c` e `comparacao_FIFO_LRU.c`.

## Bibliografia

**Básica:** Silberschatz, Galvin & Gagne — *Operating System Concepts* (7ª ed. e posteriores); Stallings — *Operating Systems: Internals and Design Principles*; Tanenbaum & Woodhull — *Sistemas Operacionais: Projeto e Implementação*.

**Adicional:** Deitel — *Sistemas Operacionais*; Lewis & Berg — *Threads Primer*; Kerrisk — *The Linux Programming Interface*; Shotts — *The Linux Command Line*; Costa — *Sistemas Operacionais: Programação Concorrente com Pthreads*.

## Observações da Semana 16 (valem para a prova)

- A P2 permite **uma folha A4 de consulta manuscrita** (100% à mão, a caneta), identificada com nome, matrícula, data e assinatura, entregue junto com a grade de respostas; uso individual e não emprestável.
- A grade de respostas também precisa ser identificada e assinada.
- O material de revisão inclui 20 questões oficiais (com gabarito comentado) + pasta com 20 questões adicionais.
