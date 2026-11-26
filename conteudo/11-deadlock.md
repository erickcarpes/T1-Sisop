# 11 — Deadlock (explicado do zero)

> Pré-requisito: mutex/locks (ver `10`). Deadlock é o que acontece quando os locks são adquiridos em ordens incompatíveis.

---

## 1. O que é um deadlock

🖼️ **Analogia dos dois cozinheiros** (mesma cozinha de sempre, mas 2 cozinheiros e recursos exclusivos):
- Recursos: **fogão** e **forno** — cada um só serve uma pessoa por vez.
- **Cozinheiro A** pegou o **fogão** e agora precisa do **forno**.
- **Cozinheiro B** pegou o **forno** e agora precisa do **fogão**.
- Nenhum dos dois solta o que tem. **Os dois ficam travados para sempre.**

**Deadlock** = conjunto de fluxos em que **cada um espera um recurso preso por outro**, formando um **ciclo** → **ninguém progride**.

Versão "código" (é o Q8 da revisão):
```c
/* Thread T1 */                 /* Thread T2 */
pthread_mutex_lock(&M1);        pthread_mutex_lock(&M2);
pthread_mutex_lock(&M2);        pthread_mutex_lock(&M1);  /* espera a outra largar */
...                             ...
```
T1 segura **M1** e espera **M2**; T2 segura **M2** e espera **M1** → impasse.

---

## 2. As 4 condições de Coffman (todas têm que valer ao mesmo tempo)

| # | Condição | Em palavras simples |
|---|---|---|
| 1 | **Exclusão mútua** | o recurso **não pode** ser usado por dois ao mesmo tempo |
| 2 | **Hold and wait** | o fluxo **segura** um recurso **enquanto espera** por outro |
| 3 | **Sem preempção** | o recurso **não é tomado à força**; só quem segura pode liberar |
| 4 | **Espera circular** | existe um **ciclo** de dependências (A espera B, B espera A…) |

✅ Como as **4 precisam valer juntas**, basta **quebrar uma** para **prevenir** o deadlock.

---

## 3. Como o SO pode lidar

| Estratégia | Ideia | Exemplo |
|---|---|---|
| **Prevenção** | projetar para **impedir** uma das 4 condições | ordem global de aquisição |
| **Evitação (avoidance)** | decidir alocações mantendo um **estado seguro** | Algoritmo do Banqueiro |
| **Detecção** | deixar acontecer e **procurar ciclos** | grafo de espera |
| **Recuperação** | após detectar, **abortar/preemptar/reverter** | matar um fluxo |

### Prevenção — como quebrar cada condição
- **Espera circular** → impor uma **ordem global de aquisição** (todos pegam **M1 antes de M2**). ✅ (é a resposta da Q8)
- **Hold and wait** → exigir que o fluxo adquira **todos os recursos de uma vez**.
- **Sem preempção** → permitir que o SO **tome** recursos (com cuidado).
- **Exclusão mútua** → difícil quando o recurso é intrinsecamente exclusivo.

⚠️ **Não** tente "resolver" removendo os mutexes — isso só troca deadlock por **condição de corrida**.

---

## 4. Deadlock ≠ Starvation ≠ Livelock

| Fenômeno | O que é |
|---|---|
| **Deadlock** | impasse por **ciclo** de dependências — ninguém anda |
| **Starvation** | espera **indefinida** por **falta de oportunidade** (ex.: prioridade baixa); **não** exige ciclo |
| **Livelock** | os fluxos **continuam ativos/trocando estado**, mas **não progridem** |

Ex.: aumentar prioridade "resolve" starvation, mas **não** deadlock. `pthread_join` **não** elimina espera circular entre locks.

---

## 5. Exemplo da revisão (Q8) resolvido

T1 adquire M1; antes de pegar M2, T2 adquire M2; então cada uma tenta pegar o mutex da outra.
- T1 segura **M1**, quer **M2** (do T2).
- T2 segura **M2**, quer **M1** (do T1).
- = **espera circular** (condição 4) ⇒ **deadlock**.
- **Prevenção válida:** impor a **mesma ordem global** de aquisição (ambas pegam M1 **antes** de M2) → quebra o ciclo.

---

## 6. Resumo para a prova
- Deadlock = **ciclo de espera** por recursos → ninguém progride.
- **4 condições de Coffman**: exclusão mútua · hold and wait · sem preempção · espera circular.
- **Prevenir** = quebrar **uma** condição (ex.: **ordem global de locks**).
- Saber diferenciar **deadlock / starvation / livelock**.
- Evitação = estado seguro (Banqueiro); Detecção = achar ciclos; Recuperação = abortar/preemptar.
