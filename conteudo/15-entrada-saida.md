# Gestão de Entrada e Saída (E/S) — teoria para a P2

> Fonte: `_pdfs/gestao_io.pdf` (base Silberschatz, cap. 13) + práticas do repositório `Aulas_SisOp/Gestao_IO`.
> "Em muitos casos, o trabalho principal é a E/S, e o processamento é meramente incidental."

## 1. Conceitos de hardware

- **Porta**: ponto de conexão de **um** dispositivo com o computador (ex.: porta USB).
- **Barramento (bus)**: conjunto de **fios compartilhados** + protocolo rígido que define as mensagens. Ex.: PCI Express (PCIe).
- **Controladora**: eletrônica que opera uma porta, um barramento ou um dispositivo. Pode ser simples ou ter processador e memória próprios.
- **Driver**: código do SO que conversa com uma controladora específica e oferece ao kernel uma **interface uniforme**, escondendo as diferenças de hardware.

> Pegadinha: barramento ≠ porta. Porta = conexão de um dispositivo; barramento = fios compartilhados com protocolo.

## 2. Os quatro registradores da controladora

| Registrador | Quem acessa | Para quê |
|---|---|---|
| **status** | CPU **lê** | estado: ocupada (*busy*), pronta, erro, dado disponível |
| **control** | CPU **escreve** | iniciar comando / mudar modo de operação |
| **data-in** | CPU **lê** | obter dados vindos do dispositivo |
| **data-out** | CPU **escreve** | enviar dados ao dispositivo |

- Para saber se a controladora está ocupada: ler **status** e testar o bit *busy* (primeiro passo do handshake por polling).
- **Vetor de interrupções** **não** é registrador da controladora: é uma tabela na memória com os endereços das rotinas de tratamento.

## 3. Como a CPU alcança os registradores

| | E/S por portas (*port-mapped*) | E/S mapeada em memória (*memory-mapped*) |
|---|---|---|
| Onde ficam | espaço de endereços **separado** da memória | endereços do **próprio espaço de memória** |
| Instruções | especiais de E/S (`IN` e `OUT` no x86) | as mesmas `load`/`store` da RAM |
| Vantagem | isolamento natural da memória | rápida para grandes volumes |
| Risco | — | **um ponteiro errado pode alterar um registrador de dispositivo**; o SO protege essas regiões |
| Onde existe | processadores x86 | todas as arquiteturas; em ARM (Apple M1/M2) é a **única** forma |

- O Apple M1 **não tem** instruções `IN`/`OUT` e **não há portas de E/S para listar** no Mac → só E/S mapeada em memória.
- No Linux: `/proc/ioports` (portas) e `/proc/iomem` (E/S mapeada em memória); o `lspci` e o `lsusb` mostram os dispositivos.

## 4. Polling (espera ocupada)

- A CPU lê repetidamente o registrador de **status** até o bit `busy` ficar 0.
- Simples, mas **gasta ciclos de CPU** enquanto espera; aceitável para dispositivos muito rápidos.
- Handshake típico:
  1. Host lê `busy` até ficar 0.
  2. Host escreve o byte em `data-out` e marca `write`.
  3. Host liga o bit `command-ready`.
  4. Controladora vê `command-ready`, liga `busy`, lê comando e byte, executa a E/S.
  5. Controladora limpa `command-ready`, `error` e `busy`.
- Custo de cada consulta: ~**3 instruções** (ler o registrador, isolar o bit com AND, desviar se não estiver pronto).

## 5. Interrupções

- O dispositivo **avisa** a CPU quando termina (ou precisa de atenção), liberando a CPU para outras tarefas enquanto isso.
- A CPU verifica a linha de requisição de interrupção após (tipicamente) cada instrução.
- **Vetor de interrupções**: tabela com o endereço da rotina de tratamento (vetor + encadeamento: cada posição pode apontar para uma lista de handlers).
- **Mascarável**: pode ser desligada em trechos críticos (controladoras). **Não mascarável**: eventos graves (ex.: erro de memória).
- Ao atender: salva o estado, desvia para o handler, atende o dispositivo e restaura o estado.
- **Prioridades**: uma interrupção urgente pode interromper outra.
- O mesmo mecanismo serve para **exceções** (page fault) e **chamadas de sistema** (trap).
- PC comum trata **centenas** de interrupções por segundo; servidor, centenas de milhares.

> Polling × interrupção: polling a CPU **pergunta**; interrupção o dispositivo **avisa**. Para dispositivo muito rápido e frequente, polling pode ser mais eficiente (evita o custo de contexto); para dispositivo lento/esporádico, interrupção é melhor.

## 6. DMA (Direct Memory Access)

- **PIO (E/S programada)**: a CPU move os dados **byte a byte** e vigia os bits de status.
- **DMA**: a controladora transfere dados **diretamente entre o dispositivo e a memória**, sem a CPU copiar byte a byte.
- A CPU monta um bloco de comando (origem, destino, contagem), dispara e volta a trabalhar.
- Handshake: sinais `DMA-request` / `DMA-acknowledge`.
- **Roubo de ciclo (cycle stealing)**: enquanto o DMA usa o barramento, a CPU **só acessa as caches**.
- Ao final, uma **interrupção** avisa a CPU.
- Durante a transferência, o quadro/página usada como buffer fica **bloqueado** (não pode ser vítima de substituição), senão os dados seriam gravados por cima da página nova.

## 7. Tipos de dispositivo

| Dispositivo de **bloco** | Dispositivo de **caractere** |
|---|---|
| Acessado em blocos (ex.: disco) | Fluxo de bytes (ex.: teclado, mouse, modem, impressora) |
| `read()`, `write()`, `seek()` | `get()` e `put()` de um caractere |
| *raw I/O*: disco como vetor de blocos | leitura linha a linha por bibliotecas |
| *direct I/O*: sem buffer nem locks do SO | — |
| `mmap()`: arquivo vira vetor na memória | — |

- **`ioctl()`**: envia qualquer comando específico do driver sem criar nova chamada de sistema (ex.: tamanho do terminal via `TIOCGWINSZ`).
- Classificação no Linux: `stat.S_ISBLK()` (bloco) e `stat.S_ISCHR()` (caractere).

## 8. Modos de E/S

- **Bloqueante**: o processo espera a operação terminar.
- **Não bloqueante**: a chamada retorna imediatamente (com o que houver ou erro), o processo continua.
- **Assíncrona**: o processo dispara a operação e é notificado depois (continua executando).

## 9. Serviços do kernel para E/S

- **Escalonamento de E/S**: ordenar a fila de requisições (ex.: elevador/SCAN no disco) para melhorar desempenho.
- **Buffering**: guardar dados temporariamente entre produtor e consumidor de ritmos diferentes; absorve diferenças de velocidade e tamanho de transferência; permite cópia semântica (se o `write()` copia para o kernel, alterar o buffer do usuário depois não afeta o arquivo).
- **Caching**: manter cópia de dados em memória rápida (buffer cache) para evitar ou adiar E/S física.
- **Spooling**: fila em disco para dispositivo de acesso exclusivo (ex.: impressora).
- **Reserva de dispositivo / acesso exclusivo**: evitar disputa (ex.: acesso exclusivo a fitas).
- **Tratamento de erros**: E/S pode falhar; o SO reporta, tenta de novo ou isola o dispositivo.
- **Proteção**: usuário só acessa dispositivos por chamadas de sistema; regiões mapeadas são protegidas.

## 10. Estruturas do kernel e fluxo de um pedido de E/S

1. Aplicação chama `read()`.
2. SO verifica permissões, traduz o descritor para a estrutura do arquivo/dispositivo.
3. Camada do subsistema de E/S consulta o **driver** (major/minor number).
4. Driver aloca buffer e programa a controladora (registradores).
5. **DMA** transfere os dados para a memória.
6. Controladora interrompe; handler confirma e acorda o processo.
7. Dados são copiados para o buffer do usuário; `read()` retorna.

**STREAMS**: empilhamento de módulos de processamento entre o dispositivo e o processo (usado em Unix System V); no Linux não há STREAMS, mas o terminal tem camada equivalente.

## 11. Desempenho

- E/S é o gargalo típico; melhorias: cache, buffering, escalonamento, DMA, prefetch, reduzir trocas de contexto.
- Latência do disco = busca (seek) + rotação + transferência (para HDD).

## 12. Pegadinhas frequentes

- Na E/S **mapeada em memória** a CPU usa instruções **comuns**; na E/S por **portas** usa instruções **especiais**.
- `status` é lido; `control` é escrito — não inverta.
- DMA não dispensa a CPU de programar a transferência nem de ser avisada no fim.
- Interrupção não é polling: são estratégias opostas.
- Bloqueante ≠ não bloqueante ≠ assíncrona.
- `ioctl` serve para comandos do driver, não para leitura em massa de dados.
