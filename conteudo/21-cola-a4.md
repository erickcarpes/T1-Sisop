# Cola A4 — layout para copiar à mão

> Regras do professor: **1 folha A4**, **100% manuscrita a caneta**, identificada com **nome, matrícula, data e assinatura**. Sem impressão/colagem. Entregar junto com a grade. Uso individual.
> Copie o conteúdo abaixo organizando em 4 quadrantes. Escreva pequeno, mas legível. Não copie este markdown literalmente: distribua nas colunas.

---

## ⬛ Quadrante 1 — Gabarito da revisão (decorar)

```
01 D   02 B   03 C   04 D   05 C
06 E   07 A   08 E   09 B   10 A
11 A   12 D   13 E   14 B   15 D
16 A   17 C   18 C   19 E   20 B
```

Resumo de 1 linha:
- 01 FIFO 7 / LRU 6
- 02 só Best-Fit atende (frag. externa: 986 KB livres)
- 03 banco lê registro 8421 = acesso direto
- 04 Load / Cleaning / Placement / Scope / Resident set
- 05 Reg → Cache → RAM → SSD → HDD
- 06 memory-mapped: ponteiro errado altera registrador
- 07 prepaging ajuda sequencial (X), atrapalha aleatório (Y)
- 08 hash acusa II; ID acusa III; IV nada
- 09 FF 450(220) / NF 350(120) / BF 250(20)
- 10 0→21000; 3150→24150; 4799→25799; 4800 e 6000 trap
- 11 {P0,P2,P4}; 2 faltas (P5, P1)
- 12 ID = número interno (inode)
- 13 demanda 11 / prepaging 7; 1 página desperdiçada (pág. 3)
- 14 Status (lê busy)
- 15 MMU gera exceção; SO encerra P1; P2 intacto
- 16 vítima pág. 9; R de F0 e F2 zerados; F1 intacto; ponteiro → F0
- 17 4D 5A = MZ = EXE Windows disfarçado → suspeito
- 18 FIFO 8 / LRU 9 / OPT 6 / Clock 7
- 19 reg 41 → 10.496; pós 6 read next → 1.536; próxima = 6
- 20 espaço virtual > RAM (só páginas em uso residentes)

---

## ⬛ Quadrante 2 — Memória: alocação e relocação

**Hierarquia:** Registradores → Cache L1/L2/L3 → RAM → SSD → HDD
(rápido/caro/pequeno → lento/barato/grande). Voláteis: 3 primeiros.

**Fragmentação**
- Partição fixa → **interna** (sobra presa na partição)
- Partição variável → **externa** (buracos espalhados)
- Paginação → sem externa, **interna** na última página
- Segmentação → **externa** (tamanhos variáveis)
- Compactação junta buracos; exige relocação

**Fit (pedido ocupa o INÍCIO; sobra fica na mesma posição)**
- FF: 1º suficiente desde o início
- NF: 1º desde a última alocação (inclui sobra, circular)
- BF: menor suficiente
- WF: maior
- Soma dos buracos NÃO garante alocação (precisa ser contíguo)

**Relocação/proteção**
```
físico = BASE + relativo
válido se 0 ≤ relativo < LIMITE
último válido = LIMITE − 1
```
- LIMITE = tamanho (não endereço)
- MMU valida todo acesso no hardware; trap → SO trata; SIGSEGV
- BASE/LIMITE só o SO altera

**Endereço paginado:** `p = addr / tam` · `d = addr % tam` · TLB = cache de traduções

---

## ⬛ Quadrante 3 — Memória virtual e algoritmos

**Políticas (Stallings)**
| Política | Pergunta |
|---|---|
| Fetch | quando trazer? (demanda × prepaging) |
| Placement | onde? (quadro livre / NUMA) |
| Replacement | qual remover? |
| Resident set | quantos quadros/processo? |
| Scope | vítima de quais processos? (local/global) |
| Cleaning | quando gravar dirty? |
| Buffering | listas de quadros livres/modificados |
| Load control | quantos processos ativos? (thrashing) |

**Algoritmos**
| Alg | Vítima | Acerto renova? |
|---|---|---|
| FIFO | mais antiga | não (sofre Belady) |
| LRU | menos recentemente usada | **sim** |
| OPT | uso mais distante no futuro | — (não implementável) |
| Clock | 1ª com R=0; R=1→zera+avança | sim (R=1) |

- Clock: pula quadro **bloqueado** (DMA) SEM alterar R; após substituir, ponteiro avança
- OPT ≤ LRU ≤ FIFO **em média**, não sempre
- Belady: mais quadros → mais faltas (só FIFO)

**Contagem de faltas**
1. Memória começa vazia (1ª vez de cada página = falta)
2. FIFO: fila de chegada; acerto não mexe
3. LRU: acerto vai para "mais recente"
4. OPT: risca o uso mais distante
5. Prepaging: falta de p traz p e p+1 = **1 falta**; p antes de p+1 na fila
6. Desperdiçada = trazida antecipada e expulsa sem uso

**Conceitos**
- Residente = na RAM. Swap/executável = não residente → falta
- Conjunto residente = páginas do processo NA RAM
- Falta: trap → acha no apoio → quadro/vítima (grava dirty) → carrega → atualiza tabela → **reexecuta instrução**
- Thrashing = CPU baixa + paginação altíssima; remédio: load control, working set, mais quadros
- Working set = páginas usadas nas últimas Δ refs; PFF ajusta quadros pela taxa de faltas
- Memória virtual NÃO acelera disco; permite espaço > RAM

---

## ⬛ Quadrante 4 — E/S, arquivos e pegadinhas

**E/S — registradores**
| Reg | CPU | Função |
|---|---|---|
| status | lê | busy/pronta/erro |
| control | escreve | comando |
| data-in | lê | dados do disp. |
| data-out | escreve | dados p/ disp. |

| | Port-mapped | Memory-mapped |
|---|---|---|
| Espaço | separado | memória |
| Instr. | IN/OUT (x86) | load/store |
| Risco | — | ponteiro errado altera reg. |
| ARM/M1 | não tem | única forma |

- Polling = CPU pergunta (busy-wait) × Interrupção = disp. avisa (custo de contexto)
- Disp. muito rápido → polling pode ganhar
- DMA: controladora copia disp.↔RAM; CPU programa e é interrompida no fim; roubo de ciclo
- Bloco (disco) × caractere (teclado); ioctl = comando do driver
- Bloqueante / não bloqueante / assíncrona; buffering, caching, spooling
- STREAMS = stream head + módulos + driver end

**Arquivos**
```
diretório: nome → ID
inode: atributos + ponteiros p/ blocos
blocos: conteúdo
```
| Evento | Nome | Inode | Tam | mtime | Hash |
|---|---|---|---|---|---|
| rename | muda | = | = | = | = |
| copiar | novo | **novo** | = | preserva | = |
| chmod | = | = | = | = | = |
| conteúdo forjado | = | = | = | = | **muda** |

- Hash = só conteúdo. mtime forjável (touch/os.utime). ctime = atributos
- Magic: `%PDF`=25 50 44 46 · PNG=89 50 4E 47 · EXE Win=4D 5A (MZ)
- Extensão ≠ tipo real; magic está no conteúdo
- Sequencial (`read next`) × direto (`read n`/seek) × indexado
- Registros base 0: **início(n) = n×T**; reset + k read next → ponteiro = k×T
- Hard link: mesmo inode + contador; Soft link: caminho, pode quebrar (dangling)
- Advisory: SO registra, não impede × Mandatory: kernel intercepta read/write
- Semântica UNIX: escrita visível na hora × Sessão (AFS): consolida no close
- VFS: transparência entre ext4/NTFS/NFS

**Pegadinhas**
1. LIMITE é tamanho → `<`, não `≤`
2. LRU renova no acerto; FIFO não
3. Clock dá 2ª chance a R=1
4. Quadro bloqueado não é vítima (os outros são)
5. Prepaging pode aumentar faltas
6. Swap não é RAM
7. BF não é sempre melhor
8. Rename não muda inode/hash
9. status lê / control escreve
10. memory-mapped = instruções comuns
