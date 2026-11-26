# Cheatsheet P2 — véspera de prova

## Hierarquia e alocação

```
Registradores → Caches L1/L2/L3 → RAM → SSD → HDD
 (rápido/caro/pequeno) ............ (lento/barato/grande)
```

| Conceito | Chave |
|---|---|
| Partição fixa | **fragmentação interna** (sobra presa na partição) |
| Partição variável | **fragmentação externa** (buracos espalhados) |
| Compactação | junta buracos; exige relocação dinâmica |
| Paginação | sem frag. externa; **interna** na última página |
| Segmentação | tamanhos variáveis; **externa** |

### Escolha de buraco
- **First-Fit**: primeiro suficiente desde o início.
- **Next-Fit**: primeiro suficiente desde a última alocação (inclui a sobra, circular).
- **Best-Fit**: menor suficiente.
- **Worst-Fit**: maior.
- Pedido ocupa o **início**; sobra fica livre na mesma posição.

## Relocação / proteção

```
físico = BASE + relativo      válido se 0 ≤ relativo < LIMITE
```
- LIMITE = **tamanho**; último endereço válido = LIMITE−1.
- MMU valida **todo** acesso no hardware; violação → trap/SIGSEGV; SO trata, P2 intacto.
- BASE/LIMITE só o SO altera (modo núcleo).

## Políticas da memória virtual (Stallings)

| Política | Pergunta |
|---|---|
| Fetch | quando trazer? (demanda × pré-paginação) |
| Placement | onde colocar? (quadro livre / nó NUMA) |
| Replacement | qual remover? (FIFO/LRU/OPT/Clock) |
| Resident set | quantos quadros por processo? |
| Scope | vítima de quais processos? (local/global) |
| Cleaning | quando gravar dirty? (na substituição / precleaning) |
| Buffering | listas de quadros livres/modificados |
| Load control | quantos processos ativos? (thrashing) |

## Algoritmos de substituição

| Algoritmo | Vítima | Acerto renova? | Observação |
|---|---|---|---|
| **FIFO** | mais antiga | não | sofre **Belady** |
| **LRU** | menos recentemente usada | **sim** | imune a Belady |
| **OPT** | uso mais distante no futuro | — | mínimo teórico, não implementável |
| **Clock** | 1ª com R=0 (R=1 → zera e avança) | sim (R=1) | pula quadros **bloqueados** sem alterar R |

- Após substituir no Clock, ponteiro avança para o próximo quadro.
- **Belady**: mais quadros pode gerar **mais** faltas (só FIFO entre os vistos).
- OPT ≤ LRU ≤ FIFO **em média**, não em toda sequência.

## Contagem de faltas — receita

1. Grade: colunas = refs, linhas = quadros; memória **vazia**.
2. Primeiro acesso a cada página distinta = falta compulsória.
3. FIFO: fila de chegada; acerto não mexe.
4. LRU: acerto move a página para "mais recente".
5. OPT: risco no futuro; remove o uso mais distante.
6. Clock: R por quadro, ponteiro, pular bloqueados.
7. Pré-paginação: falta de `p` traz `p` e `p+1` = **1 falta**; `p` antes de `p+1` na fila.
8. Página "desperdiçada" = trazida antecipadamente e expulsa **sem nunca ter sido referenciada**.

## Memória virtual — conceitos

- Página residente = na RAM. Swap/executável = **não** residente → acesso = falta.
- Conjunto residente = páginas do processo **na RAM**.
- Falta de página: trap → SO acha no apoio → quadro livre/vítima (grava dirty) → carrega → atualiza tabela → **reexecuta a instrução**.
- Thrashing: CPU baixa + paginação altíssima; remédios: load control, working set, mais quadros, substituição local.
- Working set = páginas usadas nas últimas Δ referências. PFF = ajusta quadros pela taxa de faltas.
- Memória virtual **não** acelera o disco; permite espaço virtual > RAM.

## E/S

| Registrador | CPU | Função |
|---|---|---|
| status | lê | busy/pronta/erro |
| control | escreve | comando |
| data-in | lê | dados do dispositivo |
| data-out | escreve | dados para o dispositivo |

| | Port-mapped | Memory-mapped |
|---|---|---|
| Espaço | separado | memória |
| Instruções | `IN`/`OUT` (x86) | `load`/`store` |
| Risco | — | ponteiro errado altera registrador |
| ARM/M1 | não tem | única forma |

- **Polling** = CPU pergunta (busy-wait); **Interrupção** = dispositivo avisa.
- **DMA** = controladora copia dispositivo↔RAM; CPU programa e é interrompida no fim; *cycle stealing*.
- Dispositivo de bloco (disco) × caractere (teclado). `ioctl()` = comando do driver.
- Bloqueante × não bloqueante × assíncrona. Buffering, caching, spooling.

## Arquivos

```
diretório: nome → ID
inode:     atributos + ponteiros p/ blocos
blocos:    conteúdo
```

| Evento | Nome | Inode | Tamanho | mtime | Hash |
|---|---|---|---|---|---|
| rename | muda | igual | igual | igual | igual |
| copiar | novo | **novo** | igual | preserva | igual |
| chmod | igual | igual | igual | igual | igual |
| conteúdo forjado | igual | igual | igual | igual | **muda** |

- Hash = só conteúdo. mtime pode ser forjado (`touch`, `os.utime`). ctime = atributos.
- Nome fica no diretório; extensão não prova tipo.
- **Magic numbers**: `%PDF` = `25 50 44 46`; PNG = `89 50 4E 47`; Windows EXE = `4D 5A` = `MZ`.

### Métodos de acesso
- **Sequencial**: em ordem (`read next`).
- **Direto/aleatório**: por número (`read n`, `seek`), sem ler anteriores.
- **Indexado**: por chave/índice.

### Aritmética (registros de T bytes, base 0)
```
início do registro n = n × T
após reset + k read next → ponteiro = k × T → próxima = registro k
```

### Links
- **Hard**: mesmo inode, contador de referências; sobrevive à remoção do nome original.
- **Soft**: arquivo com caminho; quebra se o alvo sumir (dangling).

### Locking
- **Advisory**: SO registra, não impede quem ignora.
- **Mandatory**: kernel intercepta `read`/`write`.

## Pegadinhas que mais derrubam

1. LIMITE é tamanho, não endereço (`<`, não `≤`).
2. LRU **renova no acerto**; FIFO não.
3. Clock dá 2ª chance a R=1; não remove a página apontada.
4. Quadro bloqueado por DMA não é vítima, mas os outros são.
5. Pré-paginação pode **aumentar** faltas.
6. Swap não é RAM.
7. Best-Fit não é sempre melhor; soma de buracos não garante alocação.
8. Renomear não muda inode nem hash.
9. `status` é lido, `control` é escrito.
10. Memory-mapped usa instruções comuns; port-mapped usa especiais.
