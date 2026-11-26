# Revisão P2 — 20 questões resolvidas e comentadas

> Fonte: `_pdfs/p2_revisao.pdf` + `_pdfs/p2_revisao_gabarito.pdf` (Prof. Filipo Mór, 2026/II).
> Tente resolver antes de ler. As simulações foram conferidas por script (FIFO/LRU/OPT/Clock).

## Gabarito rápido

| Q | 01 | 02 | 03 | 04 | 05 | 06 | 07 | 08 | 09 | 10 |
|---|---|---|---|---|---|---|---|---|---|---|
| **R** | D | B | C | D | C | E | A | E | B | A |

| Q | 11 | 12 | 13 | 14 | 15 | 16 | 17 | 18 | 19 | 20 |
|---|---|---|---|---|---|---|---|---|---|---|
| **R** | A | D | E | B | D | A | C | C | E | B |

---

## 01 · Substituição de páginas I — **D) 7 e 6**

Sequência `3,4,3,2,6,3,5,6,4`, 3 quadros, memória vazia.

**FIFO**

| ref | 3 | 4 | 3 | 2 | 6 | 3 | 5 | 6 | 4 |
|---|---|---|---|---|---|---|---|---|---|
| Q0 | 3 | 3 | 3 | 3 | 6 | 6 | 6 | 6 | 4 |
| Q1 | | 4 | 4 | 4 | 4 | 3 | 3 | 3 | 3 |
| Q2 | | | | 2 | 2 | 2 | 5 | 5 | 5 |
| falta | F | F | · | F | F | F | F | · | F |

= **7 faltas**. Na falta da página 6 sai a 3 (mais antiga), embora tenha sido usada na 3ª referência — por isso a 3 falta de novo logo depois.

**LRU**

| ref | 3 | 4 | 3 | 2 | 6 | 3 | 5 | 6 | 4 |
|---|---|---|---|---|---|---|---|---|---|
| Q0 | 3 | 3 | 3 | 3 | 3 | 3 | 3 | 3 | 4 |
| Q1 | | 4 | 4 | 4 | 6 | 6 | 6 | 6 | 6 |
| Q2 | | | | 2 | 2 | 2 | 5 | 5 | 5 |
| falta | F | F | · | F | F | · | F | · | F |

= **6 faltas**. O acerto da página 3 renova sua recência; na falta da 6 sai a 4.

**Erros típicos:** tratar acerto como falta (E); não renovar a recência no LRU (B); trocar os resultados (A); confundir com OPT (C, que dá 5).

---

## 02 · Sequência de alocações — **B) Só o Best-Fit atende os quatro**

Buracos (ordem de endereço): `110, 510, 210, 310, 610` (somam 1.750 KB). Pedidos: `222, 427, 115, 436`.

| Pedido | First-Fit | Next-Fit | Best-Fit |
|---|---|---|---|
| 222 | 510 → 288 | 510 → 288 | 310 → 88 |
| 427 | 610 → 183 | 610 → 183 | 510 → 83 |
| 115 | 288 → 173 | 183 → 68 | 210 → 95 |
| 436 | **falha** (livres 110,173,210,310,183 = 986) | **falha** (livres 110,288,210,310,68 = 986) | 610 → 174 |

- First/Next falham com 986 KB livres porque estão **espalhados** → **fragmentação externa**.
- Next-Fit: a busca do 115 começa no espaço da última alocação (610, sobra 183), não no 288.
- Best-Fit preserva o buraco de 610 intacto até o pedido de 436.

**Erros típicos:** somar buracos (A); inverter quem atende (C); achar que é fragmentação interna (E).

---

## 03 · Métodos de acesso I — **C) Banco lê o registro 8.421 sem os anteriores**

- Acesso **direto/aleatório** = calcular a posição pelo número do registro e ir direto (`read n`, `seek`).
- A, B, D, E são todos **sequenciais** (compilador, editor, backup em ordem, fita).
- O que define o método é o **padrão de acesso**, não a mídia.

---

## 04 · Políticas da memória virtual — **D) Load / Cleaning / Placement / Scope / Resident set**

| Item | Política |
|---|---|
| I. quantos processos ativos (evitar thrashing) | **Load control** |
| II. quando gravar páginas dirty | **Cleaning** |
| III. em qual nó NUMA colocar a página | **Placement** |
| IV. se a vítima pode ser de outro processo | **Scope** |
| V. quantos quadros cada processo recebe | **Resident set** |

**Erros típicos:** trocar cleaning por replacement (A); trocar placement por fetch (C); trocar load control por resident set (B).

---

## 05 · Hierarquia de memória — **C) Registradores → Caches → RAM → SSD → HDD**

Do topo: 1 registradores, 2 caches L1/L2/L3, 3 RAM, 4 SSD, 5 HDD.

- Registradores são mais rápidos que qualquer cache.
- HDD (ms) é mais lento que SSD (µs).
- Voláteis: registradores, caches, RAM. Não voláteis: SSD, HDD.

---

## 06 · CPU e controladoras — **E) Na E/S mapeada em memória, um ponteiro errado pode alterar registradores**

- **Memory-mapped**: registradores ocupam endereços do espaço de memória; acessados por `load`/`store` comuns → um ponteiro errado pode escrever neles (o SO protege essas regiões).
- **Port-mapped**: espaço separado, instruções especiais `IN`/`OUT` (x86).
- ARM/Apple M1: **não** tem `IN`/`OUT`; só memory-mapped.
- A e D descrevem o modelo errado; B troca porta × barramento; C erra a arquitetura.

---

## 07 · Política de busca — **A) Pré-paginação ajuda X (sequencial) e atrapalha Y (aleatório)**

- X lê o arquivo em ordem → páginas seguintes são previsíveis → pré-paginação acerta a aposta e faz E/S em lote.
- Y sorteia posições → páginas vizinhas raramente serão usadas → desperdiça quadros/E/S e pode expulsar páginas úteis.
- "Sempre reduz faltas" é falso (B). Demanda **nunca** traz página não referenciada (C). Pré-paginação não favorece Y (D). Fetch ≠ replacement (E).

---

## 08 · Integridade de arquivos — **E) só o hash acusa II; III só pelo identificador; IV por nada**

| Evento | Nome | ID/inode | Tamanho | mtime | SHA-256 |
|---|---|---|---|---|---|
| I. rename | **muda** | igual | igual | igual | igual |
| II. 16 bytes trocados + `os.utime()` | igual | igual | igual | igual (forjado) | **muda** |
| III. copiar → apagar → renomear | igual | **muda** | igual | igual (preservado) | igual |
| IV. `chmod` | igual | igual | igual | igual | igual |

- Nome fica no **diretório**; hash é só do **conteúdo**; permissões ficam no **inode** (mudam ctime, que não foi registrado).
- Copiar sempre gera **novo inode**, mesmo preservando datas.

---

## 09 · Escolha de um espaço livre — **B) FF 450 (220); NF 350 (120); BF 250 (20)**

Buracos `150, 450, 250, 350, 600`; pedido `230`; Next-Fit começa logo após o buraco de 250.

- **First-Fit**: 150 < 230 → próximo é 450 → sobra 220.
- **Next-Fit**: começa após 250 → primeiro examinado é 350 → sobra 120.
- **Best-Fit**: menores ≥ 230 são 250, 350, 450, 600 → escolhe 250 → sobra 20.

---

## 10 · Relocação e proteção — **A) 0→21.000; 3.150→24.150; 4.799→25.799; 4.800 e 6.000 → trap**

`físico = BASE + relativo`, válido se `0 ≤ relativo < LIMITE` (4.800).

| relativo | < 4.800? | físico |
|---|---|---|
| 0 | sim | 21.000 |
| 3.150 | sim | 24.150 |
| 4.799 | sim | 25.799 |
| 4.800 | **não** | trap |
| 6.000 | **não** | trap |

- LIMITE é **tamanho**, não endereço. Último válido = LIMITE−1 = 4.799.

---

## 11 · Conjunto residente — **A) {P0,P2,P4}; 2 faltas (P5 e P1); termina {P0,P1,P2,P4,P5}**

| ref | resultado | conjunto |
|---|---|---|
| início | — | {P0,P2,P4} |
| P2 | acerto | {P0,P2,P4} |
| P5 | **falta** | {P0,P2,P4,P5} |
| P0 | acerto | {P0,P2,P4,P5} |
| P1 | **falta** | {P0,P1,P2,P4,P5} |
| P5 | acerto | {P0,P1,P2,P4,P5} |

- Conjunto residente = páginas **na RAM**. P1/P5 (swap) e P3 (executável) não são residentes.
- Swap não é RAM: acessar gera falta. Depois da 1ª falta, P5 fica residente (sem remoção) → 2ª referência é acerto.

---

## 12 · Atributos de arquivo — **D) Identificador (ID)**

- ID = número interno único (inode). **Nome** é o identificador legível; **tipo** vem da extensão; **local** aponta o dispositivo; **proteção** define permissões.

---

## 13 · Demanda × pré-paginação — **E) 11 e 7; 1 página**

Sequência `0,1,2,5,6,0,1,7,3,4,5`, 3 quadros, FIFO. Pré-paginação na falta de `p` traz `p` e `p+1` (se existir/não residente), contando **1 falta**; `p` entra antes de `p+1`.

| ref | demanda (quadros) | falta | fila pré-paginação | falta | evento |
|---|---|---|---|---|---|
| 0 | 0·–·– | F | 0·1 | F | traz 0 e 1 |
| 1 | 0·1·– | F | 0·1 | · | acerto |
| 2 | 0·1·2 | F | 1·2·3 | F | traz 2 e 3; sai 0 |
| 5 | 5·1·2 | F | 3·5·6 | F | traz 5 e 6; saem 1 e 2 |
| 6 | 5·6·2 | F | 3·5·6 | · | acerto |
| 0 | 5·6·0 | F | 6·0·1 | F | traz 0 e 1; saem 3 e 5 |
| 1 | 1·6·0 | F | 6·0·1 | · | acerto |
| 7 | 1·7·0 | F | 0·1·7 | F | traz 7 (8 não existe); sai 6 |
| 3 | 1·7·3 | F | 7·3·4 | F | traz 3 e 4; saem 0 e 1 |
| 4 | 4·7·3 | F | 7·3·4 | · | acerto |
| 5 | 4·5·3 | F | 4·5·6 | F | traz 5 e 6; saem 7 e 3 |

- Demanda: **11 faltas**. Pré-paginação: **7 faltas**.
- Página trazida **antecipadamente** e expulsa **sem uso**: só a **3** (entrou com a 2, saiu na falta da 0). A 6 do fim continua residente → não conta.

---

## 14 · Registradores da controladora — **B) Status**

- **status** (CPU lê): ocupada/busy, pronta, erro, dado disponível.
- **control** (escreve): comandos. **data-in** (lê) / **data-out** (escreve): dados.
- **Vetor de interrupções** é tabela na memória, não registrador.

---

## 15 · Acesso fora da área — **D) MMU detecta e gera exceção; SO trata (geralmente encerra P1); P2 intacto**

- A validação é feita **pelo hardware em cada acesso**; se fosse por software, seria lentíssimo.
- Sem "desfazer" na troca de contexto, sem corrupção de P2 (cada processo tem seu espaço/tabela).
- O compilador não sabe onde o processo estará na RAM.

---

## 16 · Clock com quadro bloqueado — **A) vítima = página 9; R de F0 e F2 zerados; F1 inalterado; ponteiro volta a F0**

Estado: F0=12 (R=1), F1=7 (R=0, **bloqueado**), F2=3 (R=1), F3=9 (R=0).

1. F0: R=1 → zera e avança.
2. F1: bloqueado → pula **sem alterar R**.
3. F2: R=1 → zera e avança.
4. F3: R=0 → **vítima 9**; entra 15 (R=1); ponteiro vai a F0.

| Quadro | Página | R |
|---|---|---|
| F0 | 12 | 0 |
| F1 | 7 | 0 (inalterado, bloqueado) |
| F2 | 3 | 0 |
| F3 | 15 | 1 |

- B ignora o bloqueio; C ignora a 2ª chance; D para cedo demais; E supõe que só há um quadro elegível.

---

## 17 · Tipo de arquivo — **C) conteúdo `4D 5A` (MZ) = executável Windows disfarçado de .pdf → suspeito**

- Magic number fica nos **blocos de dados**; extensão faz parte do **nome** (diretório).
- `4D 5A` = `MZ`; `%PDF` = `25 50 44 46`; PNG = `89 50 4E 47`.
- Tamanho/datas coerentes não provam tipo nem integridade.

---

## 18 · Substituição de páginas II — **C) 8, 9, 6 e 7**

Sequência `5,4,6,4,3,4,5,3,4,2,4,5,3,2`, 3 quadros.

| Algoritmo | Faltas |
|---|---|
| FIFO | **8** |
| LRU | **9** |
| OPT | **6** |
| Clock | **7** |

- OPT é o mínimo (6). Clock fica entre OPT e os demais.
- Nesta sequência o **FIFO bate o LRU**: na 10ª referência (2), o LRU expulsa a 5 (que volta depois); o FIFO expulsa a 3. LRU é melhor **em média**, não sempre.
- Clock = LRU se todos os bits iguais; sem os bits R, vira FIFO (erro D).

---

## 19 · Métodos de acesso II — **E) reg. 41 em 10.496; após reset + 6 read next, ponteiro em 1.536; próxima = 6**

Registros de 256 B, numeração a partir de 0:

| Situação | Cálculo | Resultado |
|---|---|---|
| início do registro 41 | `41 × 256` | **10.496** |
| após reset + 6 `read next` (0..5) | `6 × 256` | **1.536** |
| próxima leitura | `1.536 ÷ 256` | **registro 6** |

- A erra por numeração começando em 1; B soma um registro; C confunde com sequencial; D erra a próxima leitura.

---

## 20 · Memória real × virtual — **B) espaço virtual pode ser maior que a RAM**

- Só páginas em uso precisam estar residentes; o resto fica no apoio (swap/executável).
- A é falsa: disco continua milhares de vezes mais lento; a localidade é que salva.
- C ignora o apoio; D exige todas residentes (falso); E ignora a tabela de páginas por processo.

---

## Mapa das questões por tópico

| Tópico | Questões |
|---|---|
| Gerência de memória (alocação, fragmentação, relocação) | 02, 05, 09, 10 |
| Memória virtual (políticas, algoritmos, thrashing) | 01, 04, 07, 11, 13, 16, 18, 20 |
| E/S (hardware, DMA, registradores, polling) | 06, 14 |
| Arquivos (atributos, acesso, integridade, inode) | 03, 08, 12, 17, 19 |

**Prioridade de estudo:** algoritmos de substituição (4 questões) → alocação/fragmentação (4) → arquivos (4) → E/S (2) → conceitos de memória virtual (6).
