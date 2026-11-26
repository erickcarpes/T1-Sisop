# Material adicional — 20 questões (gabarito + ideia-chave)

> Fonte: `_pdfs/p2_material_adicional_gabarito.pdf` (Prof. Filipo Mór). Tente resolver em `_pdfs/p2_material_adicional_questoes.pdf` antes de ler.
> Serve como **segunda bateria** depois da revisão oficial. Foco nos conceitos que a revisão não cobriu.

| # | Tema | R | Ideia-chave |
|---|---|---|---|
| 1 | Acesso direto × sequencial | **B** | Direto = salto por índice numérico (`seek`), O(1), sem ler anteriores; sequencial = fita, percorre tudo |
| 2 | Polling × interrupções | **B** | Polling: CPU testa status em loop (busy-wait). Interrupção: dispositivo notifica ao concluir e libera a CPU |
| 3 | Partição fixa 256 KB, processo 100 KB | **C** | 156 KB ociosos **dentro** da partição → **fragmentação interna** |
| 4 | Advisory × mandatory locking | **A** | Advisory: SO registra a intenção, mas **não impede** `read`/`write` de quem ignora a trava |
| 5 | Mecânica do DMA | **E** | CPU configura origem/destino/contador; DMA transfere em lote e gera **uma** interrupção no fim |
| 6 | TLB miss seguido de page fault | **D** | Ordem: TLB miss → consulta tabela → presença inválida (page fault) → handler no kernel → carrega do disco → atualiza tabela/TLB → **reexecuta instrução** |
| 7 | Anomalia de Belady | **C** | FIFO pode ter **mais** faltas com mais quadros; LRU/OPT são *stack algorithms* (imunes) |
| 8 | Grafo acíclico em arquivos | **E** | Compartilha arquivo/subdiretório via hard/soft link sem duplicar dados; exclusão pode gerar ponteiros pendentes |
| 9 | Thrashing e working set | **D** | Mitiga respeitando a **localidade**: manter residente o working set (páginas usadas recentemente) |
| 10 | Semântica UNIX × sessão | **A** | UNIX: escrita visível imediatamente. Sessão (AFS): mudanças consolidadas só no `close()` |
| 11 | Alocação por inode | **C** | Ponteiros diretos + indiretos simples/duplos/triplos → acesso direto O(1), metadados compactos em cache |
| 12 | Page fault | **E** | Evento **normal**: página existe no espaço lógico, mas não está na RAM (está no swap/arquivo) |
| 13 | Advisory locking (kernel) | **A** | Kernel é "quadro de avisos": registra locks, não bloqueia chamadas conflitantes |
| 14 | Anomalia de Belady | **B** | "Mais RAM = menos faltas" é falso no FIFO para certas sequências |
| 15 | Anatomia do STREAMS | **D** | Stream head (processo) + módulos empilhados + driver end (hardware); mensagens em filas bidirecionais |
| 16 | VSWS | **C** | Amostragem: zera Use bit no início do intervalo, retém no conjunto residente só as páginas acessadas |
| 17 | Semântica de sessão em DFS | **B** | Cliente trabalha em cópia local; `close()` envia e consolida no servidor em uma transação |
| 18 | Polling melhor que interrupção | **E** | Dispositivo muito rápido (NVMe, rede de alta velocidade): overhead de interrupção > tempo da operação → polling/spin-wait ganha |
| 19 | Paginação × segmentação | **A** | Segmentação → fragmentação **externa**; paginação elimina externa, mas tem **interna** na última página |
| 20 | Obstáculo do LRU genuíno | **D** | LRU puro exigiria timestamp/pilha a cada acesso (inviável); usa-se R/M → Clock (aproximação) e NRU |

## Conceitos extras que aparecem aqui e não na revisão oficial

- **NRU**: classifica páginas em 4 classes por (R, M) — aproximação grosseira do LRU.
- **Stack algorithms** (LRU, OPT): o conjunto de páginas com `n` quadros é subconjunto do com `n+1` → imunes a Belady.
- **VSWS**: variante amostrada do working set; controla o crescimento do conjunto residente.
- **STREAMS**: stream head, módulos de stream, driver end.
- **DFS**: NFS/CIFS; semântica de consistência é o trade-off central (tráfego de rede × coerência).
- **Hard link** usa contador de referências; **soft link** pode virar ponteiro pendente.

## Como treinar

1. Resolva as 20 questões do PDF **sem consultar** (30–40 min).
2. Corrija com a tabela; para cada erro, volte à seção correspondente em `13-`…`16-`.
3. Refaça em 24h apenas as erradas.
4. Se errar 3+ de simulação (substituição de páginas), refaça as grades de `17-p2-revisao-resolvida.md` questões 01, 13, 16 e 18 com papel e caneta.
