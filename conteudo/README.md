# Sistemas Operacionais — Conteúdo de Estudo

Material consolidado a partir do Moodle da disciplina **98700-04 – Sistemas Operacionais (Turma 330, Prof. Filipo Mór, 2026/2)**.

O repositório cobre **as duas provas**:

- **P1** — processos, threads, IPC, sincronização, deadlock e escalonamento (arquivos `01`–`12`).
- **P2** — gerência de memória, memória virtual, E/S e sistema de arquivos (arquivos `13`–`21`).

> **Padrão observado:** na P1 a prova foi **idêntica à revisão pré-prova**. Para a P2, a aposta de maior retorno é dominar a revisão de 20 questões (`17-...`), sabendo **refazer as contas** — não apenas decorar as letras.

## P2 — escopo e fontes

> Gerência de memória, memória virtual, gestão de E/S e interface/sistema de arquivos.
> 20 questões, 5 alternativas, 1 correta. Salvo indicação contrária: 1 KB = 1.024 bytes e quadros começam vazios.

Fontes: `p2_revisao.pdf` + `p2_revisao_gabarito.pdf` (Semana 16), `p2_material_adicional_*.pdf` (pasta de revisão), `gestao_io.pdf` (Semana 12), `gestao_arquivos.pdf` + `arquivos_exercicios_revisao.pdf` (Semana 13), `gm_esquemas.pdf`, `gm_memoria_virtual.pdf`, `gm_exercicios_revisao.pdf` e `atividade_pratica_gerencia_memoria.pdf`.

### Como usar (P2)

| Arquivo | Para que serve |
|---|---|
| [`00-visao-geral-disciplina.md`](00-visao-geral-disciplina.md) | Ementa, unidades, avaliação (G1 = (P1+P2+TP)/3), cronograma e mapa do material |
| [`13-gerencia-memoria.md`](13-gerencia-memoria.md) | Hierarquia, alocação contígua, fragmentação, FF/NF/BF, BASE/LIMITE, paginação e segmentação |
| [`14-memoria-virtual.md`](14-memoria-virtual.md) | Demanda × prepaging, as 8 políticas, FIFO/LRU/OPT/Clock, thrashing, working set |
| [`15-entrada-saida.md`](15-entrada-saida.md) | Barramentos, controladoras, 4 registradores, port × memory-mapped, polling, interrupções, DMA |
| [`16-sistema-arquivos.md`](16-sistema-arquivos.md) | Atributos, inode × diretório × blocos, acesso, links, locking, magic numbers, alocação em disco |
| [`17-p2-revisao-resolvida.md`](17-p2-revisao-resolvida.md) | **As 20 questões da revisão, resolvidas passo a passo** |
| [`18-cheatsheet-p2.md`](18-cheatsheet-p2.md) | Resumo de véspera: tabelas, fórmulas, receitas de simulação |
| [`19-material-adicional-drill.md`](19-material-adicional-drill.md) | Gabarito + ideia-chave das 20 questões extras do professor |
| [`20-plano-de-estudo-p2.md`](20-plano-de-estudo-p2.md) | Roteiro de 3h e de 45 min, autoteste e erros que mais custam pontos |
| [`21-cola-a4.md`](21-cola-a4.md) | Layout para a folha A4 manuscrita permitida na prova |
| `_pdfs/` | PDFs originais baixados do Moodle |
| `_txt/` | Texto extraído dos PDFs (grep-friendly) |

### Roteiro sugerido (P2, 3h)

1. `18-cheatsheet-p2.md` (10 min).
2. Resolver as 20 questões **sem consultar** (30 min).
3. Corrigir em `17-...` e refazer em papel as simulações Q01, Q13, Q16 e Q18 (30 min).
4. Teoria dos tópicos com erro: `13-`…`16-` (30 min).
5. `19-material-adicional-drill.md` (25 min).
6. Montar a `21-cola-a4.md` à mão (25 min).

---

## P1 — escopo e fontes

> Processos, threads, estados, criação e coordenação, IPC, sincronização, **deadlock** e **escalonamento da CPU**.
> **Não há questões de gerenciamento de memória.**

Formato: 10 questões de múltipla escolha, 5 alternativas, 1 correta. Pseudocódigo ≈ código C. Chamadas de sistema bem-sucedidas salvo indicação contrária; desconsidere overhead de escalonamento quando indicado.

| Arquivo | Para que serve |
|---|---|
| [`01-guia-de-estudo.md`](01-guia-de-estudo.md) | Teoria completa, tópico por tópico, com pegadinhas de prova |
| [`02-revisao-pre-prova-resolvida.md`](02-revisao-pre-prova-resolvida.md) | As 10 questões da revisão do professor, resolvidas e comentadas |
| [`03-escalonamento-exemplos-resolvidos.md`](03-escalonamento-exemplos-resolvidos.md) | Cálculo passo a passo de FCFS/SJF/SRTF/Priority/RR com timelines |
| [`04-exercicios-e-gabarito.md`](04-exercicios-e-gabarito.md) | Onde estão as listas + **gabarito rápido das 100 questões** |
| [`05-cheatsheet.md`](05-cheatsheet.md) | Fórmulas, tabela de algoritmos, condições de Coffman (revisão de véspera) |
| `06`–`12` | Aprofundamentos: processos/threads/pipes/SJF, overview, conceitos, SJF×RR, sincronização, deadlock |

### Roteiro sugerido (P1, 2h)

1. Ler o `05-cheatsheet.md` (10 min) para fixar o "mapa".
2. Ler o `01-guia-de-estudo.md` (40 min), marcando dúvidas.
3. Refazer as 10 questões da revisão SEM olhar o gabarito, depois conferir em `02-...` (30 min).
4. Treinar escalonamento com `03-...` (20 min).
5. Resolver uma amostra da Lista 100 (seções 6–9 do `04-...`) (20 min).
