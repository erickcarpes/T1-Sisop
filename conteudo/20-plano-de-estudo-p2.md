# Plano de estudo para a P2 (prova em 26/11/2026)

> **Fato estratégico:** na P1 a prova foi **idêntica à revisão**. Se o padrão se repetir, a P2 é esta mesma revisão de 20 questões. Prioridade absoluta: dominar as 20 questões de `17-p2-revisao-resolvida.md` — não apenas decorar a letra, mas saber **refazer a conta** (as alternativas podem mudar).

## Regra de ouro para esta prova

A prova é de **simulação + conceito**. As 20 questões se resolvem com 5 habilidades:

1. Rodar FIFO/LRU/OPT/Clock em grade (Q01, Q18).
2. Rodar pré-paginação com fila FIFO (Q13).
3. Rodar First/Next/Best-Fit com sobras (Q02, Q09).
4. Aplicar BASE/LIMITE (Q10).
5. Associar conceito → nome (Q04, Q05, Q06, Q07, Q08, Q11, Q12, Q14–Q17, Q19, Q20).

## Roteiro de 3 horas

| Tempo | O que fazer | Arquivo |
|---|---|---|
| 0:00–0:10 | Ler o cheatsheet inteiro | `18-cheatsheet-p2.md` |
| 0:10–0:40 | Resolver as 20 questões **sem consultar** (cronometrado) | `_pdfs/p2_revisao.pdf` |
| 0:40–1:10 | Corrigir e ler só os comentários das que errou/hesitou | `17-p2-revisao-resolvida.md` |
| 1:10–1:40 | Refazer as 4 simulações em papel: Q01, Q13, Q16, Q18 | `17-...` |
| 1:40–2:10 | Ler teoria dos tópicos com erro (memória virtual e/ou arquivos) | `14-`, `15-`, `16-` |
| 2:10–2:35 | Segunda bateria: 20 questões do material adicional | `19-material-adicional-drill.md` |
| 2:35–3:00 | Montar a cola A4 à mão | `21-cola-a4.md` |

## Roteiro de 45 minutos (emergência)

1. (10 min) `18-cheatsheet-p2.md`.
2. (15 min) Questões 01, 13, 18 — refazer as grades.
3. (10 min) Tabelas de Q02/Q09/Q10 e a tabela de integridade de Q08.
4. (10 min) Reler as 5 pegadinhas do fim do cheatsheet.

## Autoteste — você está pronto se conseguir, sem consultar

- [ ] Dizer a vítima do Clock com quadro bloqueado e o estado final dos bits.
- [ ] Contar faltas de FIFO e LRU para `3,4,3,2,6,3,5,6,4` com 3 quadros (7 e 6).
- [ ] Explicar por que FIFO pode ser melhor que LRU numa sequência específica.
- [ ] Rodar pré-paginação e apontar a página desperdiçada.
- [ ] Explicar por que 436 KB falha no First-Fit com 986 KB livres.
- [ ] Calcular BASE+relativo e dizer quais endereços dão trap.
- [ ] Listar as 8 políticas da memória virtual e a pergunta de cada uma.
- [ ] Dizer o que muda (nome/inode/tamanho/mtime/hash) em rename, cópia, chmod e conteúdo forjado.
- [ ] Distinguir E/S por portas × mapeada em memória (instruções, espaço, risco, ARM).
- [ ] Dizer qual registrador informa "ocupada" e qual recebe comando.
- [ ] Calcular o byte inicial do registro 41 e o ponteiro após 6 `read next`.
- [ ] Explicar por que `.pdf` com `4D 5A` é suspeito.

## Erros que mais custam pontos (revise 5 min antes de entrar)

1. **LRU sem renovar no acerto** → vira FIFO.
2. **Clock removendo a página apontada com R=1** → ignorar a 2ª chance.
3. **Não pular quadro bloqueado** por DMA.
4. **LIMITE tratado como endereço** → aceitar `relativo = LIMITE`.
5. **Somar buracos** para concluir que a alocação é possível.
6. **Contar a pré-paginação de `p` e `p+1` como 2 faltas** (é 1).
7. **Trocar `status` (leitura) por `control` (escrita)**.
8. **Achar que rename/cópia mudam o hash** (não mudam; cópia muda o inode).
9. **Colocar o magic number no diretório** (está no conteúdo).
10. **Achar que swap é RAM** (página no swap = falta).

## Sobre a cola (permitida!)

A prova permite **uma folha A4 manuscrita**, identificada com nome, matrícula, data e assinatura, entregue junto com a grade de respostas. Use `21-cola-a4.md` como layout. Regras: 100% à mão, a caneta, sem impressão/colagem; uso individual e não pode ser emprestada.
