# Gerência de Memória — teoria para a P2

> Fonte: slides `_pdfs/gm_esquemas.pdf` (Gerência de Memória) + cap. 8 de Silberschatz.
> Escopo da P2: hierarquia, alocação contígua, fragmentação, First/Next/Best-Fit, relocação/proteção, paginação e segmentação.

## 1. Hierarquia de memória

Do topo (mais rápido, menor, mais caro por byte) para a base (mais lento, maior, mais barato):

| Nível | Capacidade típica | Latência típica | Volátil? |
|---|---|---|---|
| 1. Registradores | poucos bytes | ~1 ciclo | sim |
| 2. Caches L1/L2/L3 | KB a dezenas de MB | poucos ciclos | sim |
| 3. RAM (memória principal) | GB | dezenas–centenas de ns | sim |
| 4. SSD | centenas de GB–TB | dezenas–centenas de µs | não |
| 5. HDD | TB+ | milissegundos | não |

- A hierarquia funciona pelo **princípio da localidade**: a maior parte dos acessos cai nos níveis de cima.
- **Cache** = cópia pequena e rápida de dados de um nível mais lento (esconde a latência).
- SSD < HDD em latência (não confunda: HDD é o mais lento de todos).

## 2. Por que o SO gerencia a memória

1. **Relocação** — o processo não sabe onde será carregado; endereços lógicos precisam ser traduzidos.
2. **Proteção/isolamento** — um processo não pode ler/escrever a área de outro nem do núcleo.
3. **Compartilhamento** — permitir acesso controlado a regiões comuns (ex.: bibliotecas).
4. **Organização lógica** — módulos, pilha, heap separados.
5. **Superação da capacidade física** — memória virtual (overlay, swapping, paginação).

## 3. Alocação contígua

### 3.1 Partições fixas (estáticas)
- Memória dividida em partições de tamanho fixo, definidas no boot.
- Processo de 100 KB numa partição de 256 KB desperdiça 156 KB presos na partição → **fragmentação interna**.
- Simples, mas limita o grau de multiprogramação e desperdiça memória.

### 3.2 Partições variáveis (dinâmicas)
- Cada processo recebe exatamente o que pediu, num bloco contínuo.
- Com entradas e saídas, a memória vira um mosaico de áreas ocupadas e **buracos** (espaços livres) de tamanhos variados.
- **Fragmentação externa**: existe memória livre suficiente somando os buracos, mas nenhum buraco contíguo é grande o bastante.
- **Compactação**: mover os processos para juntar os buracos. Custa tempo de CPU e só é possível com relocação dinâmica.

> Regra de ouro da prova: **interna** = desperdício *dentro* de um bloco já atribuído; **externa** = espaço livre *entre* blocos, espalhado e não contíguo.

## 4. Algoritmos de escolha de buraco (partições variáveis)

Seja a lista de buracos, em ordem de endereço: `150, 450, 250, 350, 600` KB e um pedido de `230` KB.

| Algoritmo | Regra | Resultado (pedido 230) | Sobra |
|---|---|---|---|
| **First-Fit** | primeiro buraco suficiente, a partir do início | 450 | 220 |
| **Next-Fit** | primeiro suficiente, a partir do ponto da última alocação (circular) | depende do ponto de partida | — |
| **Best-Fit** | menor buraco suficiente (examina todos) | 250 | 20 |
| **Worst-Fit** | maior buraco (deixa a maior sobra) | 600 | 370 |

Detalhes que caem em prova:
- O pedido ocupa o **início** do buraco; a sobra continua livre **na mesma posição**, logo após a alocação.
- **Next-Fit**: a busca seguinte começa no espaço da última alocação, **incluindo a sobra dela**, e dá a volta na lista.
- Best-Fit **não é sempre melhor**: pode criar sobras minúsculas inúteis. Nenhuma política elimina a fragmentação externa.
- Comparar *soma* dos buracos com o pedido é erro: o pedido precisa caber inteiro num único buraco contíguo.

## 5. Relocação e proteção (BASE e LIMITE)

- **Endereço lógico/relativo**: o que o programa enxerga, começando em 0.
- **Endereço físico**: posição real na RAM.
- **BASE**: endereço físico onde começa a área do processo (registrador da CPU).
- **LIMITE**: *tamanho* da área do processo (não é endereço!).
- Só o SO (em modo núcleo) altera BASE/LIMITE, na troca de contexto.

A **MMU** valida e traduz **em cada acesso**:

```
se 0 <= relativo < LIMITE:  físico = BASE + relativo
senão:                      trap (exceção) para o SO
```

- Endereços válidos: `0 .. LIMITE-1`. O último válido é sempre `LIMITE-1`.
- Com BASE=21.000 e LIMITE=4.800: `0→21.000`, `3.150→24.150`, `4.799→25.799`, `4.800` e `6.000` → trap.
- A validação é feita **pelo hardware**, não pelo SO instrução por instrução nem pelo compilador.
- Violação de acesso = *segmentation fault* (SIGSEGV no Linux/macOS); o SO normalmente encerra o processo culpado.
- O processo P2 não é afetado: cada processo tem seu próprio espaço lógico/tabela de páginas.

## 6. Paginação

- Espaço lógico dividido em **páginas** (tamanho fixo, potência de 2).
- Memória física dividida em **quadros** (frames) do mesmo tamanho.
- Página não precisa ser contígua na RAM: qualquer quadro livre serve.
- **Tabela de páginas**: uma por processo; mapeia página → quadro (+ bits de presença, proteção, referência R, modificação/dirty M).
- Endereço lógico = `(p, d)`:
  - `p = endereço / tamanho_da_página`
  - `d = endereço % tamanho_da_página`
- **TLB**: cache de traduções (poucas entradas). TLB hit → tradução rápida; TLB miss → consulta a tabela de páginas (que pode gerar page fault se o bit de presença for 0).
- Fragmentação: **interna** na última página (desperdício médio de meia página); **não há fragmentação externa**.

## 7. Segmentação

- Divisão pelo **significado lógico** do programa (código, dados, pilha, heap), com tamanhos variáveis.
- Tabela de segmentos guarda `(base, limite)` por segmento.
- Vantagens: visão lógica, proteção e compartilhamento por segmento.
- Desvantagem: **fragmentação externa** (segmentos variáveis).
- Segmentação + paginação combina o melhor dos dois (segmentos paginados).

## 8. Pegadinhas frequentes

- LIMITE é tamanho, não endereço → o teste é `< LIMITE`, nunca `<=`.
- First-Fit nunca "pula" um buraco suficiente que vem antes, mesmo que haja um melhor depois.
- Best-Fit olha todos os buracos; Next-Fit não recomeça do início.
- Partição fixa → fragmentação interna; partição variável → fragmentação externa.
- Paginação elimina fragmentação externa, mas tem interna.
- "Somar os buracos" não resolve alocação contígua.
