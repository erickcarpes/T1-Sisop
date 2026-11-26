# Interface e Sistemas de Arquivos — teoria para a P2

> Fonte: `_pdfs/gestao_arquivos.pdf` (base Silberschatz, cap. 11) + `_pdfs/arquivos_exercicios_revisao.pdf` + prática `Pratica_Arquivos_ES`.
> Na P2: métodos de acesso, atributos, integridade (inode/hash/mtime) e tipo real por *magic number*.

## 1. Conceito

**Arquivo** = espaço de endereçamento lógico contíguo, mapeado pelo SO para dispositivos físicos.

- **Abstração**: o SO oculta as propriedades físicas do armazenamento.
- **Persistência**: os dados sobrevivem a reinicializações.
- **Conteúdo**: texto, binário, imagem etc.

## 2. Atributos

| Atributo | O que é |
|---|---|
| **Nome** | identificador legível por humanos (ex.: `notas.txt`); pode mudar sem o arquivo deixar de ser o mesmo |
| **Identificador (ID)** | número único interno (número do inode no Unix); **não** é legível por humanos |
| **Tipo** | natureza do conteúdo, geralmente sugerida pela extensão |
| **Local** | ponteiro para dispositivo e posição dos dados |
| **Tamanho** | atual e, às vezes, máximo permitido |
| **Proteção** | quem pode ler/escrever/executar |
| **Datas e dono** | criação, último acesso, última modificação, dono |

## 3. Operações básicas

- **Criar**: achar espaço + adicionar entrada no diretório.
- **Abrir**: carregar metadados para a memória (tabela de arquivos abertos).
- **Ler/Escrever**: usam um **ponteiro de posição** por descritor aberto.
- **Reposicionar (`seek`)**: move o ponteiro.
- **Fechar**: libera a entrada na tabela; **apagar**; **truncar**.

### Tabelas de arquivos abertos
- **Por processo**: descritores abertos, modo de acesso, **ponteiro de posição** (cada processo tem o seu).
- **Global do sistema**: uma entrada por arquivo aberto (inode/FCB, contador de aberturas).
- As duas existem em paralelo porque vários processos podem abrir o **mesmo** arquivo com **posições independentes**, compartilhando os metadados.

## 4. Onde cada informação mora (essencial para a P2)

```
diretório ──> nome ──> identificador (inode)
inode     ──> atributos (ID, tamanho, dono, permissões, datas, ponteiros p/ blocos)
blocos    ──> conteúdo (bytes do arquivo)
```

- **Entrada de diretório**: associa **nome → identificador**. O nome mora no diretório, **não** nos blocos de dados.
- **Inode** (Unix/Linux): guarda atributos e ponteiros para os blocos. Nome genérico: **FCB (File Control Block)**.
- **Blocos de dados**: guardam só o conteúdo.
- **Hash SHA-256**: calculado **apenas sobre os bytes do conteúdo**. Não considera nome nem atributos.

### mtime × ctime
- **mtime**: última modificação do **conteúdo**.
- **ctime**: última mudança de **atributos** (permissões, dono...).
- `chmod` muda **só** o ctime; conteúdo e mtime não mudam.
- Datas podem ser **forjadas**: `touch` e `os.utime()` alteram o mtime sem mudar o conteúdo.

### Renomear × copiar × chmod

| Operação | Nome | ID/inode | Tamanho | mtime | Hash |
|---|---|---|---|---|---|
| **Renomear** | muda | igual | igual | igual | igual |
| **Copiar** | novo nome | **novo** | igual | preservável | igual |
| **chmod** | igual | igual | igual | igual | igual |
| **Alterar conteúdo + forjar mtime** | igual | igual | pode ficar igual | igual (forjado) | **muda** |

> Lição da P2: **só o hash prova integridade do conteúdo**. Ferramentas reais (Tripwire, AIDE) registram também inode, dono e permissões, porque hash sozinho não detecta troca de arquivo por cópia.

## 5. Métodos de acesso

### Sequencial
- Registros processados em ordem, um após o outro (`read next` / `write next`).
- Herdado das fitas magnéticas; compiladores e editores de texto leem assim.

### Direto (aleatório)
- O arquivo é visto como sequência numerada de registros/blocos.
- Pode ler/escrever **qualquer** registro pelo número (`read n`, `seek`), **sem** passar pelos anteriores.
- Modelo dos discos; essencial para bancos de dados (ler o registro 8.421 direto).

### Indexado
- Acesso por índice/chave; usado em arquivos com registros grandes (ISAM).

> O que define o método é o **padrão de acesso do programa**, não a mídia: um backup lê o disco em ordem → sequencial, embora o disco permita acesso direto.

## 6. Aritmética de registros (cai na prova)

Com registros de tamanho fixo `T`, numerados **a partir de 0**:

- Início do registro `n` = `n × T`.
- Após `reset` (ponteiro no byte 0) e `k` operações `read next`, o ponteiro fica em `k × T` e a próxima leitura retorna o registro `k`.

Exemplo (T = 256 B):
- Registro 41 → `41 × 256 = 10.496`.
- 6 `read next` (lidos 0..5) → ponteiro em `6 × 256 = 1.536` → próxima leitura = registro 6.

## 7. Diretórios

| Estrutura | Característica |
|---|---|
| **Um nível** | todos os arquivos numa única pasta; nomes únicos; sem organização |
| **Dois níveis** | um diretório por usuário (UFD) sobre o diretório raiz (MFD) |
| **Árvore** | hierarquia com caminhos absolutos/relativos; estrutura mais usada |
| **Grafo acíclico** | permite **compartilhar** arquivos/subdiretórios (links); sem ciclos |
| **Grafo geral** | permite ciclos; exige coleta de lixo (garbage collection) |

### Montagem (mounting)
- Um sistema de arquivos é anexado a um ponto de montagem da árvore, tornando-se acessível como se fizesse parte dela.
- Permite compor vários dispositivos/partições numa única hierarquia.

## 8. Compartilhamento: hard link × soft link

| | **Hard link** | **Soft/simbólico** |
|---|---|---|
| O que é | outra entrada de diretório apontando para o **mesmo inode** | arquivo que contém um **caminho** para outro |
| Inode | o **mesmo** | **outro** (o link tem o próprio inode) |
| Contador | inode tem **contador de referências** | — |
| Apagar o original | arquivo continua existindo (link mantém) | link fica **quebrado** (*dangling*) |
| Escopo | mesmo sistema de arquivos | pode atravessar sistemas |

- Em grafos acíclicos, apagar um arquivo compartilhado exige tratar referências: hard links usam contador; soft links podem gerar ponteiros pendentes.

## 9. Proteção e bloqueio

### Permissões
- Modelo Unix: dono / grupo / outros × ler / escrever / executar (`rwx`), via `chmod`.
- Alternativa mais fina: **ACL** (lista de controle de acesso) por usuário.

### File locking (condições de corrida)
- **Advisory (consultivo)**: o SO registra as travas; **não impede** um processo que ignore a verificação de ler/gravar à força. Depende da cooperação das aplicações (`flock`, `fcntl`).
- **Mandatory (mandatório)**: o kernel **intercepta** `read()`/`write()` e bloqueia acessos conflitantes, mesmo que o programa não verifique.
- Tipos: **shared** (leitura) e **exclusive** (escrita).

## 10. Tipo real de arquivo: extensão × magic number

| Forma de indicar o tipo | Onde |
|---|---|
| **Extensão** do nome | Windows (e costume geral) |
| **Magic number** (assinatura nos primeiros bytes) | Unix (`file`) |
| Atributos de tipo/criador | Mac clássico |

Assinaturas comuns:

| Tipo | Hex | Texto |
|---|---|---|
| PDF | `25 50 44 46` | `%PDF` |
| PNG | `89 50 4E 47` | `.PNG` |
| Executável Windows (PE) | `4D 5A` | `MZ` |

- O magic number fica nos **blocos de dados** (conteúdo), não no diretório.
- Extensão pode ser trocada livremente → arquivo com `.pdf` e conteúdo `MZ` é **suspeito** (disfarce típico de malware).
- Tamanho e datas coerentes **não** provam tipo nem integridade.

## 11. Alocação de espaço em disco

| Método | Como funciona | Vantagem | Desvantagem |
|---|---|---|---|
| **Contígua** | arquivo ocupa blocos consecutivos | acesso direto simples e rápido | fragmentação externa; difícil crescer |
| **Ligada** | blocos espalhados, cada um aponta para o próximo | sem fragmentação externa; cresce fácil | acesso direto ruim (percorrer a corrente); ponteiro quebrado perde o resto |
| **Indexada** | bloco de índices guarda os ponteiros dos blocos | acesso direto bom | overhead do bloco de índices |
| **Inode multinível** | ponteiros diretos + indireto simples/duplo/triplo (Unix) | arquivos grandes com acesso direto | cálculo de níveis |

- **FAT**: tabela com o encadeamento (usada em ligada/indexada).
- **Espaço livre**: bitmap (1 bit por bloco), lista ligada, agrupamento, contagem.
- **Confiabilidade**: verificação de consistência (`fsck`), **journaling** (registra a intenção antes de aplicar), RAID (redundância/desempenho).

## 12. VFS e sistemas distribuídos (material adicional)

- **VFS (Virtual File System)**: camada de abstração orientada a objetos que permite ao kernel tratar ext4, NTFS, NFS etc. por uma interface comum (`read()`, `write()`), tornando o sistema de arquivos transparente ao programador.
- **Semântica Unix**: escritas de um processo são imediatamente visíveis aos outros.
- **Semântica de sessão** (ex.: AFS): as alterações só valem ao fechar o arquivo; dois nós podem ter versões conflitantes.
- **DFS** (NFS, CIFS/SMB): sistema de arquivos remoto; cache e semântica de consistência são o desafio.

## 13. Pegadinhas frequentes

- Nome mora no **diretório**; atributos no **inode**; conteúdo nos **blocos**.
- Copiar **sempre** cria novo inode; renomear **nunca** muda o inode.
- Hash não muda com rename nem com chmod.
- mtime pode ser restaurado; só o hash denuncia alteração de conteúdo.
- Extensão ≠ tipo real; magic number está no conteúdo.
- Hard link mantém o arquivo vivo; soft link quebra.
- Advisory não impede; mandatory impede.
- Registros numerados a partir de **0**: registro `n` começa em `n×T`.
