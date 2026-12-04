# Mapa do firmware GP-50 V1.1.0 (Fase 2, parcial)

Data: 2026-12-03. Fonte: só análise do `.bin` no computador (`work/gp50-v1.1.0/`, seções descomprimidas com `tools/lzo1x_decode.py`). **Nada aqui foi verificado no dispositivo nem em emulador.** Endereços valem só para este firmware (SHA-256 `0e14f2b0…`).

Evidência usada: `análise` = leitura do binário.

## 1. Mapeamento de endereços do app (seção `0x62`)

- O app é linkado em `0x10000`: **endereço da CPU = `0x10000` + offset no `sec_62.bin`**. Evidência: `0xB0BEBDC9` no offset `0xC0` (a assinatura que o loader do GP-5 exige) e 542 de 858 strings têm um ponteiro de 32 bits que bate com essa base (com base 0, só 4). Evidência: análise.
- Isso resolve o problema que ficou em aberto no GP-150 (base absoluta). Aqui os ponteiros absolutos existem e funcionam.
- Desmontagem: `nds32le-elf-objdump -D -b binary -m nds32 sec_62.bin` (toolchain Andes em `frost-work/toolchains`). Saída em `work/gp50-v1.1.0/sec_62.dis` (455.950 linhas). O objdump desmonta a partir do offset 0 sem `--adjust-vma`, então some `0x10000` para obter o endereço da CPU.
- RAM: o linker do OpenGP5 usa `0x20004000` em diante; o app original tem globais em RAM, endereços ainda não mapeados.

## 2. Estrutura do app original

- SDK da MVsilicon (BP1048), com a camada do produto em `../UserSources/…` (caminhos de `assert` no binário):

| Módulo | Offset de string no arquivo |
|---|---|
| `Components/Encoder`, `KeyCheck`, `key/gpio_key` | `0xC3F34`–`0xC45B2` |
| `Components/MIDI/MidiWinGlobalCallback.c` | `0xC40D8` |
| `Components/PowerMgr`, `WinManager` | `0xC432C`, `0xC4508` |
| `GUI/Dlg/DlgDrum.c`, `DlgEffectSet.c` | `0xC5924`, `0xC5A0C` |
| `GUI/GuiCommon.c`, `GuiMainTask.c` | `0x11D808`, `0x11D9C0` |
| `PC_BT_Comm/ProtocolAnalysis.c` | `0x130A78` (protocolo com o Suite/PC: onde entrariam os comandos VFX) |
| `UserData/Data.c`, `UserData.c` | `0x130C5B`, `0x130F10` |
| `UserDriver/CtrlPin.c`, `DevCtrl.c`, `LcdBackgroundLed.c` | `0x130FA0`–`0x131194` |
| `appServices/config2UserApp/UserAppLoadInit.c` | `0x131344` (candidato a ponto de boot) |
| `bt_audio_app_src/main.c` | `0x1331C8` |

- **Cuidado com a lista de efeitos do SDK:** a string `audio effect list not equal` (`0x132714`), com `Noise Suppressor`, `DRC`, `EQ`, `Gain`, `AEC` (`0x132754`), é a lista de efeitos de áudio do SDK de Bluetooth/voz, **não** a biblioteca de efeitos de guitarra. Não confundir com as listas que o VFX precisa estender.
- Callbacks MIDI CC nomeados (`MidiCCPatchChange`, `MidiCCModuleOnOff`, `MidiCCKnobDataChangeLSB`, etc.) em `0xC4143`–`0xC4318`.

## 3. Blocos e rótulos

| Item | Offset no arquivo | Conteúdo |
|---|---|---|
| Tabela de nomes de bloco | `0x15B848` (11 ponteiros) | `NR, PRE, DST, AMP, CAB, EQ, MOD, DLY` e os 3 seguintes (`RVB`, `N->S`, `VOL`, conforme a tabela de rótulos em `0x15BB38`) |
| Rótulos de UI | `0x15BB38` (20 ponteiros) | `NR PRE DST AMP CAB EQ MOD DLY RVB N->S VOL Master BPM P-VOL …` |
| Rótulos de opções (enums) | `0xC5198` (447 ponteiros) | `Chorus/Vibrato`, `LP/BP/HP`, tubos `6L6/EL34/EL84`, oitavas, notas, etc. |
| Formatos de valor | `0xC46F8` | `%.0fHz`, `%.0fms`, `%.1fdB`, `1/4D`, `1/8T`… |

Blocos do GP-50: **NR, PRE, DST, AMP, CAB, EQ, MOD, DLY, RVB**. Correspondência provisória com os blocos do container VFX (`spec/06`): gate ↔ NR; pre ↔ PRE (que contém `Comp`, `C-Wah`, `OCTA`, `Detune`, `IToucher`, ou seja, o wah fica **dentro** de PRE, não existe bloco wah separado); drive ↔ DST; amp ↔ AMP; eq ↔ EQ; mod ↔ MOD; delay ↔ DLY; reverb ↔ RVB. **CAB não tem equivalente no VFX v5** (a decidir: ignorar ou pedir extensão ao spec).

## 4. Biblioteca de efeitos e presets: seção `0x65` (flash `0x190000`, 0x2D000 bytes)

A seção rotulada "presets" nas ferramentas do GP-5 contém **os presets de fábrica e a metadata da biblioteca de efeitos**. Evidência: análise.

| Região (offset na seção) | Conteúdo |
|---|---|
| `0x00000`–`0x0DBFF` | 64 slots de preset de 0x400 bytes; 55 têm a assinatura `A5 5A` e um nome em `+0x0A` (`GreatPedal`, `Neo Soul`, … `Finger AC`) |
| ~`0x10000` | tabela de offsets `u32` (ex.: `0x308C`, `0x313C`, `0x31F0`…) para registros de efeito |
| `0x10210` em diante | registros de efeito: nome (`Gate`, `Comp`, `Jet`, `Green OD`, `Bellman 59N`…), categoria (`Flanger`, `Distortion`, `Clean`…), nomes dos parâmetros (`Depth`, `Rate`, `Gain`, `VOL`…), e floats de faixa (mínimo, máximo, passo, padrão) em blocos de 4 bytes |

Implicações:
1. **A lista de efeitos de guitarra é dado em flash, não código.** Estendê-la exige (a) um registro novo nesse formato, (b) o leitor encontrar o registro, e (c) existir a implementação do efeito. O ponto (b) ainda não foi localizado no app.
2. O registro tem nome, categoria, parâmetros e faixas, ou seja, equivale ao "manifest resolvido" do VFX (`spec/04`), o que facilita a conversão do `0x1001`.
3. O layout exato de cada registro (campos entre os nomes e os floats, tamanhos, índice do algoritmo no DSP) **não foi decifrado**.
4. **A seção é gravada inteira junto de qualquer `flash` do GP-5/GP-50 que a inclua** e fica em `0x190000`, abaixo do armazenamento de presets de usuário (`0x171000` no GP-5). Modificá-la muda a biblioteca de fábrica; precisa de backup antes (não temos, ver `vfx-gp50.md` 5.1b).

### 4.1 Formato do registro de efeito (decifrado em parte, só análise)

Cabeçalho da região de efeitos em `0x10000` da seção: `FF FF FF FF`, depois `0x3DF4`, `0x3C0C`, `0x3C0C`, `0x0B0001FF` e uma tabela de `u32` com offsets (e valores pequenos intercalados, que parecem contagens de grupo; não confirmado). Os offsets da tabela **não** coincidem 1 a 1 com o início dos registros (diferenças de 8 e `0x34` bytes), então a tabela guarda mais de um ponteiro por efeito.

Cada registro de efeito, lido sequencialmente a partir de `0x101F8` (`Gate`):

| Parte | Formato | Evidência |
|---|---|---|
| parâmetros, `n` vezes | 24 bytes: `FF FF`, `u16` (offset do nome no pool de textos), 4 `float32` = **mínimo, máximo, passo, padrão**, 4 bytes finais: `[índice do parâmetro 00,01,02…] [flag: FF ou 00/01] [00] [tipo: 15, 22, 21…]` | `Gate`: 0/100/1/20 (`THRE`); `COMP`: dois parâmetros, 0/100/1/20 e 0/100/1/50; índices crescentes em todos os efeitos vistos |
| textos | strings terminadas em zero: nome do efeito, **categoria opcional**, depois um nome por parâmetro | `Jet`/`Flanger`/`Depth`…; `COMP`/`Comp`/`Sustain`/`VOL`; `Boost`/`Gain`/`+3dB`/`Bright` (sem categoria) |
| cabeçalho de 16 bytes **antes** dos parâmetros | ver abaixo | ver abaixo |

Cabeçalho (16 bytes imediatamente antes do primeiro parâmetro; o "separador" que eu tinha visto antes era o fim de um registro mais o cabeçalho do seguinte):

| Offset | Campo | Estado |
|---|---|---|
| `+0` | `u32`: **identificador do efeito dentro do bloco** (`1B` Gate, `00` COMP, `02` Green OD…) | **verificado no código**: `FUN_00019768` devolve `*(u32*)rec` e `FUN_00019782` procura o índice cujo `rec[0]` é igual a um id dado |
| `+1..+3` | restante do id | o byte `+3` é um código de grupo estável por bloco: `03` DST, `07` AMP, `01` EQ, `04` MOD, `0B` DLY, `0C` RVB, `0A` bloco 4, `0F` bloco 9; em PRE aparece `00`, `01` e `05`. Não é o número do bloco (que vem do índice da tabela) |
| `+4` | `u32`, `FFFFFFFF` na maioria; nos amps `0100000A`, `1600000A`… | há um getter (`FUN_000197ac`, devolve `-1` se não há registro); **significado desconhecido** (nos amps pode ser um cab associado, só hipótese) |
| `+8` | `u8` **número de parâmetros**, seguido de `FF FF FF` | **verificado no código** (`FUN_000197bc`, os laços de parâmetros e o cálculo do pool usam `rec[8]`) e nos dados (73 de 90) |
| `+9` | `u8` **flag enviada ao DSP** (`FUN_00019774` → `FUN_000466fe`) | **verificado**: vale `FF` em 83 efeitos e `00` nos 10 de reverb (bloco 8). O doc do OpenGP5 (GP-5) diz que um valor errado trava o DSP |
| `+12` | `u16` offset do **nome** no pool (sempre 0) | **verificado no código** (`FUN_000197ca`) |
| `+14` | `u16` **offset da categoria** no pool de textos; 0 = sem categoria | verificado nos dados (68 de 90) |

Cada parâmetro: o `u16` em `+2` é o **offset do nome do parâmetro no pool de textos** (verificado em 76 dos 90 com texto), não um identificador de parâmetro. Os 4 bytes finais do parâmetro continuam como descritos acima.

**Parser definitivo:** `tools/parse_lib65.py` lê a biblioteca pela estrutura que o próprio app usa (seção 4.2) e acha **93 efeitos** em 10 blocos, sem erros de contagem: NR 1, PRE 12, DST 10, AMP 32, bloco 4 (CAB) 1, EQ 5, MOD 11, DLY 10, RVB 10, bloco 9 ("Empty", categoria `Tone Clone`) 1. O parser antigo por padrão de bytes (`parse_sec65.py`, 95 registros aproximados) fica superado. Parâmetros cujo offset de nome cai no preenchimento são parâmetros sem nome (ex.: o 3º de `Detune`, o 2º de `Sora Fuzz`).

Amostra de efeitos do bloco de drive e pré: `Green OD`, `Yellow OD`, `Super OD`, `SM Dist`, `Plustortion`, `La Charger`, `Darktale`, `Sora Fuzz`, `Red Haze`; amps `Tweedy`, `Bellman 59N`, `Dark Twin`, `UK 45`, `Dizz VH`, `Eagle 120`, `Mess DualV`, `Classic Bass`; `AC Pre1/2`; EQs `Guitar EQ 1/2`, `Bass EQ 1/2`.


### 4.2 Como o app lê a biblioteca (decompilação no Ghidra, análise)

Endereços da CPU (= `0x10000` + offset do arquivo). Scripts em `tools/ghidra/` (`Xrefs.java`, `Decomp.java`), saídas em `work/decomp*.c`.

- **A biblioteca de efeitos está em flash `0x1A0000`** (= seção `0x65` + `0x10000`), acessada por XIP. A área `0x190000` guarda os presets de fábrica; `0x1D0000`–`0x1D2000` é a configuração global (`FUN_00049a72`).
- **Carga no boot:** a tarefa principal `FUN_0004beae` chama **`FUN_000196d8(0x1a0000)`** (`sethi $r0,#0x1a0` em `0x4C01E`, chamada em `0x4C02A`) e logo depois `FUN_00049ac8` (config global). **Esse é o ponto "depois da biblioteca de fábrica e antes do primeiro preset" que o `spec/10` pede.**
- `FUN_000196d8` aloca em RAM (`FUN_000196a8`, `malloc`) uma cópia de **0x3C bytes do cabeçalho** (guardada na global `gp-0xC8C4`) e, para cada um de **no máximo 10 blocos** (o byte `+0x13` do cabeçalho vale `0x0B`, e o código limita a 10), 8 bytes com a **contagem** de efeitos do bloco e mais uma palavra (globais `gp-0x35FC + 4*bloco`). Se o `malloc` falha, a biblioteca fica desligada (retorna 1).
- **Estrutura em flash**, relativa a `0x1A0000`:
  - `+0x04`, `+0x08`, `+0x0C`: `0x3DF4`, `0x3C0C`, `0x3C0C` (tamanhos; significado não confirmado)
  - `+0x13`: número de blocos (11)
  - `+0x14 + 4*bloco`: offset da tabela do bloco
  - tabela do bloco: `u32` contagem, depois `contagem` offsets `u32` de registro (relativos a `0x1A0000`)
  - registro: o cabeçalho de 16 bytes e os parâmetros descritos na seção 4.1, mais o pool de textos
  - Contagens verificadas: bloco 0 tem 1 efeito (`Gate`), bloco 1 tem 12, bloco 2 tem 10.
- **Getter único: `FUN_0001966a(bloco, índice)`** devolve `0x1A0000 + offset` do registro, ou 0 se a biblioteca não carregou, se o bloco é inválido (`>= cabeçalho[0x13]`); se o índice passa da contagem, usa o índice 0 em vez de recusar. **Todos** os leitores dos blocos de efeito passam por ele. Seus 11 chamadores são os getters de: id (`19768`), byte `+9` (`19774`), busca de índice por id (`19782`), campo `+4` (`197ac`), número de parâmetros (`197bc`), nome da categoria/efeito (`197ca`), nome de parâmetro (`1982e`), posição do parâmetro (`198a2`), busca por posição (`198c4`), e cópia de mínimo/máximo/passo/padrão e bytes (`1991e`). Os usuários estão em `0x439B6`–`0x45xxx` e `0x4557E` (UI, carga de preset), com um despachante `FUN_00043a02`/`00043a44`.
- **Blocos 4 (CAB) e 9 não usam essa biblioteca:** os despachantes desviam para tabelas em RAM com 0x48 bytes por entrada (`FUN_000199b0`, até 41 entradas; `FUN_00019d62`, até 80 entradas).
- Os registros são lidos **direto da flash** (ponteiro devolvido pelo getter), não copiados para RAM.

Implicações para o VFX (`spec/10`):
1. **Lista única e um ponto de leitura:** estender a biblioteca exige só que o getter e as contagens enxerguem os efeitos novos. Como os offsets dos registros são `u32` relativos a `0x1A0000`, um registro novo pode ficar em **qualquer endereço de flash alcançável a partir dessa base**, e a tabela de um bloco pode ser reapontada.
2. O limite de **10 blocos** e as **contagens copiadas para RAM no boot** significam que as contagens novas têm de estar corretas antes de `FUN_000196d8` ou ser corrigidas depois (a cópia em RAM é o que a verificação de índice usa).
3. O ponto de gancho natural é a chamada em `0x4C02A`: o argumento `0x1A0000` pode ser trocado por um cabeçalho montado (cópia da biblioteca de fábrica com os efeitos VFX anexados), e um passo antes disso valida e carrega os slots VFX.
4. **O identificador que o preset guarda é `rec[0]` (u32), não a posição**, o que casa com o requisito de presets por identificador. Falta provar como o **preset** guarda a referência (por id ou por índice) e como o id chega ao DSP.

### 4.3 Presets: referenciam o efeito por **id** (verificado em 3 presets)

Cada slot de preset (0x400 bytes a partir de `0x190000`, 55 válidos):

| Offset | Campo |
|---|---|
| `+0x00` | `A5 5A` assinatura, `01 00`, `FF FF`, `A6 01` (tamanho 0x1A6) |
| `+0x0A` | nome (ASCII, até 0x0B bytes) |
| `+0x18` | `u16` que muda por preset (`01BD`, `01BF`…): provável soma de verificação, não confirmado |
| `+0x1C` | ordem da cadeia: 10 bytes (`00 01 02 09 03 04 05 06 07 08`) |
| `+0x26 + 4*bloco` | **id `u32` do efeito do bloco** (`+0x26` NR = `0x1B`, `+0x2A` PRE, `+0x2E` DST, `+0x32` AMP, `+0x36` CAB, `+0x3A` EQ, `+0x3E` MOD, `+0x42` DLY, `+0x46` RVB, `+0x4A` bloco 9) |
| depois | valores dos parâmetros em floats (8 por bloco) |

Conferido contra a biblioteca nos presets `GreatPedal`, `Neo Soul` e `Star Night`: todos os ids resolvem para efeitos existentes (`Green OD`, `Mess DualV`, `Guitar EQ 2`, `B-Chorus`, `Ping Pong`, `Plate`…). **Isso atende ao requisito do VFX de guardar o identificador e não a posição.**

**Efeito ausente:** ao carregar, o app traduz id → índice com `FUN_00019782`, que percorre os efeitos do bloco e, **se não acha o id, devolve 0, ou seja, seleciona o primeiro efeito do bloco** (`Green OD`, `COMP`, `Tweedy`…). Isso **não** reproduz o comportamento exigido pelo `spec/10` ("o bloco deve passar o sinal"), então exigiria patch. Pior: ao salvar o preset de novo, o id original se perde.

### 4.4 Quem lê e quem grava a flash `0x176000`–`0x1BCFFF` (Ghidra, só análise)

Método: todos os `sethi` com valor em `0x190`–`0x1DF` na desmontagem do app (17), mais a decompilação do app inteiro (`tools/ghidra/DecompRange.java` → `work/app_all.c`, 6.130 funções), seguindo todos os chamadores da leitura de flash `FUN_00010f9e(endereço, destino, tamanho, …)`, da gravação `FUN_00011160(endereço, origem, tamanho, …)` e do apagamento de setor `FUN_000114be(1, setor, …)` (setor de 4 KB).

**Leitores:**

| Região | Quem | Como |
|---|---|---|
| `0x1A0000`–`0x1A3DF3` biblioteca | `FUN_000196d8` (boot) e o getter `FUN_0001966a` (4.2) | XIP, endereço montado com `sethi #0x1a0` (3 lugares) |
| **presets** | `FUN_0004972e(buf, slot, 0x1AA)` → `FUN_00010f9e((slot + 0x5DC) * 0x400, …)` | **slot 0–99 = usuário** em `0x177000 + slot*0x400` (até `0x18FFFF`); `FUN_00043fa6` tenta o slot do usuário, depois **`slot + 100` = fábrica em `0x190000 + n*0x400`**, e por fim monta um preset padrão. Só aceita o dado se começar com `A5 5A` (`u16` `0x5AA5`). Como `n` vai até 99, **a leitura de fábrica alcança `0x190000`–`0x1A8FFF`**, passando por cima da biblioteca e de `0x1A3E00`–`0x1A8FFF`. A assinatura impede que a biblioteca (começa com `FF FF`) vire preset. Os chamadores são `FUN_00041edc`, `FUN_00042a26` (handlers do protocolo do PC) e `FUN_00043fa6`. |
| `0x1B0000`–`0x1B0111` | `FUN_000491fe` → `FUN_0001786c(0x1B0000)` | tabela `[contagem=10][offsets]`; ligada à tarefa de áudio de 64 amostras `FUN_0004933e` (provável bateria/metrônomo, não confirmado) |
| `0x1B8000`–`0x1BCFFF` | `FUN_000491fe` → `FUN_00017a16(0x1B8000)` | `[contagem=4][offsets][tamanhos]`, 4 blocos de dados (provavelmente sons) |
| `0x176000` | `FUN_00049716` (grava), setor 0x176 (apaga) | registro de 1 setor, conteúdo não decifrado |

O `sethi #0x1b7` em `0x17394` é a constante 1.800.000 (tempo-limite), não endereço; o `sethi #0x196` em `0x6F540` está em código de cálculo, não é acesso à flash.

**Gravadores (todos os chamadores de `FUN_00011160` e `FUN_000114be`):** presets do usuário `0x177000`–`0x18FFFF` (`FUN_000496b4`/`FUN_000496de`, **faixa conferida**); setor `0x176000`; configuração global `0x1D0000`/`0x1D1000` (alternância) e `0x1D2000`–`0x1DEFFF`; Bluetooth `0x1F3000`–`0x1FAFFF` (BP info), `0x1FB000`–`0x1FDFFF`, `0x1FF000`. Exceção: `FUN_00051924` regrava um setor de 4 KB **em endereço arbitrário** (lê o setor, troca até 32 bytes do início, apaga e regrava), acionada pelo comando `0x11` de um interpretador de quadros `A5 5A … 16` (`FUN_00054416` → `FUN_000540d6` → `FUN_00051a3a`). Esse interpretador só recebe **blobs embutidos no firmware** (tabela de "parâmetros de efeito de áudio" do SDK em `0x142D38`, escolhida por `FUN_0004e846`), não mensagens de fora; não verifiquei se algum blob contém o comando `0x11`.

**Conclusões:**
1. **Nada no app grava `0x190000`–`0x1BCFFF`.** Só o atualizador escreve ali. Uma área VFX nessa faixa só seria alterada por uma atualização de firmware que inclua a seção `0x65` (essa atualização a apagaria).
2. **Área apagada usável, com cuidado:** `0x1A9000`–`0x1AFFFF` (28 KB) e `0x1B0200`–`0x1B7FFF` (31,5 KB) não são lidas por ninguém. `0x1A3E00`–`0x1A8FFF` é lida como preset de fábrica nos limites de 0x400: qualquer dado VFX ali **não pode ter `A5 5A` no início de um bloco de 0x400**. A regra da `LESSONS.md` continua: "sem referência" não prova "livre"; falta o *canary* no pedal.
3. Para gravar slots VFX em tempo de execução, o app já tem gravação e apagamento de setor, mas as regiões graváveis hoje são usuário/configuração/Bluetooth. Usar `0x1A9000`+ exige um gravador novo (ou o mesmo `FUN_00011160`) com faixa própria conferida.

### 4.5 Id → índice, salvamento e efeito ausente (Ghidra + objdump, só análise)

**Estado do preset ativo em RAM** (relativo a `gp`): buffer do preset (0x1AA bytes, mesmo formato da flash) em `gp-0xFAB`; portanto os ids por bloco ficam em **`gp-0xF85 + 4*bloco`** (= `gp-0x1010+0x8B`). O índice escolhido por bloco é um **vetor `u8` separado em `gp-0xD5A + bloco`** (`gp-0x1010+0x2B6`). Número do slot ativo em `gp-0x1008`.

**Tradução id → índice:** só `FUN_000439dc(bloco, id)` (blocos 4 e 9 têm funções próprias, os demais vão a `FUN_00019782`). É chamada logo depois de cada carga de preset, num laço sobre os 10 blocos que grava o vetor de índices: `FUN_000442f2` (fábrica/restauração), `FUN_00044e92` (início), `FUN_0004509a`, `FUN_00045102` (troca de preset, limite 99) e `FUN_00046bf4` (protocolo, `0x430B8`).

**O id não é regravado a partir do índice**, a não ser quando o usuário escolhe outro efeito: o único escritor da área de ids encontrado é `FUN_00045396` (chamado por `FUN_000453d0`, seleção de efeito), que grava `índice` e `id = rec[0]`. **Salvar grava o buffer como está:** `FUN_00045966(slot, nome)` → `FUN_0004468a` → `FUN_00049772` → `FUN_0004965a` (lê o setor de 4 KB, troca os 0x400 do slot com `memcpy` do buffer `gp-0xFAB`) e a tarefa `FUN_000498a6` apaga e regrava (`FUN_000496de`/`FUN_000496b4`, faixa `0x177000`–`0x18FFFF`). Os outros dois chamadores de `FUN_0004468a` (protocolo do PC, restauração de fábrica) gravam buffers recebidos ou de fábrica. **Conclusão: um id desconhecido sobrevive a carregar e salvar o preset**; só se perde se o usuário trocar o efeito do bloco. Os valores dos 8 parâmetros do bloco também ficam intactos (só são trocados pelos padrões na seleção de efeito, `FUN_000198f2` em `FUN_000453d0`; a limitação à faixa em `FUN_0004557e` só ocorre ao girar o botão).

**Leitores do vetor de índices** (24 acessos): getters de parâmetros/nomes (`FUN_00043a62`, `43a80`, `43ae2`, `43afc`, `43b0e`, `43b2c`, `43ba6`, `43c20`, `43c92`), `FUN_0004557e` (botão), `FUN_00045382`/`FUN_00045744` (índice para o DSP), `FUN_000456e6`/`FUN_000456ec` (cópia dos 10 índices, assert `DataFxNowListSet`), `FUN_00045c80`. Todos passam o índice ao getter `FUN_0001966a`, que trata índice ≥ contagem como 0. **Para o DSP:** carga completa `0x0000` (`FUN_00046366`, 0x170 bytes: índices `u8` por `FUN_000475d0` → `FUN_00045382`, flags por `FUN_00045950` → `rec[9]` do efeito escolhido), seleção `0x0005` (`FUN_000466fe`, índice `u16`) e mudança de parâmetro `0x0001` (`FUN_00046750`, 0x10 bytes). **O índice é `u8`**: no máximo 255 efeitos por bloco.

**Desenho proposto para "efeito ausente passa o sinal"** (não implementado nem testado):
1. O gancho de boot (seção 4.2, passo 2 do plano) acrescenta, **no fim da lista de cada bloco VFX** (0, 1, 2, 3, 5, 6, 7, 8), um registro "ausente": id reservado, `rec[9] = FF` (sem blob do bloco 10), **1 parâmetro** (todos os 93 de fábrica têm ≥ 1; zero parâmetros é um caso que a UI nunca viu, ver lição "The UI assumes…").
2. **Patch em `FUN_00019782`**: no caminho "não achou", devolver `contagem − 1` (o registro "ausente") em vez de 0. Bytes: CPU `0x197A6` (arquivo `sec_62.bin` `0x97A6`), original **`84 C0`** (`movi55 $r6,#0`), novo **`9F B9`** (`subi333 $r6,$r7,#1`; `$r7` = contagem devolvida por `FUN_00019746`). Montado com `nds32le-elf-as`. Com contagem 0 (biblioteca não carregada) o resultado é `0xFF`, e o getter já devolve 0 nesse estado.
3. **No DSP**, o mesmo índice precisa existir: um módulo "ausente" por bloco, último da lista, cujo `process` retorna sem tocar o buffer (o processamento é no lugar, então o sinal passa), dados de tamanho 0. Sem esse patch o DSP trocaria o índice por 0 (seção 5.2).
4. O id original continua no buffer do preset; quando o efeito volta a ser instalado, `FUN_00019782` o encontra de novo. Limitações: o registro "ausente" aparece na lista de seleção do bloco (escolhê-lo grava o id reservado); a ordem app/DSP tem de ser idêntica (ver seção 4.6).

**Ordem no boot (a confirmar):** a tarefa principal chama `FUN_000196d8` em `0x4C02A`; a carga do preset inicial `FUN_00044e92` vem de `FUN_00046c60`, chamada por `FUN_00027af0` (outra tarefa, provavelmente a GUI). Falta provar que a GUI só carrega o preset depois do gancho (no original, depois de `FUN_000196d8`).

### 4.6 Espaço para código novo no app (só análise)

- **Não há área livre dentro de `sec_62`**: nenhuma sequência de `FF` ≥ 1 KB; as de `00` (≤ 0x640) estão no meio de dados.
- O fim da seção (`0x16B540`–`0x16C6BF`, 0x1180 bytes) é a **imagem de `.data`**, copiada para RAM no início por `memcpy(gp-0xDD58, 0x16B540, 0x1180)` (`0x47C90`), com tamanho fixo. Logo, **código anexado depois de `0x16C6C0` não altera essa cópia**.
- Até o registro em `0x176000` sobram **0x9940 bytes (≈ 38 KB)**. Nenhum `sethi` do app aponta para `0x16C`–`0x175` (os `#0x168`/`#0x16B` são strings e a cópia de `.data`, dentro da seção). Crescer a seção `0x62` exige refazer o HTFW (tamanho, CRC, recompressão ou flag 0: risco R1).
- Alternativa: o trecho apagado `0x1A9000`–`0x1AFFFF`, dentro da seção `0x65` (não muda o tamanho de nenhuma seção, mas o *canary* continua pendente).
- RAM do gancho: as listas podem vir do `malloc` do próprio app (`FUN_0005cfc8`, já usado por `FUN_000196a8`). Como o getter soma `0x1A0000` a offsets `u32`, um registro ou tabela em RAM é alcançado com `offset = endereço − 0x1A0000` (aritmética módulo 2³²): **o getter não precisa de patch**, basta reapontar `cabeçalho[0x14 + 4*bloco]` na cópia em RAM (`gp-0xC8C4`) e atualizar a contagem em `*(gp-0x35FC)[bloco]`.

### 4.7 Partida do app com o DSP e ponto de gancho para S2 (só análise)

**Ordem no boot (resolve a pendência de 4.5):** a tarefa principal `FUN_0004beae` chama `FUN_000196d8(0x1a0000)` (biblioteca), `FUN_00049ac8` e então `FUN_0004b376`, que inicia a tarefa do DSP/GUI (`FUN_00027fe0`/`FUN_0002800a` → `FUN_00027b74` → `FUN_00027af0`). Portanto a biblioteca já está em RAM quando essa tarefa começa.

**`FUN_00046c60`** (início da tarefa, CPU `0x46C60`): `FUN_0001996a`, `FUN_00019cd4` (zera as tabelas dos blocos 4 e 9), **`FUN_00046892`** (consulta de versão `0x6000`; listas pedidas ao DSP: `0x2002` para os ids 0–40 de cab/IR por `FUN_00046842`, e Tone Clone 0–79 por `FUN_0004685a`), **`FUN_00044e92`** (carga do preset inicial) e `FUN_00046872`. Cada consulta é síncrona: envia (`FUN_00015480`) e espera em `FUN_000467a2` → `FUN_00046bcc`, que roda o receptor até não haver resposta pendente.

**Precedente do S2 no próprio firmware:** as tabelas em RAM dos blocos 4 e 9 (0x48 bytes por entrada, `gp-0x35D2 + 0x48*id`) são preenchidas pelas respostas do DSP (`FUN_00019c9a` para `0x2002`, `FUN_0001a052` para `0x7002`). E o envio de IR do PC ao DSP (`FUN_00019a4e`) já manda dados grandes pelo link: quadros `0x2000` de 0x1E8 bytes (0x1CC de dados), que o DSP junta e grava na própria flash. Um envio VFX (`0x1000`) pode seguir o mesmo caminho.

**Receptor do link no app:** `FUN_00046a0a` lê o quadro em `gp-0xD30` (tamanho até 0x200: payload ≤ 0x1FC), confere CRC-8 e despacha por comando: `0x6000`, `0x4001`, `0x5002`, `0x2002`, `0x7004`, `0x7005`, `0x7002`; os demais só limpam o "pendente" (`FUN_0001573e`). ~~Uma resposta VFX nova precisa de um desvio aqui.~~ **Não precisa (seção 5.5):** o quadro fica em `gp-0xD30` depois que `FUN_000467a2` retorna, e o código novo o lê ali.

**Gancho proposto (não implementado):** em `0x46C6E`, trocar `jal 0x44e92` (arquivo `0x36C6E`, bytes **`49 FF F1 12`**) por `jal vfx_boot`, código novo que: pergunta ao DSP a lista VFX aceita (um registro por consulta, até "fim"), monta as listas em RAM (fábrica + VFX ordenados por id + registro "ausente", seção 4.5), reaponta a cópia do cabeçalho e as contagens, e termina saltando para `0x44E92`. Assim as listas ficam prontas antes do preset inicial, na mesma tarefa.

## 5. DSP: como o efeito é escolhido (link entre processadores)

Fonte: `OpenGP5/docs/platform/valeton-dsp-link.md` (GP-5 V1.0.6, "other versions differ") e decompilação do GP-50.

- O app envia ao DSP pelo link serial quadros `[cmd u16][len u16][campos]`. **Verificado no GP-50:** `FUN_000466fe` monta o comando **`0x0005`** (tamanho `0x28`): `u8 módulo`, `u8 flag = rec[9]` (`FUN_00045950` → `FUN_00019774`), `u16 modelo = índice do efeito no bloco` e **8 floats** (`FUN_00045944`), e envia por `FUN_00015480`. É chamado ao selecionar um efeito (`FUN_000453d0`) e de `FUN_000475d8`.
- Segundo o doc do GP-5, a carga completa de preset (`0x0000`, `0x170` bytes) leva `model index[10]` ("posição na lista do módulo") e `flag[10]`; o DSP **ignora módulo ≥ 10** e **um `flag` errado o trava** (chama um callback ausente).
- **Consequência central:** o DSP escolhe o algoritmo pela **posição (índice)** do efeito na lista do bloco, **não** pelo id de 32 bits. O id só existe no lado do app (biblioteca e presets). O DSP tem, portanto, uma tabela interna de algoritmos por módulo na mesma ordem da biblioteca.
- Para um efeito VFX o app pode ficar com um índice depois do último de fábrica, mas **o DSP original não tem algoritmo para esse índice** e o comportamento é desconhecido (pode travar, ser ignorado ou tocar algo errado). Duas saídas: **(a)** patchar o DSP (seções `0x63`/`0x67`, Cortex-M4F, que ainda não foram analisadas) para despachar um índice VFX para código carregado; **(b)** processar o efeito na CPU de controle (NDS32) pelo *audio link* e deixar o módulo do DSP em bypass. A decisão da seção 5.2 de `vfx-gp50.md` depende disso.
- Os quadros `12 44/47/48/49/4A` dos handlers em `0x140B18` (`FUN_000420xx`, `FUN_00040xxx`) são **notificações para o PC/Suite** (mesmo formato `12 xx` da consulta de estado que respondeu no pedal), não o link com o DSP.

### 5.1 Seções do DSP (Ghidra, só análise)

**`0x63` (firmware do DSP, `sec_63.bin`)**: Cortex-M4F; carregada em DSP flash `0x4000` (endereço = `0x4000` + offset). Cabeçalho de 1 KB (`V110` em `+0x08`), tabela de vetores em `0x4400` (SP `0x20005AE8`, reset `0x4C2C` Thumb), em acordo com `OpenGP5/platform/dsp/link.ld`. Importada no Ghidra (`ARM:LE:32:Cortex`, base `0x4000`): **296 funções**, 9.210 instruções. **Não contém os algoritmos de efeito** (é pequena); tem o laço de áudio, o link e utilitários (ex.: inicialização de FFT em `0xB18C`). Os endereços de tabelas de comandos que o doc do GP-5 cita (`0x8DD0`…) **não coincidem** com o GP-50 (versão diferente), como o próprio doc avisa.

**`0x67` (dados do DSP, `sec_67.bin`, DSP flash `0x14000`, 357.352 bytes) é a biblioteca de módulos de efeito do DSP**, com o **mesmo cabeçalho e a mesma tabela de blocos da biblioteca do app**: `0x1523`, `0x573E8` (= tamanho da seção), `0x1E8`, `FFFFFFFF`, `0x0B0001FF` (11 blocos), tabela de blocos em `+0x14` com entradas `0x40, 0x48, 0x7C, 0xA8, 0x12C, 0x134, 0x14C, 0x17C, 0x1A8, 0x1D4`, e para cada bloco `[contagem][offsets]`. **As contagens são idênticas às do app: 1, 12, 10, 32, 1, 5, 11, 10, 10, 1 = 93 módulos**, na mesma ordem, o que explica por que o app só manda ao DSP o **índice**.

Cada módulo é um blob com cabeçalho de `0x20`–`0x28` bytes e código Thumb-2/VFP **ligado para rodar em `0x10000000` (LARGE)**. Campos observados (`tools/parse_dsplib67.py`): `u32` tamanho do cabeçalho, `u32` tamanho do código, `u32` tamanho total (igual à distância até o próximo módulo), `u32` (0 em PRE/NR; `0x554`, `0x478`… nos drives e amps, provável tamanho de estado), depois **dois ponteiros de entrada** `0x10000xxx|1` (por ex. Gate: `0x10000021`, `0x10000091`; Green OD: `0x100038B5`, `0x10003AC9`), que parecem ser `init` e `process`. Tamanhos de módulo de 0x4B8 a 0x1CB8 bytes. O Frost reproduz esse esquema ("overlays": módulos em flash copiados para `LARGE` quando a rota os usa), o que confirma a ideia geral, mas **o Frost usa formato próprio, não o do original**.

Isso é favorável ao VFX: **o DSP original já é orientado a dados**: um módulo novo no formato acima, na lista do bloco, pode ser carregado pelo mesmo caminho **sem mudar o código do DSP**, se o carregador ler contagem e offsets da flash a cada rota (e não copiá-los uma vez para uma tabela fixa) e se não houver limite embutido. **Nada disso foi provado.**

**Espaço livre (medido):**
- **App:** ~~80 KB apagados em `0x1A4000`–`0x1B7FFF`~~ **Errado (corrigido na seção 4.4):** a área apagada tem dois trechos, `0x1A3E00`–`0x1AFFFF` (0xC200 bytes) e `0x1B0200`–`0x1B7FFF` (0x7E00), separados por uma tabela viva em `0x1B0000`; e `0x1B8000`–`0x1BCFFF` também tem dados. Além disso, a leitura de presets de fábrica alcança até `0x1A8FFF`.
- **DSP:** `0x67` termina em DSP flash `0x6B3E8`; pelo doc do GP-5 a seção `0x67` pode ir até `0x114000` (início de `0x66`), o que daria **cerca de 690 KB livres**. **Não verificado no GP-50** (o tamanho real da flash do DSP e a posição de `0x66` precisam ser conferidos; `flash_hash.py` do Frost faz isso, mas só em firmware modificado).

~~O que ainda não achei: o carregador de módulos.~~ **Achado (seção 5.2).** A busca anterior falhou porque a base `0x14000` é um imediato passado como argumento (`FUN_00005274(0x14000)`), e as janelas de destino ficam numa tabela da seção `.data`, que é comprimida no `.bin` e só existe em RAM depois do *scatter-load*.

### 5.2 Carregador de módulos do DSP (Ghidra + objdump, só análise)

Endereços do DSP (= `0x4000` + offset do `sec_63.bin`). Ferramentas novas: `tools/dsp_scatter63.py` (refaz o *scatter-load* do início do DSP e grava as imagens de RAM em `work/gp50-v1.1.0/dsp_ram/`), `tools/dsp_windows67.py` (confere cada módulo contra a janela do seu bloco; saída em `work/dsp_windows.txt`), `tools/ghidra/DecompRange.java` (decompila todas as funções de uma faixa; saída em `work/dsp_all.c`).

**Despacho dos comandos do link.** `FUN_00006448` confere comprimento e CRC (NAK `0x13`), separa grupo (nibble alto) e índice, e chama a tabela do grupo (`tbb` em `0x6484`). Tabelas: grupo 0 em `0x98B0` (8 entradas), grupo 1 em `0x94A8` (2), grupo 2 em `0x98EC` (4), grupo 3 vazio, grupo 4 em `0x9914` (3), grupo 5 em `0x992C` (4), grupo 6 em `0x993C` (5), grupo 7 em `0x98FC` (6). Mesma organização do GP-5 V1.0.6, endereços diferentes. Grupo 0: `0x0000` → `0x572C`, `0x0001` → `0x5756`, `0x0002` → `0x578C`, `0x0003` → `0x57A8`, `0x0004` → `0x5774`, `0x0005` → `0x5744`, `0x0006` → `0x5710`, `0x0007` → `0x57D8`.

**Os handlers não carregam nada:** `0x0000` (`FUN_00006a3c`) e `0x0005` (`FUN_00006774`) só copiam índices, flags e parâmetros para o bloco de controle em RAM `0x20001BF4` e marcam a "ação" em `+0x2E1` = 2. Campos: índice do modelo por módulo em `+0x171+m`, flag em `+0x17B+m`, último índice carregado em `+0x196+m`, parâmetros em `+0x30+m*0x20` e `+0x1A0+m*0x20`, número de blocos da biblioteca em `+0x185`. Se o módulo está desligado (`FUN_00006600`, máscara em `+0x0A`), o `0x0005` fica guardado em `0x20001F00 + m*0x24` e é aplicado ao religar.

**Quem carrega:** a máquina de estados `FUN_0000f590` (código que roda em RAM; o Ghidra o mostra no endereço de carga em flash), quando a ação é 2, chama para cada módulo 0..8 (ou com o bloco 9 no lugar de AMP+CAB, quando o bloco 9 está ligado) `FUN_0000662c(m, 1)` (seleção e cópia) e `FUN_00006584(m)` (init). Antes, desliga interrupções e faz `DSB`/`ISB`. **Toda troca recarrega e reinicia a cadeia inteira.**

**Biblioteca em RAM, uma vez no boot:** `FUN_0000932c` (init) → `FUN_000065d0` → **`FUN_00005274(0x14000)`**. A biblioteca do DSP está em **DSP flash `0x14000`** (início da seção `0x67`), lida direto (XIP). Recusa se o nº de blocos (`+0x13`) for ≥ 12; copia o cabeçalho para o heap (`malloc` = `FUN_00004634`) e, para cada bloco, um vetor `[contagem][ponteiros absolutos]` também no heap. **Não há limite fixo de módulos por bloco** (só o heap). Como no app, **as contagens são lidas uma única vez no boot**: um módulo acrescentado depois só aparece se este passo rodar de novo.

**Seleção e cópia: `FUN_00005328(bloco, índice, janela*)`:**
- **índice ≥ contagem → usa o índice 0** (sem erro, sem passar o sinal), igual ao app;
- zera a janela de código (`FUN_00004960(dst, cap)`) e copia `código` com o **tamanho do módulo**, **sem comparar com a capacidade da janela** (estouro possível com um módulo grande demais: o carregador VFX precisa validar isso);
- se a janela de dados tem capacidade ≠ 0, zera e copia os dados do mesmo modo;
- guarda o ponteiro do cabeçalho do módulo em `0x200028A8[bloco]`; depois `FUN_000053b4` chama `init` = `*(hdr+0x10)` com `(parâmetros do bloco, &tempo_da_batida_ms)`, e o laço de áudio `FUN_0000ee30` chama `process` = `*(hdr+0x14)` por meio de `FUN_000053d0`, em blocos de **64 amostras** (`local_138 = 0x40`).
- O último bloco da biblioteca (bloco 10, 2 entradas) é especial: é copiado **cru** (o registro inteiro) para a janela "flag" do módulo. É isso que o byte `+9` do registro do app escolhe (`FUN_0000662c`: se `flag ≠ 0xFF`, carrega `bloco10[flag]`; índice fora da faixa → 0). Os reverbs usam flag 0: seu código próprio tem ≤ 0x118 bytes e o motor comum de reverb é o blob do bloco 10 (`0x10018800`). Isso explica o "flag errado trava" do doc do GP-5; **neste firmware o índice é limitado**, mas carregar o blob numa janela errada ainda pode travar (não testado).

**Formato do módulo (verificado nos 93):** `+0x00` offset do código, `+0x04` tamanho do código, `+0x08` offset dos dados, `+0x0C` tamanho dos dados, `+0x10` entrada `init`, `+0x14` entrada `process` (Thumb, absolutas). Tamanho total = offset dos dados + tamanho dos dados (bate com a distância ao módulo seguinte). As duas entradas caem dentro do código copiado.

**Janelas por bloco** (tabela `.data` em `0x200016F8`: 10 pares `{janela principal*, janela flag*}`, cada uma `{destino do código, capacidade, destino dos dados, capacidade}`):

| Bloco | Código (destino + capacidade) | Maior módulo de fábrica | Dados | Maior | Janela "flag" |
|---|---|---|---|---|---|
| NR | `0x10000000` + 0xC00 | 0xA60 | — | — | — |
| PRE | `0x10000C00` + 0x2C00 | 0x1910 | — | — | — |
| DST | `0x10003800` + 0x1000 | 0xCA4 | `0x28004000` + 0x1400 | 0x88C | — |
| AMP | `0x10004800` + 0x2C00 | 0x291C | `0x28005400` + 0x1800 | 0x978 | — |
| CAB | `0x10007400` + 0x1800 | 0x808 | `0x28006C00` + 0xC00 | 0x74C | — |
| EQ | `0x10008C00` + 0x1400 | 0x1394 | `0x28007800` + 0x800 | 0x174 | `0x10009000` + 0x1000 (dentro da janela de código; sem uso hoje) |
| MOD | `0x1000A000` + 0x2000 | 0x1020 | — | — | — |
| DLY | `0x1000C000` + 0xC400 | 0x1110 | — | — | — |
| RVB | `0x10018400` + 0x7000 | 0x118 | — | — | `0x10018800` + 0x6C00 (motor de reverb do bloco 10) |
| bloco 9 | `0x10004800` + 0x4400 (= AMP+CAB) | 0x1910 | `0x28005400` + 0x2400 | 0xD2C | — |

As janelas de código são contíguas de `0x10000000` a `0x1001F400`; logo acima, `0x1001F400`–`0x1001FFFF` é zerado no boot e usado pelo firmware. **Um módulo é ligado para o endereço fixo da janela do seu bloco** (não é relocável); um módulo VFX teria de ser ligado do mesmo modo e caber na janela. Módulos sem janela de dados guardam estado onde? Hipóteses: depois do código, dentro da janela (DLY tem 0xC400 de janela e 0x1110 de código), ou na região externa `0x29000000` (0xD7580 bytes zerados no boot). **Não verificado.**

**Imagem de RAM do DSP** (tabela do *scatter-load* em `0xE684`, 5 regiões): `0xE6D4` → `0x20000000` (0x1578 bytes copiados: código que roda em RAM e *thunks*), `0xFC4C` → `0x20001578` (0x244 bytes, `.data` comprimida, algoritmo RW do compilador Arm em `0x451C`), zera `0x1001F400` (0xC00), `0x200017BC` (0x432C, `.bss`) e **`0x29000000` (0xD7580)**.

**Mapa da flash do DSP** (de constantes do código, só análise): `0x4000` firmware (`0x63`); `0x14000` biblioteca de módulos (`0x67`, termina em `0x6B3E8`); `0x114000` (0xE000) e `0x122000` (0x36000) dados de fábrica de cabs/Tone Clone, lidos por `FUN_00007188` e `FUN_00007a68` com assinatura `0x5AA5`: é a seção **`0x66`** (0x43FE4 bytes, de `0x114000` a `0x157FE4`; o conteúdo bate: `A5 5A` em `+0` e em `+0xE000`); `0x158000` (0x78000) área do usuário, que o DSP formata se inválida (`FUN_00007480` → `FUN_00007308`), ou seja, **o DSP tem rotina própria de gravar a sua flash**. Entre `0x6B3E8` e `0x113FFF` há **≈ 675 KB sem referência** no código (isso **não** prova que estão livres; ver `LESSONS.md`). Tamanho total da flash do DSP: desconhecido (a maior referência vai até `0x1D0000`).

**Consequências para o VFX no DSP:**
1. Um módulo VFX pode entrar **sem mudar o caminho de cópia/chamada do DSP**, se estiver na lista do bloco antes do boot do DSP e for ligado para a janela do bloco. Mas as listas vêm da flash `0x14000` e são lidas uma vez: instalar sem regravar o firmware exige **patch no DSP** (montar as listas em RAM a partir de slots VFX, como no app) ou gravar a biblioteca `0x67` (o que o spec chama de regravar firmware).
2. O carregador VFX deve recusar módulos maiores que a janela (o original não confere). Isso define `blocks[].memory` do *target*.
3. Índice desconhecido seleciona o módulo 0, nos dois processadores: o "efeito ausente passa o sinal" do `spec/10` exige patch no app (de preferência) e, por segurança, no DSP.
4. O processamento é por blocos de 64 amostras; a taxa de áudio continua não medida.

### 5.3 ABI dos módulos, memória e gravação da flash do DSP (só análise)

Fonte: desmontagem de módulos na sua janela (Gate `0x10000000`, Green OD `0x10003800`, primeiro delay `0x1000C000`) e do chamador `FUN_0000ee30`/`FUN_000053d0`; varredura de pares `movw/movt` em todos os módulos.

**ABI (AAPCS com VFP, floats em `s0…`):**
- `init(float params[8], uint32_t *beat_ms)`: `r0` = parâmetros do bloco (`0x20001BF4 + 0x1A0 + 32*bloco`), `r1` = ponteiro para `60000 / BPM`. Chamado a cada recarga da cadeia (5.2).
- `process(float *buf, uint16_t frames, float params[8], r3 = ?, [sp+0] uint8_t *ligado, [sp+4] uint32_t *beat_ms, [sp+8] = ?)`. `buf` = **64 quadros estéreo intercalados em float (L, R)**, processados **no lugar**; os módulos vistos escrevem o mesmo valor em L e R (entrada mono, como diz o doc de hardware do OpenGP5). `*ligado` = bit do bloco na máscara `+0x188` do bloco de controle. **`process` é chamado também com o bloco desligado** (`*ligado = 0`): o próprio módulo faz o bypass e deixa a cauda soar (o delay segue esvaziando o buffer e só zera tudo quando a cauda acaba). Isso combina com o modelo de cauda do VFX (`spec/03`). `r3` e `[sp+8]` não foram decifrados.
- **Taxa:** as constantes apontam para **44,1 kHz** (`44100.0f` no firmware do DSP, passada a `FUN_00008fe8`; nove `44100.0f`, quatro `1/44100` e `movw #44100` nos módulos; nenhum 48000). **Não medido** (a lição pede medir pelo eco de um delay de fábrica).

**Onde fica o estado:** **na sobra da janela de código**, logo depois do código (Gate: estado em `0x10000A64`, código até `0x10000A60`). A janela é zerada inteira antes da cópia, então o estado começa zerado a cada troca. O primeiro delay guarda a linha de atraso aí mesmo: **22.050 amostras em fp16 (44.100 bytes), gravadas uma amostra sim, outra não** (meia taxa), cerca de 1 s. Nenhum módulo usa `0x29000000` por `movw/movt` (os candidatos por literal eram bytes de instrução). Portanto **a memória de um bloco VFX = capacidade da janela − tamanho do código** (DLY ≈ 49 KB, MOD ≈ 8 KB, DST ≈ 4 KB…).

**`0x28000000` é o coprocessador de ponto flutuante programável** (OpenGP5 `docs/platform/hardware.md`; o OpenGP5 não o usa porque não foi mais rápido que o M4). A "parte de dados" do módulo (a que vai para `0x28004000`+) **não é uma tabela: parece o programa do coprocessador** (palavras como `0x70060000`, `0x50080010`). Os módulos de DST, AMP, CAB, EQ e bloco 9 também usam **endereços fixos por bloco em `0x28000000`–`0x28003FFF`** (DST perto de `0x2800064C`, AMP `0x28000E60`, CAB `0x28001600`–`0x28003DF8`, EQ `0x28003E70`), provavelmente a memória de dados do coprocessador. **Um módulo VFX não deve usar o coprocessador**: dados de tamanho 0 e só código M4F. `0x29000000` (0xD7580 bytes zerados no boot): uso desconhecido; não está na tabela de memória do OpenGP5 (32 KB em `0x20000000`, 128 KB em `0x10000000`).

**Comandos de slot do DSP** (grupo 2: `0x2000` `0x555C`, `0x2001` `0x5672`, `0x2002` `0x5604`, `0x2003` `0x55D8`; grupo 7: `0x7000` `0x57EC`, `0x7001` `0x5936`, `0x7002` `0x58C2`, `0x7003` `0x589A`, `0x7004` `0x5868`, `0x7005` `0x586A`):
- `0x2000` (`0x555C`): bloco de envio de IR do usuário: id `0x15..0x28` (20 slots), sub-índice < 5; junta 0x800 bytes num buffer e então grava (`FUN_00007a18` → `FUN_000078bc`, nome `User IR`). `0x2001` (`0x5672`): grava o nome/registro do slot (`FUN_000070e0` → `FUN_0000751a`). `0x2003` (`0x55D8`): apaga (`FUN_00006f80`, marca a entrada como 0) e manda recarregar a cadeia.
- `0x7001` (`0x5936`) / `0x7003` (`0x589A`): o mesmo para **80 slots de Tone Clone** (id interno = n + 0x29).
- **Os ids são conferidos contra faixas fixas** (resposta NAK `0x13` fora delas) e o endereço sai da tabela de regiões, não da mensagem: **não há gravação em endereço arbitrário por esses comandos** (só análise).

**Gravação da flash do DSP:** os primitivos rodam **em RAM**: apagar setor de **4 KB** (`FUN_00007b30` → `0x200001F0`, argumento `{endereço, 0x1000, 1}`) e programar respeitando a página (`FUN_00007b6c` → `0x200002A0`, `{endereço, tamanho, origem}`); interrupções desligadas durante cada operação. Controlador de flash SPI em `0x40050000` (ex.: comando `0x99`, *reset* da memória, em `0x20000214`). A área do usuário em `0x158000` (0x78000) tem índice de até 100 entradas de 0x48 bytes em setores de 4 KB, com 3 cópias do cabeçalho (`FUN_00007308`, assinaturas `0x5AFA`/`0x5AFF`). **Isso é um caminho de gravação já testado pelo fabricante, que um patch VFX no DSP poderia reutilizar** (setores livres a escolher e provar).

**Ainda não verificado no DSP:** `r3` e o 7º argumento de `process`; uso de `0x29000000`; taxa medida; mapa exato dos 20 slots de IR (`0x122000`?) e dos 80 de Tone Clone dentro de `0x158000`; tamanho total da flash do DSP; se o *updater* residente (fora do `.bin`) apaga a região inteira de `0x67` ao atualizar.

### 5.4 Espaço no DSP para o patch S2 (só análise)

- **Heap:** `__user_initial_stackheap` (`0x45F8`) devolve heap `0x20003AE8`–`0x20004AE8` (**4 KB**) e pilha `0x20004AE8`–`0x20005AE8` (8 KB, topo = SP inicial do vetor). O `malloc` (`FUN_00004634`) só é chamado por `FUN_00005274` (cabeçalho e vetores da biblioteca, ≈ 0,5 KB): sobram ≈ 3,5 KB para vetores novos.
- **Estrutura da biblioteca em RAM:** global `0x20001750` → cópia do cabeçalho (`0x14 + 4*nblocos` bytes); `[+0x14 + 4*bloco]` → vetor `[contagem][ponteiros absolutos dos módulos]`; nº de blocos ≤ 11 (`cmp #11; bls`). Um patch pode, logo depois de `FUN_00005274(0x14000)` (chamada por `FUN_000065d0`), alocar vetores maiores (fábrica + VFX + "ausente") e trocar o ponteiro de cada bloco com uma escrita.
- **Módulo "ausente":** como `init`/`process` só precisam retornar, o código é um `bx lr` (independente de posição); basta um cabeçalho de módulo por bloco (`+0x10`/`+0x14` = endereço da janela do bloco | 1), código de 4 bytes e dados 0.
- **Código novo:** `sec_63` termina em DSP flash `0xFD38`; o OpenGP5 dá à seção `0x63` até **64 KB** (até `0x13FFF`), ou seja, ≈ 17 KB para anexar (a tabela do *scatter-load* usa endereços explícitos; o cabeçalho de 1 KB só tem `V110` e o endereço dos vetores, sem tamanho). O limite de 64 KB vem do GP-5 e **não foi confirmado no GP-50**.
- **RAM acima de `0x20005AE8`** (até `0x20007FFF`): os literais encontrados nessa faixa são bytes de instrução (endereços ímpares, ou dentro de `FUN_00005274`); uso não confirmado.
- **Slots VFX:** a faixa `0x6B3E8`–`0x113FFF` da flash do DSP não tem referência. Risco: a tabela de seções do OpenGP5 dá à seção `0x67` até 1 MB; **não se sabe se o atualizador apaga só o tamanho gravado ou a faixa toda**. Se apagar tudo, uma atualização com `0x67` apaga os efeitos instalados (o firmware volta a funcionar sem eles; os presets mantêm os ids).
- **Comandos novos no DSP:** o despachante (`FUN_00006448`, `tbb` em `0x6484`) tem tabelas por grupo com limite; o grupo 3 está vazio. ~~Será preciso ampliar uma tabela~~ **Resolvido (5.5):** o grupo 3 tem um slot de ponteiro único em flash, vazio, que basta preencher.
- **Correção do módulo "ausente":** como `init`/`process` são ponteiros absolutos e o código pode ter tamanho 0, **um único cabeçalho serve para todos os blocos** (5.5); não é preciso um por bloco.

### 5.5 Desenho do S2: comando VFX no link e ganchos (só análise; nada montado nem testado)

**Formato do link, confirmado nos dois lados.** Quadro `[crc8 u8][tamanho u16][tipo u8][payload]`, com o CRC-8 calculado sobre o payload (DSP `FUN_00006394`, app `FUN_0001540a`) e o tamanho contando os 4 bytes do cabeçalho. O payload é `[cmd u16][tamanho u16][dados]`, e esse segundo tamanho conta os seus 4 bytes (ex.: resposta `0x2002` = `0x4C` = 4 + 0x48). Limites:
- app → DSP: payload ≤ 0x1FC (`FUN_00015480` recusa `≥ 0x1FD`); o DSP lê até 0x200 bytes (`FUN_000063b4` → `FUN_00009208(…, 0x200)`);
- DSP → app: quadro ≤ 0x200 (receptor `FUN_00046a0a`), e o buffer `gp-0xD30`–`gp-0xB31` tem 0x200 bytes sem outro usuário (busca dos offsets `gp-0xD30`…`gp-0xB30` em `app_all.c`).

**DSP: um comando novo com 4 bytes.** No `FUN_00006448`, o grupo 3 só aceita o índice 0 e lê o handler em `*(0x94A8 − 0xC)` = **DSP flash `0x949C`**, que vale **0** (handler ausente → ignora). Só o despachante referencia esse endereço (busca de literais `0x9480`–`0x94B8`: `0x94A8` em `0x64F4`, `0x94A0` em `0x57A4`, `0x94B0` em `0x63B0`, que é a tabela de CRC). **Patch: gravar em `0x949C` (offset `0x549C` do `sec_63.bin`) o endereço do handler novo | 1** ganha o comando **`0x3000`**. O handler recebe `(payload + 4, tamanho − 4)`, roda no laço principal (`FUN_0000942a` → `FUN_000063b4`, fora de interrupção) e responde com **`FUN_00008D10(buf, tamanho)`** (quadro de dados) ou com `FUN_00008D50(código)` (status de 4 bytes; `0x14` = OK). Modelo: o handler de `0x2002` em `0x5604` monta `[0x2002][0x4C][dados]` e chama `FUN_00008D10`.

**DSP: gancho de boot com 4 bytes.** Em `FUN_000065d0`, **`0x65D6`: `bl 0x5274` (`f7fe fe4d`) → `bl vfx_dsp_boot`**. O código novo chama `FUN_00005274(0x14000)`, devolve o erro se houver e depois, para cada slot VFX válido, ordenado por id e pulando id repetido (`vfx-gp50.md` 5.1g):
1. confere cabeçalho e CRC do slot; aceita só os blocos 0–3 e 5–8 (os blocos 4 e 9 são tabelas de IR/Tone Clone no app, e o último bloco é copiado cru por `FUN_00005328`);
2. confere `tamanho do código ≤ capacidade da janela` (tabela `0x200016F8`), dados = 0 e `init`/`process` dentro de `[janela, janela + código)`;
3. aloca com `FUN_00004634` um vetor `[contagem + nVFX + 1][fábrica…][VFX…][ausente]` e troca `[cópia do cabeçalho + 0x14 + 4*bloco]` (o vetor antigo fica perdido no heap, ≈ 0,5 KB no total, dentro dos ≈ 3,5 KB livres).

Depois disso, `FUN_000053a4`/`+0x185` seguem iguais (contam blocos, não módulos).

**Módulo "ausente" do DSP:** um cabeçalho de 0x18 bytes no código novo: código com offset 0 e tamanho 0, dados 0, `init` = `process` = endereço de um `bx lr` do próprio patch | 1. `FUN_00005328` zera a janela, copia 0 bytes e grava o ponteiro; `init`/`process` retornam sem mexer no buffer, que é processado no lugar (5.3), então o sinal passa. Isso vale para qualquer bloco que use `FUN_00005328` pelo caminho normal.

**App: lê a resposta sem desvio no receptor.** O envio síncrono é `FUN_00015480(tipo, quadro, tamanho, espera=1)` seguido de `FUN_000467a2` (envia o próximo da fila e roda `FUN_00046bcc`, que chama o receptor até `gp-0x7154` = 0). Para um comando desconhecido (`0x3000`), o receptor só chama `FUN_0001573e` (limpa o pendente), e o quadro fica em `gp-0xD30`: `cmd` em `gp-0xD2C`, tamanho em `gp-0xD2A` e dados em `gp-0xD28`. Ninguém mais escreve esse buffer na mesma tarefa. **Cuidado:** um quadro espontâneo do DSP (ex.: `0x4001`) também pode limpar o pendente (`FUN_000468be`), então `vfx_boot` precisa conferir `cmd == 0x3000`, a subfunção e o número pedido, e **repetir a consulta** se não baterem (com um limite; ao esgotar, segue sem VFX).

**Comando `0x3000` (proposta).** Subfunção no 1º byte dos dados:

| Sub | Pedido (dados) | Resposta `0x3000` (dados) |
|---|---|---|
| `00` lista | `[00][n]` | `[00][status][total][n][slot][bloco][índice DSP u16][tam. registro u16][registro do app, formato 4.1]` (até 0x1F0 bytes; um registro com 8 parâmetros e textos usa ≈ 0x140) |
| `01` apagar slot | `[01][slot]` | `[01][status][slot]` |
| `02` gravar parte | `[02][slot][00 00][offset u32][dados ≤ 0x1F0]` | `[02][status][slot]` |
| `03` validar | `[03][slot]` | `[03][status][slot]`: confere CRC e janela e só então grava o byte "válido" (`FF` → `00`, sem apagar), para que a instalação seja atômica |

`status` ≠ 0 = recusado (slot fora da faixa, fora do slot, CRC, janela). O slot só é usado a partir do próximo boot do DSP, porque as listas são montadas uma vez (5.2). Gravação: `FUN_00007b30(disp, endereço)` apaga 4 KB e `FUN_00007b6c(disp, endereço, origem, tamanho)` programa respeitando a página; as duas rodam em RAM com interrupções desligadas, como no envio de IR. **Falta descobrir** de onde tirar o ponteiro `disp` (é o 1º campo dos descritores de região, ex.: o do `FUN_00007a68`, `ldrd r0, r1, [r5]`).

**Slots (proposta, a provar):** 8 slots de 64 KB em **DSP flash `0x80000`–`0xFFFFF`**, dentro da faixa sem referência (`0x6B3E8`–`0x113FFF`) e com folga dos dois lados. Cabeçalho: `'VFXS'`, tamanho, CRC-32, bloco, byte "válido", offsets do registro do app e do módulo DSP (formato 5.2, ligado para a janela do bloco). 64 KB cobre a maior janela (DLY, 0xC400) mais o registro.

**Lista de patches (proposta):**

| Onde | Bytes originais | Novo |
|---|---|---|
| DSP `0x65D6` (`sec_63` + `0x25D6`) | `FE F7 4D FE` (`bl 0x5274`) | `bl vfx_dsp_boot` |
| DSP `0x949C` (`sec_63` + `0x549C`) | `00 00 00 00` | `vfx_cmd | 1` |
| DSP `0xFD38`… (fim do `sec_63`) | — | código novo (`vfx_dsp_boot`, `vfx_cmd`, cabeçalho "ausente") |
| app `0x197A6` (arquivo `0x97A6`) | `84 C0` | `9F B9` (id ausente → último índice, 4.5) |
| app `0x46C6E` (arquivo `0x36C6E`) | `49 FF F1 12` | `jal vfx_boot` |
| app `0x16C6C0`… (4.6) | `FF…` | `vfx_boot` e tabelas |

Bytes originais conferidos nos arquivos `sec_62.bin`/`sec_63.bin` (xxd). O DSP precisa ser regravado (seção `0x63`), com o risco R2.

### 5.6 Gravação no DSP, formato do slot e limites (só análise)

**Dispositivo de flash do DSP:** é um descritor fixo em **RAM `0x20001EF4`**. Em `FUN_0000932c`, `0x933C` carrega `0x20001EF4` (literal em `0x93E0`) e chama `FUN_00007b56`, que grava `{0, 0x200, setor 0x1000, página 0x100}` e salta para a iniciação do controlador (`0x4C58`). Todas as regiões recebem esse ponteiro como 1º campo (`FUN_00006f94`; ex.: `FUN_00007a68` guarda `{disp, base}` em `0x20003778`). O handler VFX chama `FUN_00007b30(0x20001EF4, endereço)` e `FUN_00007b6c(0x20001EF4, endereço, origem, tamanho)`; a página de 0x100 vem de `disp+0xA`.

**Limite da seção `0x63`:** o próprio DSP fixa a biblioteca em `0x14000` (`mov.w r0, #0x14000` em `0x65D2`), então o firmware não pode passar de `0x13FFF`: **64 KB a partir de `0x4000`, ≈ 17 KB livres depois de `0xFD38`** (pelo arranjo da flash; que o atualizador aceite uma seção maior que a original não foi testado).

**O que o atualizador apaga:** o `.bin` não responde. Os "destinos" da tabela HTFW (`0x200000`, `0x240000`, `0x280000` para `0x63`/`0x67`/`0x66`) **não são endereços da flash do DSP** (lá ficam em `0x4000`, `0x14000` e `0x114000`), e o `0x67` (0x573E8 bytes) nem cabe nos 256 KB entre dois deles. O BEGIN do protocolo do GP-5 diz só "o carregador apaga a seção" e leva o tamanho. Para responder: ler o residente do DSP por J7 ou testar no pedal (as duas coisas exigem autorização). Até lá, **os slots devem ser tratados como perdidos numa atualização que inclua `0x67`** (os presets mantêm os ids, 4.5).

**Formato do slot = o contêiner v5 do spec, gravado como chegou** (`spec/06`): cabeçalho de 64 bytes (`VFX\0`, versão 5, tamanho, CRC32, alvo `gp50`, ABI, bloco, id, nome) e depois o registro do alvo. Sem cabeçalho próprio nem byte "válido": uma gravação interrompida falha no CRC e o slot é descartado, como o `spec/10` pede ("qualquer falha descarta só aquele slot"). Isso substitui o cabeçalho `'VFXS'` proposto na 5.5.

**Registro do alvo `gp50`, ABI 1 (proposta),** offsets relativos ao início do registro e todos conferidos contra o tamanho do contêiner:

| Offset | Campo |
|---|---|
| `+0x00` | `u8` bloco do firmware (0 NR, 1 PRE, 2 DST, 3 AMP, 5 EQ, 6 MOD, 7 DLY, 8 RVB) e 3 bytes 0 |
| `+0x04`/`+0x08` | offset/tamanho do **registro do app** (formato 4.1; ≤ 0x1E0, para caber numa resposta do link) |
| `+0x0C`/`+0x10` | offset/tamanho do **módulo do DSP** (formato 5.2, ligado para a janela do bloco, dados 0) |
| `+0x14`/`+0x18` | offset/tamanho da **descrição do `0x1001`** já pronta (formato `spec/08`), que a ferramenta monta a partir do manifesto |

**Blocos:** o spec numera gate 0, pre 1, wah 2, drive 3, amp 4, eq 5, mod 6, delay 7, reverb 8; o GP-50 numera NR 0, PRE 1, DST 2, AMP 3, CAB 4, EQ 5, MOD 6, DLY 7, RVB 8, Tone Clone 9. O *target* mapeia gate→0, pre→1, drive→2, amp→3, eq→5, mod→6, delay→7, reverb→8. **Wah não é aceito** (não há bloco), nem CAB e Tone Clone. Um reverb VFX usa `rec[9] = FF` (código próprio, sem o motor do bloco 10).

**Validação (no boot do DSP e no subcomando "validar"), na ordem do `spec/10`:**
1. magia e versão;
2. tamanhos (cabeçalho ≥ 64, total ≤ slot e múltiplo de 4);
3. alvo e ABI;
4. bloco aceito e igual ao do registro;
5. CRC32;
6. id do registro do app (`rec+0`) igual ao do cabeçalho;
7. módulo: código dentro do contêiner, `tamanho ≤ janela`, dados 0, `init`/`process` ímpares e dentro de `[janela, janela + código)`;
8. id repetido no bloco: vence o de fábrica ou o slot anterior.

**Lugar do CRC (o `spec/10` deixa a escolha ao firmware desde 2026-12-04, a pedido do dono):** conferir sobre uma cópia não é possível no boot, porque o DSP não tem RAM para copiar o módulo (até 0xC400 bytes contra ≈ 3,5 KB de heap). O CRC é calculado na flash, lida por XIP, e o código é copiado depois, a cada seleção, por `FUN_00005328` a partir da mesma flash. Uma conferência depois da cópia exigiria patch nesse caminho; fica como opção.

**Subcomandos do `0x3000` revistos:** `00` lista, como na 5.5; `01` apaga **um setor** de 4 KB (`[01][slot][setor]`), para que cada pedido seja curto e o app não estoure o tempo de espera; `02` grava uma parte; `03` valida (devolve o status do `spec/08`: 0, 2, 3, 4, 5, 6, 8); `04` lê uma parte (`[04][slot][00 00][offset u32][tam u16]`), usada para o `0x1001` (descrição) e o `0x1003` (cabeçalho de 64 bytes de cada slot). Os status usam os códigos do `spec/08`. **Cache:** o DSP lê a flash por XIP; depois de gravar, a validação pode ver dados velhos se houver cache de leitura. Não verificado; as listas só são montadas no boot seguinte de qualquer forma.

### 5.7 Patch do DSP: código e emulação (2026-12-04; emulado, nunca rodado no pedal)

**Arquivos:**
- `patch/dsp/vfx_dsp.c` e `vfx_dsp.ld`: C para Cortex-M4F, ligado em `0xFD38`, **1.557 bytes**, sem variáveis em RAM (o *linker* recusa `.data`/`.bss`);
- `tools/patch_dsp63.py`: confere tamanho e bytes originais, anexa o código e grava os dois ganchos;
- `tools/make_vfx_gp50.py`: contêiner v5 de teste, alvo `gp50`, ABI 1, com um módulo-stub que marca o buffer;
- `tools/emu_dsp_vfx.py`: teste em Unicorn, com `work/.venv`.

Compilação: `arm-none-eabi-gcc -mcpu=cortex-m4 -mthumb -mfloat-abi=hard -mfpu=fpv4-sp-d16 -Os -ffreestanding -nostdlib -ffunction-sections -T vfx_dsp.ld -Wl,--gc-sections -Wl,-e,vfx_dsp_boot -Wl,--undefined=vfx_cmd`. Saída: `work/patched/sec_63_vfx.bin` (0xC350 bytes), com `bl 0xFD38` em `0x65D6` e `0x0000FF4D` em `0x949C`.

**Estado sem RAM própria:** `build_lists` aloca uma cópia **maior** do cabeçalho da biblioteca (cabeçalho + `state_t`: até 8 entradas `{id, slot, bloco, índice, módulo*, registro do app*}`), monta todos os vetores novos e, por último, troca a global `0x20001750` numa só escrita. O handler acha o estado logo depois do cabeçalho (`+0x14 + 4*nblocos`), pela marca `'VFXL'`. Se `malloc` falhar antes da troca, ficam as listas de fábrica.

**O que a emulação roda de verdade:**
- código do firmware original: `FUN_000065d0` com a chamada já desviada, `FUN_00005274`, `FUN_00005328` (seleção e cópia para a janela) e o despachante `FUN_00006448` (CRC-8 e tabela do grupo 3, a partir de um quadro completo);
- código do patch: tudo.

São simulados em Python: `malloc` (alocador linear sobre o heap `0x20003AE8`–`0x20004AE8`), apagar e gravar a flash (gravar só limpa bits, como NOR) e o envio da resposta (`FUN_00008D10`). A RAM inicial vem de `work/gp50-v1.1.0/dsp_ram/`.

**Resultado: 38 de 38 verificações passam:**
- contagens de todos os blocos (fábrica + VFX + "ausente" em 0, 1, 2, 3, 5, 6, 7, 8; CAB, bloco 9 e bloco 10 intactos);
- slot com id repetido descartado (vence o anterior), CRC errado e outro alvo recusados, e ordenação por id;
- `process` do VFX roda a partir da janela do MOD (`0x1000A000`), o "ausente" deixa o buffer intacto, e o índice de fábrica continua escolhendo o mesmo módulo;
- lista pelo link, com índices 11/12 no MOD e 10 no DLY;
- instalação por partes no slot 6 (apagar setor, gravar 0x1C0 por vez, validar = 0, ler o cabeçalho de volta), gravação fora do slot recusada (2), módulo maior que a janela recusado (2);
- novo boot com o slot instalado (reverb 10 + 1 + 1), e boot sem nenhum slot ("ausente" só);
- uso do heap: 0x4B0 bytes contando a biblioteca de fábrica.

**Não coberto pela emulação:** interrupções e o laço de áudio, tempo de CRC32 no boot (≈ 50 KB por slot, sem tabela), cache de XIP depois de gravar, o comportamento real das rotinas de flash em RAM, e o tempo de espera do app por resposta durante um apagamento de 4 KB.

~~**Pendência para o app (de 5.6, ponto 8):** o DSP não conhece os ids de fábrica…~~ **Resolvido no DSP:** os 93 ids de fábrica ficam todos abaixo de `0x10000000` (o maior é `0x0F000000`, conferido em `sec_65.bin`). O DSP recusa (status 8) ids abaixo disso e de `0xFFFFFF00` para cima, que é a faixa reservada ao app (o registro "ausente" usa `0xFFFFFFFE`). Assim nenhum VFX pode repetir um id de fábrica. Isso é um limite do alvo, que o *target* `gp50` declara. Depois da mudança, o teste do DSP tem **40 de 40** verificações.

**Gravação a partir de código em flash (lição do GP-150, "An emulator that stubs the flash driver…"):** `vfx_cmd` roda da flash do DSP (XIP) e chama as rotinas de apagar e gravar. As rotinas propriamente ditas rodam em RAM com interrupções desligadas, e é exatamente assim que o handler de fábrica do envio de IR (`0x2000`) grava, também rodando da flash. Isso reduz o risco, mas **não o elimina**: a primeira gravação no pedal deve ser tratada como não testada, com o dono presente e um meio de ler de volta.

### 4.8 Patch do app: listas VFX no boot (2026-12-04; simulado, nunca rodado no pedal)

**`gp` do app = `0x20011658`** (`sethi $gp,#0x20011; ori $gp,$gp,#0x658` em `0x1D24`). Com isso as globais têm endereço fixo: cópia do cabeçalho da biblioteca `0x20004D94` (`gp-0xC8C4`), contagens `0x2000E05C` (`gp-0x35FC`), quadro recebido do DSP `0x20010928` (`gp-0xD30`).

**Arquivos:**
- `patch/app/vfx_app.c` e `vfx_app.ld`: C para NDS32, ligado em CPU `0x16C6C0` (fim da seção), **832 bytes**, sem variáveis em RAM;
- `patch/app/build.sh` e `tools/patch_app62.py`: compilação e aplicação, conferindo tamanho e bytes originais;
- `patch/app/test/` e `tools/sim_app_vfx.sh`: teste no simulador GNU da toolchain Andes (`nds32le-elf-run`).

Saída: `work/patched/sec_62_vfx.bin` (0x15CA00 bytes), com `jal 0x16c6c0` em `0x46C6E` e `9F B9` em `0x197A6`.

**Compilação:** `-std=gnu99 -Os -mcmodel=large -mno-fp-as-gp`, ligado com **`--no-relax`**. Sem isso, o *linker* troca chamadas por `ifcall9` (IFC) e acessos a dados por `addi.gp` relativo ao `_SDA_BASE_` dele, mas o código roda com o `gp` do firmware. O `build.sh` recusa qualquer `ex9`, `ifcall` ou `.gp` na saída. As 62 instruções diferentes que o código usa aparecem todas na desmontagem do firmware.

**O que `vfx_boot` faz:**
1. pergunta a lista ao DSP (`0x3000`, sub 0, uma entrada por consulta). Antes de cada envio zera o `cmd` recebido, para nunca aceitar um quadro velho. Depois da espera confere `cmd`, tamanho, subfunção e número, e repete até 4 vezes;
2. copia cada registro para RAM (`malloc` do app), conferindo 1–8 parâmetros, tamanho e `rec[9] = FF`, e aceita só os blocos 0, 1, 2, 3, 5, 6, 7 e 8;
3. monta todas as tabelas novas (fábrica + VFX + "ausente") e confere que o índice de cada VFX é o que o DSP deu (`contagem de fábrica + posição`);
4. só então troca, bloco a bloco, primeiro a tabela (que contém a antiga) e depois a contagem que o getter confere;
5. segue para `FUN_00044e92`.

Qualquer recusa (DSP sem o patch, status ≠ 0, índice divergente, `malloc` falhando) deixa as listas de fábrica.

**Simulação:** o simulador roda o **código do próprio firmware** a partir da imagem com o patch:
- `FUN_000196d8` (carga da biblioteca), o getter `FUN_0001966a`, `FUN_00019746`;
- `FUN_00019782` com o patch de `0x197A6`, e o tradutor da carga de preset `FUN_000439dc`;
- `vfx_boot`/`vfx_build`.

Quatro pontos da imagem viram `j` para stubs em `0x600000`: `malloc`, envio do link, espera do link e carga do preset inicial. Um DSP falso responde como o patch do DSP e manda um `0x4001` intrometido.

**Resultado: 32 de 32 verificações passam:**
- contagens de todos os blocos;
- registros nos índices do DSP, "ausente" no fim de cada bloco e fábrica intacta;
- id VFX → índice certo e id de fábrica → mesmo índice de antes;
- id desconhecido → "ausente" (MOD 13, DLY 11; sem VFX, MOD 11);
- repetição depois do quadro intrometido (4 envios para 3 entradas);
- recusas: status 1, índice divergente, `rec[9] ≠ FF`, bloco CAB e `malloc` falhando no meio.

**Não coberto:** outras tarefas e a tela (como a lista e o nome do "ausente" aparecem), o link real e o tempo, `FUN_00046c52` (restauração de fábrica; usa as listas já montadas). **Dependência:** com o app patchado e o DSP original, o DSP não responde ao `0x3000`. O app então repete o envio pelo mecanismo de tempo-limite dele (`FUN_000469be`, `FUN_0004699c`; acima de 10 tentativas chama `FUN_00047a86`, efeito não decifrado). **As duas seções precisam ser gravadas juntas.**

### 4.9 Patch do app: transporte `spec/08` no USB (2026-12-04; simulado, nunca rodado no pedal)

**Mais dois ganchos** (bytes originais conferidos por `tools/patch_app62.py`):
- **`0x4C0A6`: `jal 0x16520` (`49 FE 52 3D`) → `jal vfx_usb_in`.** Mesmos argumentos (destino `gp-0xB8`, buffer USB `*(gp-0x150)`, tamanho `*(gp-0x14C)`). Uma transferência que começa com o evento `CIN 4, F0 7F`, ou que continua um quadro VFX já aberto, é tratada pelo patch e devolve 0; com 0, `FUN_000438f0` não faz nada. **Todo o resto vai para o `FUN_00016520` original**, então o protocolo Valeton e o MIDI comum não mudam. Isso contorna o limite de 0x40 bytes do montador original: um quadro VFX tem até ≈ 250 bytes e chega em várias transferências USB.
- **`0x46B76`: `jal 0x1573e` (`49 FE 75 E4`) → `jal vfx_rx_hook`.** É o fim comum do receptor do link para quadros que nenhum tratador pegou (e para `0x6000`, `0x5002`, `0x7004`, `0x7005`). Se o comando é `0x3000`, copia a resposta para o estado do patch e conta; em qualquer caso chama `FUN_0001573e`.

**Estado em RAM:** `vfx_build` agora começa trocando a cópia do cabeçalho da biblioteca por uma cópia maior (os mesmos 0x3C bytes, seguidos do estado do patch, com a marca `'AXFV'`), numa escrita. Isso vale mesmo quando a lista é recusada, para que o protocolo funcione e possa instalar efeitos mesmo sem nenhum VFX válido.

**Pedidos ao DSP fora da tarefa do DSP:** o envio de IR de fábrica (`FUN_00019a4e`, chamado pela tarefa principal) **só enfileira** quadros (`FUN_0004650e` → `FUN_00015480`) e não espera. Quem envia e recebe é a tarefa do DSP (`FUN_00027af0` → `FUN_00046a0a`). A fila tem 12 entradas (`gp-0x8998` escrita, `gp-0x8996` leitura) e `FUN_00015480` **não confere se está cheia**. O patch segue a mesma regra: `dsp_txn` espera vaga na fila, enfileira um pedido com espera = 1 e aguarda (com `FUN_0005cb88(1)`) a resposta que o gancho captura, com tempo-limite. Nunca chama a espera síncrona da tarefa do DSP.

**Comandos (`spec/08`):**
- `0x1003`: protocolo 1, ABI 1, alvo `gp50`, 8 slots de 0x10000. Cada slot é lido pelo DSP (sub 4, 64 bytes): todo `FF` = vazio; `VFX\0` = id, bloco e nome do cabeçalho; outro conteúdo = ocupado com id 0.
- `0x1000`: a mensagem inteira fica em RAM, porque o PC manda os pacotes seguidos, a cada 2 ms, sem controle por pacote (`tools/upload.py`). Ao completar, o patch manda o ACK, depois apaga os setores do slot e grava em partes de 0x1C0 pelo DSP, valida (sub 3) e responde `status, slot`. Status: 1 slot fora de 1–8; 2 maior que o slot ou sem memória; 7 falha ou tempo-limite do DSP; os demais vêm da validação do DSP.
- `0x1001`: conta as entradas do bloco **sem o "ausente"**. Para um VFX (flag 1), lê pelo DSP o cabeçalho do contêiner e o do registro e depois a descrição pronta do registro (`+0x14`/`+0x18`). Se não conseguir, converte do registro 4.1. Para os de fábrica, converte do registro 4.1: nome, categoria, mín./máx./passo/padrão, posição, unidade 0, sem flags, sem sincronia, sem sufixo, sem opções. O wah (bloco 2 do spec) tem contagem 0.
- Respostas ao PC: mensagem com `P = 3`, em quadros de **16 bytes de dados** (43 bytes MIDI, que cabem nos 0x40 bytes de uma transferência USB de `FUN_000431ba`), enviados por `FUN_000432a2(quadro, tam, 0)`. O spec permite pacotes menores que 119 bytes.
- Quadros com `chk` errado ou fora de ordem são ignorados, sem ACK. O ACK do PC às respostas (TOTAL = 0) é ignorado. `0x1002` (reinício, opcional) não foi implementado.

**Simulação** (`tools/sim_app_vfx.sh`): agora com mais três funções desviadas para stubs (`free`, `FUN_0005cb88` e o envio USB `FUN_000432a2`), um PC falso que monta transferências USB-MIDI de 16 eventos e um DSP falso com flash de slots. O gancho do receptor real roda como o receptor faria. **54 de 54 verificações passam**:
- as 32 anteriores;
- ACK com o SEQ do PC;
- `0x1003` (slot ocupado e vazio);
- `0x1001`: fábrica (contagem 13 no MOD, com 2 VFX e sem o "ausente"), VFX com a descrição lida do slot, VFX com slot ilegível (descrição do registro), passou do fim, wah;
- `0x1000`: grava no slot 3, que fica idêntico ao contêiner (1 apagamento, 1 gravação, 1 validação); slot 9 recusado (1); contêiner danificado (4, pela validação do DSP);
- `chk` errado sem ACK, todo quadro ao PC cabe numa transferência e tem `chk` válido;
- um quadro SysEx Valeton passa pelo `FUN_00016520` original e sai igual.

Código do app: **4.152 bytes**. As 90 instruções diferentes aparecem todas no firmware.

**Não coberto, e riscos:**
- a concorrência real entre a tarefa principal e a do DSP, que no simulador responde dentro do `delay`;
- o tempo: uma gravação de ≈ 50 KB pede ≈ 13 apagamentos e ≈ 115 partes pelo link, e **pode passar dos 5 s** que `tools/upload.py` espera pela resposta (não medido);
- a memória livre do heap do app para a mensagem inteira (o heap tem ≈ 180 KB, de `0x2001F3B0` a `0x2004C000`; o livre em execução é desconhecido);
- a pilha da tarefa principal (o patch usa pouca, porque os buffers ficam no estado);
- o comportamento do driver USB com 16 eventos por transferência.

## 5b. Protocolo com o PC/Suite (`ProtocolAnalysis.c`, Ghidra, só análise)

**Dois enlaces, mesmo despachante.** A tarefa principal (`FUN_0004beae`) recebe:
- mensagem **`0xF01`** (USB MIDI): `FUN_00016520` junta os pacotes USB-MIDI num quadro SysEx de até 0x40 bytes e chama **`FUN_000438f0`** (enlace 0, só ativo com a flag `gp-0xB900`);
- mensagem **`0x1001`** (quadro com 2 bytes antes do `F0`, como no BLE MIDI; **BLE não confirmado**): **`FUN_00043724`** (enlace 1); se o quadro não é SysEx do protocolo, vai para o MIDI comum (`FUN_000165e2`).
Lição do GP-150 confirmada: há mais de um enlace; o patch VFX deve entrar no enlace USB (`FUN_000438f0`).

**Quadro (pacote):** `F0`, depois cada byte em dois nibbles (alto primeiro) (`FUN_0004089c`), `F7`. Decodificado: `[crc][total de pacotes][índice][tamanho][dados…]`, CRC-8 (`FUN_0001540a`) sobre `[total..dados]`. Os pacotes de uma mensagem são juntados num buffer do heap de **no máximo 0x2000 bytes** (`FUN_00043876`/`FUN_000438a6`); quando o último chega, a mensagem vai para **`FUN_00043374(msg, tamanho, enlace)`**. Resposta de status `FUN_000408e8(enlace, código)`: payload `01 00 03 14 08 código` (`0x14` = ACK, como no GP-5). Envio: `FUN_0004085c` (nibbles) → `FUN_000432a2` → `FUN_000431ba` (enlace 0, pacotes ≤ 0x40) ou `FUN_000431e8` (enlace 1).

**Despacho por `msg[0], msg[1]`** (`FUN_00043374`):
- **`12 xx` = consulta** → `FUN_000429b4(i)` → tabela **`0x140BB0`**: `30`→0 (estado; é a consulta que respondeu `11 30 01 00` no pedal), `40`→1, `10`→2, `41`→3, `45`→4, `20`→5, `50`→6, `24`→7, `1A`→8, `1C`→10, `32`→11; tratados à parte: `25`, `43`, `4F`.
- **`11 xx` = escrita** → `FUN_000429a0(i, dados)` → tabela **`0x140BE0`** (22 entradas): `11`→0, `44`→1, `47`→2, `48`→3, `49`→4, `4A`→5, `42`→6, `3F`→7, `4B`→8, `31`→9, `1F`→10, `43`→11, `4F`→12, `4C`→13, `4D`→14, `15`/`51`/`52`/`53`/`40`→15–19, `5A`→20, `33`→21. **As entradas 15–19 apontam para `FUN_0004215c` ("Invalid Upper Command")**: esses cinco comandos não existem no GP-50. Tratados à parte: `13`, `21`, `22`, `23`, `25`, `26`, `27`, `46` (`FUN_00042fd8`) e **`6F`**.
- **`11 6F`**: responde ACK, desliga um pino de controle, espera 100 ms e chama `FUN_00049ff6`, que desliga periféricos e **salta para o endereço 0** (o carregador de fábrica). Pode ser o "entrar em atualização" do GP-5 ou só reiniciar; **não testar** (ver `LESSONS.md`, "Record where every claim about the flasher came from").
- Notificações do pedal para o PC: 57 rotinas na tabela `0x140AF0`, chamadas por `FUN_00043182(i, …)` (quadros `12 42`, `12 43`, `12 4D`…).
- Leitores de preset pelo protocolo: `FUN_00041edc` e `FUN_00042a26` (via `FUN_0004972e`, seção 4.4).

**Onde entram os comandos VFX (`spec/08`):** os quadros VFX são `F0 7F chk …`; nos do Valeton o byte depois de `F0` é sempre um nibble (`00`–`0F`). **Os dois se separam pelo segundo byte**, então o gancho natural é a entrada de `FUN_000438f0` (enlace USB): se `buf[1] == 0x7F`, desviar para o tratador VFX e não passar ao decodificador do Valeton. Pendências: (a) `FUN_00016520` limita o quadro montado a **0x40 bytes**, e um pacote VFX tem até 119 bytes de dados em nibbles (cerca de 250 bytes): o gancho tem de vir **antes** desse limite ou o *target* declara pacotes menores; (b) a resposta VFX precisa do caminho de envio USB (`FUN_000431ba`, pacotes de até 0x40 bytes); (c) **o tamanho da mensagem VFX** (container inteiro) não cabe no buffer de 0x2000 do Valeton: o tratador VFX precisa do próprio buffer ou de gravação por partes. Nenhum comando do Valeton precisa ser removido.

## 6. O que não foi encontrado

- Nenhuma instrução `sethi` carrega `0x190` (`0x190000`). Há `sethi #0x1a0/0x1b0/0x1d0` perto de `0x9692`, `0x39224` e `0x3981E`, não examinados. O acesso à seção `0x65` provavelmente passa por um endereço base calculado ou por uma API de flash.
- ~~Leitores da tabela de efeitos~~ **Resolvido na seção 4.2** (getter único `FUN_0001966a`). Ainda falta provar que nenhum outro código lê a seção `0x65` por outro caminho (ex.: carga de preset lendo `0x190000` direto, protocolo com o Suite).
- ~~Ponto de boot~~ **Encontrado:** `FUN_000196d8(0x1a0000)` em `0x4C02A` (seção 4.2). Falta confirmar a ordem em relação à carga do primeiro preset.
- Taxa de áudio: não medida.
- Protocolo SysEx do app original com o Suite: não mapeado (ver `ProtocolAnalysis.c`).
- Memória livre no DSP e no app: não medida.

## 7. Próximos passos da Fase 2

1. ~~Localizar as referências à biblioteca~~ Feito (4.2). ~~Como o preset referencia o efeito~~ Feito (4.3). ~~Como o efeito chega ao DSP~~ Feito em parte (5): o DSP usa o **índice**.
2. ~~Achar o carregador de módulos no DSP~~ Feito (5.2, 5.3). Restos: `r3`/7º argumento de `process`, uso de `0x29000000`, mapa dos slots de IR/Tone Clone, se o *updater* residente apaga a região inteira de `0x67`.
3. ~~Confirmar que nenhum outro código lê `0x190000`/`0x1A0000`~~ Feito (4.4), com correções: a leitura de fábrica vai até `0x1A8FFF`; `0x1B0000` e `0x1B8000` estão em uso.
4. ~~Mapear o protocolo USB com o Suite~~ Feito em parte (5b). Falta: o significado de cada `11 xx`/`12 xx` (só índices e handlers), o que `11 6F` faz no carregador, confirmar que o enlace 1 é BLE, e onde `FUN_00016520` limita a 0x40 bytes (impacto no tamanho de pacote VFX).
5. Descobrir o significado do byte `+4` do registro e dos tamanhos `0x3DF4`/`0x3C0C` do cabeçalho.
6. Medir a taxa de áudio (constantes indicam 44,1 kHz) e a RAM livre do app.
7. ~~Ponto de patch do app para efeito ausente~~ Desenhado (4.5); espaço de código do app medido (4.6). ~~Ordem GUI × gancho~~ (4.7), ~~heap do DSP~~ (5.4), ~~onde ficam os slots~~ (S2, `vfx-gp50.md` 5.1g). ~~Desvio no receptor~~ (desnecessário), ~~tabela de comandos do DSP~~ (grupo 3, `0x949C`), ~~chamada `FUN_00005274`~~ (`0x65D6`): seção 5.5. ~~Ponteiro do dispositivo de flash~~ (`0x20001EF4`), ~~formato do slot~~ (contêiner v5, registro `gp50` ABI 1), ~~limite de `0x63`~~ (64 KB pelo arranjo): seção 5.6. ~~Código do patch do DSP~~ escrito e emulado (5.7). ~~`vfx_boot` e os patches `0x197A6`/`0x46C6E`~~ escritos e simulados (4.8). ~~Entrada `F0 7F` com `0x1000`/`0x1001`/`0x1003`~~ escrita e simulada (4.9). Falta: o *target* `gp50` do spec (perfil: porta `GP-50 MIDI`, `container.max_bytes` 0x10000, ids ≥ `0x10000000`, blocos aceitos); o tempo de uma gravação contra o tempo-limite da ferramenta; o que o atualizador apaga em `0x67` (só com J7 ou pedal); ~~refazer o HTFW~~ feito: `tools/build_htfw_gp50.py` (LZO1X-1, recompressão do original byte a byte igual) e imagens em `work/release/` (2026-12-04); gravador `tools/gp50tool.py` (não usado no pedal).
