# Memória Virtual — teoria para a P2

> Fonte: `_pdfs/gm_memoria_virtual.pdf` (base Stallings, cap. 8) + Silberschatz cap. 9.
> É o tópico com mais questões da P2: 9 das 20.

## 1. Conceito

**Memória virtual** = abstração em que cada processo recebe um espaço de endereçamento próprio e contínuo, que pode ser **maior que a RAM**.

- Só as páginas **em uso** precisam estar na RAM (residentes); as demais ficam no **armazenamento de apoio** (*backing store*): área de swap/pagefile ou o próprio arquivo executável.
- A MMU traduz cada endereço virtual; o SO move páginas entre RAM e apoio.
- **Não** torna o disco tão rápido quanto a RAM: funciona porque a localidade faz a maioria dos acessos cair em páginas residentes.

| Aspecto | Memória real | Memória virtual |
|---|---|---|
| Onde existe | RAM física | espaço lógico + RAM + apoio |
| Capacidade percebida | módulos instalados | espaço de endereçamento + apoio |
| Latência | baixa | depende de a página estar residente |

## 2. Terminologia

- **Página residente**: está num quadro da RAM.
- **Página não residente**: está no apoio (swap ou executável).
- **Bit de presença (válido/inválido)**: 0 → acessar gera **falta de página**.
- **Conjunto residente (resident set)**: conjunto de páginas do processo que estão na RAM naquele momento.
- **Swap**: área em disco com páginas que saíram da RAM. **Não é memória principal**; acessar página no swap gera falta.
- **Página dirty (M=1)**: foi modificada; precisa ser gravada no disco antes de o quadro ser reutilizado.
- **Falta de página (page fault)**: a página referenciada não está em quadro nenhum.

### Tratamento de uma falta de página
1. MMU detecta bit de presença = 0 e gera trap.
2. SO localiza a página no apoio.
3. Obtém um quadro livre **ou** escolhe uma vítima (se a vítima for dirty, grava-a no disco antes).
4. Lê a página para o quadro; atualiza a tabela (presença = 1).
5. O processo **repete a instrução** que causou a falta.

## 3. Localidade

- **Temporal**: o que foi usado há pouco tende a ser usado de novo.
- **Espacial**: após acessar um endereço, tende a acessar endereços próximos.
- É o que justifica cache, TLB, prefetching e a própria memória virtual.

## 4. As políticas da memória virtual (Stallings)

A P2 cobra esta tabela. Decore a pergunta de cada política:

| Política | Pergunta que responde | Exemplos |
|---|---|---|
| **Fetch (busca)** | *Quando* trazer uma página? | paginação por demanda; pré-paginação |
| **Placement (posicionamento)** | *Onde* na memória física colocar? | qualquer quadro livre; em NUMA, nó mais próximo |
| **Replacement (substituição)** | *Qual* página remover? | FIFO, LRU, OPT, Clock |
| **Resident set** | *Quantos quadros* cada processo recebe? | alocação fixa ou variável |
| **Scope (escopo)** | De *quais processos* pode sair a vítima? | local (só do processo) ou global |
| **Cleaning (limpeza)** | *Quando* gravar páginas modificadas? | na substituição (demand) ou antecipada (precleaning) |
| **Buffering** | Como manter listas de quadros livres/modificados? | page buffering |
| **Load control** | *Quantos processos* manter ativos? | suspender processos para conter thrashing |

Mnemônico: **F**etch = quando entra; **P**lacement = onde fica; **R**eplacement = quem sai; **R**esident = quantos quadros; **S**cope = de quem pode sair; **C**leaning = quando limpar; **L**oad = quantos processos.

## 5. Política de busca (fetch)

### Paginação por demanda
- A página só é carregada quando é referenciada pela primeira vez (após falta).
- Nunca traz página inútil; mas gera faltas no início e a cada mudança de fase.

### Pré-paginação (prepaging)
- Ao tratar a falta de `p`, traz também `p+1`, `p+2`... (páginas seguintes), apostando na localidade espacial.
- Ganha quando o acesso é **previsível/sequencial** (ler arquivo grande do início ao fim).
- Perde quando o acesso é **aleatório** (tabela grande com posições sorteadas): gasta RAM e E/S com páginas que não serão usadas e pode expulsar páginas úteis.

> A escolha entre demanda e pré-paginação é uma aposta sobre o padrão de acesso. "A pré-paginação sempre reduz faltas" é **falso**.

## 6. Algoritmos de substituição

### FIFO
- Vítima = a página que está há **mais tempo** na memória (ordem de chegada).
- **Acerto não muda a ordem**.
- Simples; sofre a **anomalia de Belady**: aumentar o número de quadros pode **aumentar** as faltas.

### LRU (Least Recently Used)
- Vítima = a página **usada há mais tempo**.
- Todo acesso (inclusive acerto) renova a recência.
- Boa aproximação do ótimo, mas cara de implementar de forma exata (pilha/contador/timestamp).

### OPT / MIN (ótimo)
- Vítima = página cujo **próximo uso está mais distante** no futuro (ou que nunca mais será usada).
- Produz o **mínimo possível** de faltas; serve de referência.
- **Não é implementável**: o SO não conhece o futuro.

### Clock (segunda chance)
- Quadros em círculo com ponteiro e **bit R** (referência).
- Na falta: se `R=1`, zera `R` e avança (segunda chance); se `R=0`, é a vítima.
- Aproximação barata do LRU. Após a substituição, o ponteiro avança para o próximo quadro.
- **Quadro bloqueado (locked)**: não pode ser vítima (ex.: buffer de DMA em andamento). O ponteiro o **pula sem alterar o bit R**.

### Resumo comparativo

| Algoritmo | Vítima | Acerto altera algo? | Implementável? |
|---|---|---|---|
| FIFO | mais antiga | não | sim |
| LRU | menos recentemente usada | sim (renova recência) | sim (com custo) |
| OPT | uso mais distante no futuro | não importa | não |
| Clock | primeira com R=0 (dando 2ª chance a R=1) | sim (R=1) | sim |

> Em geral OPT ≤ LRU ≤ FIFO, **mas não em toda sequência**. FIFO pode bater LRU em casos específicos (a P2 tem um exemplo: 8 faltas FIFO × 9 LRU).

## 7. Alocação de quadros, escopo e thrashing

- **Alocação fixa**: cada processo recebe um número fixo de quadros.
- **Alocação variável**: o número de quadros do processo varia com o conjunto residente.
- **Substituição local**: a vítima é do próprio processo.
- **Substituição global**: a vítima pode ser de qualquer processo (mais eficiente, porém um processo pode prejudicar outro).
- **Thrashing**: processos sem quadros suficientes para suas páginas ativas passam a expulsar páginas que logo voltarão a usar. O sistema pagina loucamente e produz pouco trabalho útil.
  - Sintomas: uso de CPU baixo + altíssima taxa de paginação.
  - Remédios: **load control** (reduzir o grau de multiprogramação), alocar mais quadros, usar **working set**/PFF, substituição local.
- **Working set (WS)**: conjunto de páginas usadas nas últimas `Δ` referências. Aproxima a localidade atual; base do algoritmo **WSClock**.
- **PFF (Page Fault Frequency)**: ajusta quadros por processo conforme a taxa de faltas (aumenta se alta, reduz se baixa).
- **NUMA**: cada CPU tem memória local mais rápida; *placement* escolhe o nó próximo → latência menor.
- **Page buffering**: manter um pool de quadros livres e uma lista de páginas modificadas para reaproveitar sem esperar E/S.

## 8. Contando faltas — método à prova

1. Desenhe uma grade: colunas = referências, linhas = quadros.
2. Memória começa **vazia**: os primeiros acessos a páginas distintas são sempre falta (compulsórias).
3. FIFO: fila por ordem de chegada; acerto **não** reordena.
4. LRU: acerto **reordena** (página vai para o topo da recência).
5. OPT: em cada falta, olhe o futuro e risque a página com uso mais distante.
6. Clock: mantenha `R` por quadro, ponteiro, e **pule bloqueados**.
7. Pré-paginação: cada falta carrega `p` e `p+1` (se existir e não residente) **contando 1 falta**; `p` entra na fila antes de `p+1`.

## 9. Pegadinhas frequentes

- Swap **não** é RAM: página no swap = falta.
- Conjunto residente = páginas **na RAM** (não as do swap/executável).
- Pré-paginação pode **aumentar** faltas (acesso aleatório).
- Clock não remove a página apontada se `R=1`; dá segunda chance.
- Quadro bloqueado por DMA não é vítima, mas os outros continuam disponíveis.
- Belady: FIFO pode piorar com mais quadros; LRU e OPT nunca (propriedade de pilha).
- Limpar (cleaning) ≠ substituir: cleaning decide **quando gravar** páginas dirty.
- Load control ≠ resident set: load control é **quantos processos**; resident set é **quantos quadros por processo**.
