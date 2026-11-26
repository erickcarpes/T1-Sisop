# 10 — Sincronização e Concorrência (explicado do zero)

> Pré-requisito: threads compartilham memória (ver `06` e `08`). Aqui vemos **por que compartilhar sem coordenação dá erro** e como resolver.

---

## 1. Por que existe esse problema

Vários fluxos (threads/processos) rodam **concorrentemente**. Concorrência = eles progridem **alternando** na CPU (ou em paralelo em vários núcleos). Como threads do mesmo processo **compartilham as variáveis globais**, dois fluxos podem mexer no **mesmo dado**.

Compartilhar é ótimo (comunicação barata, rápida)… **até os dois escreverem no mesmo lugar ao mesmo tempo.**

🖼️ **Analogia do quadro branco:** duas pessoas anotam o placar no **mesmo quadro**. Cada uma faz "leio o número → somo 1 → escrevo de volta". Se uma lê enquanto a outra ainda está escrevendo, uma anotação **some**.

---

## 2. Interleaving (intercalação)

**Interleaving** = a **ordem** em que as instruções de fluxos diferentes se misturam na CPU.

O SO troca de fluxo a qualquer momento (milissegundos). Então a sequência real pode ser, por exemplo:
```
Thread1: LÊ x
Thread2: LÊ x
Thread1: SOMA 1, ESCREVE
Thread2: SOMA 1, ESCREVE
```
**Ordens diferentes produzem resultados diferentes.** É essa vulnerabilidade que gera os bugs de concorrência (que muitas vezes **não** aparecem em toda execução — são não determinísticos).

---

## 3. Região crítica e o problema do contador

- **Região crítica**: trecho do código que **acessa estado compartilhado** e por isso precisa de coordenação.
- ⚠️ **`contador++` NÃO é atômico.** Ele vira **3 instruções**:
  ```
  LOAD  registrador ← memória[contador]   (lê)
  ADD   registrador ← registrador + 1     (soma)
  STORE memória[contador] ← registrador   (escreve)
  ```
  Se a CPU troca de thread **no meio** (entre o LOAD e o STORE), dá **atualização perdida**.

### Atualização perdida (Q7 da revisão) — passo a passo
`x = 4`. T1 faz `x += 2`, T2 faz `x += 3`.

| Etapa | Thread | O que acontece |
|---|---|---|
| 1 | T1 | lê x = 4 |
| 2 | T2 | lê x = 4 |
| 3 | T2 | calcula 4+3 = **7** e escreve |
| 4 | T1 | calcula 4+2 = **6** e escreve (usou a leitura **velha**) |

Resultado: **x = 6** — o `+3` do T2 foi **perdido**.

> 🧪 Prova real (rodei o `exemplos/threads_demo.c`, 2 threads × 1.000.000 incrementos):
> ```
> SEM mutex: contador = 1140117  (esperado 2000000) -> ATUALIZACAO PERDIDA!
> COM mutex: contador = 2000000
> ```
> Sem coordenação, "perdemos" ~860 mil incrementos!

### As 3 exigências de uma boa solução (Silberschatz)
1. **Exclusão mútua** — só um fluxo na região crítica por vez.
2. **Progresso** — se a região está livre, alguém que quer entrar deve conseguir (sem travar todos).
3. **Espera limitada** — ninguém pode ser indefinidamente preterido.

---

## 4. As ferramentas de sincronização

| Ferramenta | O que é | Uso |
|---|---|---|
| **Mutex** | trava que garante exclusão mútua | `lock; região crítica; unlock` |
| **Semáforo** | contador com `wait`/`signal` | exclusão p/ N fluxos, ou sinalização |
| **Variável de condição** | permite **esperar** por uma condição | produtor/consumidor |
| **Operações atômicas** | instruções indivisíveis (ex.: **CAS**) | construir locks/sem travas desnecessárias |

### Mutex (o mais cobrado)
```
LOCK(mutex)      → se livre, adquire; se ocupado, a thread ESPERA
contador++       → a região crítica (acesso ao dado compartilhado)
UNLOCK(mutex)    → libera; quem esperava pode entrar
```
Regras de ouro:
- A ordem **correta** é `lock → seção crítica → unlock`.
- Proteja **tudo** que toca o dado compartilhado (não deixe a escrita fora).
- ⚠️ Mutex **normal (não recursivo)** re-travado pela **mesma** thread → **bloqueia a si mesma** (deadlock de si).
- ⚠️ `unlock` **antes** do `lock`, ou lock/unlock "invertidos", **não** protegem nada (Q5 da revisão).

### Seção crítica mínima (desempenho)
Manter o **trabalho pesado FORA** do lock e proteger **só** a atualização do estado compartilhado.
- Padrão de paralelismo: cada worker **calcula local** e, no fim, dá `lock` **só para somar** o parcial.
- Menos contenção, mesma correção.
- Papéis: **`join` = ciclo de vida** (espera a thread terminar); **`mutex` = acesso ao estado** (durante a execução). Não confunda.

---

## 5. Resumo para a prova
- Compartilhar memória entre threads é **rápido**, mas **exige sincronização**.
- `contador++` é **3 instruções** → pode haver **atualização perdida**.
- **Mutex**: `lock → crítico → unlock`.
- **Semáforo**: contador; **Condvar**: espera por condição; **atômicas**: indivisíveis.
- **Exclusão mútua + progresso + espera limitada**.
- **Seção crítica mínima** = desempenho sem perder correção.
- Interleaving ruim ⇒ resultados diferentes ⇒ bugs **não determinísticos**.
