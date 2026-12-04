# VFX no Valeton GP-50 V1.1.0: necessidade, mapeamento e forma de trabalho

Status: **rascunho inicial** (2026-12-03). Nada foi gravado no pedal. Tudo o que está marcado "verificado" foi feito só em análise do `.bin` no computador.

## 1. Necessidade

Adicionar suporte **VFX** (efeitos programáveis instalados sem regravar o firmware) ao firmware do GP-50:

- Entrada: `GP50/Valeton GP-50 V1.1.0.bin` (1.425.393 bytes, SHA-256 `0e14f2b0293be233db3da8dc3573bf9135dddc575992055570842433dadae836`).
- Saída: um firmware modificado, equivalente ao que já existe para GP-150/GP-180 (`GP-150_V1.1.1_vfx_v0.1.0-alpha1.bin`), mais um *target* `gp50` para o `vfx-guitar-plugin-spec`.
- Critério de pronto (conforme `spec/10-firmware.md` e `spec/07-conformance.md`):
  1. o firmware carrega containers `.vfx` v5 de slots de armazenamento no boot;
  2. os comandos SysEx `0x1000`–`0x1003` funcionam com `tools/upload.py`;
  3. um efeito de exemplo compilado para o target soa igual ao mesmo código rodando no computador (`tools/vfxhost.py`);
  4. um preset que cita um efeito ausente não trava o pedal (passa o sinal).

Fora do escopo inicial: assinatura de arquivos, editor gráfico, efeitos em blocos que o GP-50 não tenha.

## 2. Material disponível

| Item | Onde | Uso |
|---|---|---|
| Spec VFX | `../../GP-150_V1.1.1/vfx-guitar-plugin-spec/` (`AGENT.md`, `LESSONS.md`, `spec/01..10`) | contrato; **ler `LESSONS.md` antes de qualquer coisa** |
| Implementação de referência em firmware fechado | `../../GP-150_V1.1.1/{hostfx,vfx-firmware,gp150-htfw}` | como o patch foi feito no GP-150/GP-180 |
| Ferramentas GP-5 (`htfw.py`, `gp5tool.py`, `gp5_link.py`) | `../OpenGP5/tools/` | container HTFW, protocolo de flash, SWD/J7 |
| Firmware alternativo do GP-5, compilado do código-fonte, com toolchains, emulação e sondas (seção 2.1) | `../frost-gp5/` | ferramental principal do projeto |
| Plataforma OpenGP5 | `../OpenGP5/` | headers de hardware (NDS32, DSP M4F), mapa de flash, `htfw.py`, `gp5tool.py` |
| Firmwares GP-5 originais | `../GP-5 Firmware V1.0.3.bin`, `V1.0.6.bin` | comparação direta com o GP-50 |
| Logs de recuperação GP-5 | `../Recovery/`, `../j7-hardware-report-v2.md` | riscos conhecidos do updater do DSP |
| Pedal GP-50 | `<pedal-host>`, `~/work/` | teste em dispositivo (ver seção 6) |

Estado da máquina remota (consultado só em leitura em 2026-12-03): Ubuntu Server, `lsusb` mostra `84ef:018a Valeton GP-50`, `aseqdump -l` mostra a porta `24:0 GP-50 MIDI 1`. Só há `python3`; **não há** `zig`, `openocd` nem toolchain ARM. Em `~/work/` existe apenas `frost-gp5`.

## 2.1 Ferramental que o `frost-gp5` já oferece

`../frost-gp5/` (e a cópia em `~/work/frost-gp5` na máquina remota) é um firmware **alternativo para o GP-5 compilado a partir do código-fonte**, sobre a plataforma OpenGP5 fixada em `dependencies.lock.json`. Ele não faz patch no binário original: monta uma árvore (`tools/prepare_gp5.py --stage`), compila o DSP e o controlador e empacota um HTFW (`tools/build_gp5.sh`). Isso muda o plano, porque já existe quase tudo que a Fase 3 e a Fase 4 pediam.

| Necessidade do VFX | O que o frost-gp5 já tem |
|---|---|
| Compilador do efeito no DSP | Arm GNU 14.2.Rel1 (Cortex-M4F), baixado e verificado por SHA-256 (`fetch_pinned_toolchains.py`, `setup_toolchains.sh`) |
| Compilador do controlador | Andes NDS32 v3s (executável Linux 32 bits, precisa de `libc6-i386`) |
| Biblioteca de efeitos e cadeia | `engine/` (`chain.c`, `effect.c`, `bundle_library.c`, `preset.c`), `effects/` (66 efeitos e amps) |
| Link DSP ↔ controlador | `firmware/protocol/*_wire.h`, `firmware/dsp/link_tx/rx`, `ir_link.h` |
| Presets, bancos, armazenamento | `preset_store.h`, `preset_bank.h`, `frost_store.py`, `factory_store.h` |
| Instalação | `web/flasher/` (WebMIDI, `gp5flash.js`), mais `gp5tool.py` do OpenGP5 |
| Testes em computador | `tests/*_host.c` (cerca de 160 arquivos), `cmake`, `unittest`, `check_repository.py` |
| Emulação ARM | `emulate_gp5_startup.py` e `emulate_gp5_service.py` (Unicorn), com a ressalva dos próprios autores: não é um modelo do pedal, MMIO é RAM zerada |
| Sondas somente leitura no pedal | `probe_gp5_startup.py`, `flash_hash.py` (hash da flash do DSP, nunca escreve), `*_meter.py` (carga, pilha, tempo, DSP usage) |
| Orçamento e custo | `library_cost.py`, `load_budget.h`, `check_budget.py` (OpenGP5), `dsp_usage.c` |
| Conferência de layout | `audit_gp5_layout.py` (compara ELF do DSP com o esperado, "layout gate, não teste de boot") |
| Documentação | `docs/Build effect.MD`, `Build Firmware.md`, `Midi Command.md` |

**O que o frost-gp5 não tem (verificado por busca):** nenhuma menção a GP-50, e nenhum tratamento de LZO. Ele foi todo escrito para o GP-5 (placa `GP-5_MB_V01_241115`, mapa de pinos, tela). O fato de o GP-50 ter as mesmas seções e destinos de flash do GP-5 (seção 3.2) sugere hardware parecido, mas **isso ainda não foi provado**: a placa, a tela, os pinos e o DSP do GP-50 podem diferir, e o Frost mexe direto no hardware.

## 3. O que já foi mapeado no `.bin` do GP-50 (verificado)

### 3.1 Container HTFW, com payload comprimido

O formato é o HTFW do GP-5 (`OpenGP5/tools/htfw.py`), com uma diferença importante:

| Campo | GP-5 V1.0.6 | GP-50 V1.1.0 |
|---|---|---|
| produto (`0x0C`) | `GP-5` | `GP-50` |
| versão (`0x1C`) | `56 01 00 06` | `56 01 01 00` |
| flag de compressão (`0x21`) | 0 | **1 (LZO)** |
| nº de seções (`0x22`) | 5 | 5 |
| base do payload | `0x88` | `0x88` |

Com compressão, o payload (a partir de `0x88`) é: `u32` tamanho descomprimido (`0x002307C4`) + **um único fluxo LZO1X**. O `htfw.py` atual recusa esse caso (`compressed images are unsupported`) e o `info` mostra CRCs "BAD" porque calcula sobre dados comprimidos.

**Verificado:** com um decodificador LZO1X escrito para isto, o fluxo expande para exatamente 2.295.748 bytes (= `0x2307C4`), consome o arquivo até o último byte, e os **5 CRCs por seção batem** (CRC-16/MODBUS, byte-trocado, calculado sobre o dado descomprimido; mesma conclusão do GP-150 V1.1.1).

CRC e tamanho de cada seção valem para o dado descomprimido, então o repack precisará **recomprimir** (ver risco R1).

### 3.2 Seções

| Idx | Tipo | Destino | Tamanho (descomp.) | Conteúdo (por analogia com GP-5) |
|---|---|---|---|---|
| 0 | `0x63` | `0x00200000` | 0xBD38 (48.440) | DSP firmware (Cortex-M4F; começa com `FF…` + `V110`) |
| 1 | `0x67` | `0x00240000` | 0x573E8 (357.352) | dados do DSP (modelos/tabelas) |
| 2 | `0x66` | `0x00280000` | 0x43FE4 (278.500) | modelos do DSP |
| 3 | `0x62` | `0x00000000` | 0x15C6C0 (1.427.136) | **app do processador de controle** |
| 4 | `0x65` | `0x00190000` | 0x2D000 (184.320) | presets de fábrica |

Comparação com GP-5 V1.0.6: mesmas 5 seções, mesmos tipos e **mesmos destinos**, só os tamanhos mudam (app: 1,24 MB no GP-5 contra 1,43 MB no GP-50). Isso indica plataforma de hardware quase idêntica.

### 3.3 App (seção `0x62`)

- Começa com `48 00 0E 92 48 00 0D 1C …`: tabela de vetores de saltos `0x48……`, o mesmo padrão que o loader do GP-5 exige (NDS32, BP1048). **Arquitetura NDS32, não ARM Thumb como no GP-150.** Isto é a diferença mais importante em relação ao trabalho já feito.
- Há strings de MIDI (`MidiCCTap`, `MidiCCBpmSet`, `MidiWinGlobalCallback.c`…), de USB/BLE (`GP-50 Audio`, `GP-50 MIDI`, `GP-50 BLE`), e nomes de blocos (`Delay`, `Chorus`, `ReverbStep`).

### 3.4 Ainda não verificado

Tudo que precisa de desmontagem ou de dispositivo: endereços de listas de efeitos, ponto de boot para carregar, memória livre, protocolo SysEx do GP-50, se o loader do GP-50 aceita imagem comprimida de volta, geometria de armazenamento de usuário.

## 4. Diferenças em relação ao que já funciona (GP-150) e riscos

| Tema | GP-150/GP-180 | GP-5 | GP-50 (hipótese a provar) |
|---|---|---|---|
| CPU de controle | ARM Thumb-2 + VFP | NDS32 (BP1048) + DSP Cortex-M4F separado | igual ao GP-5 |
| Onde roda o efeito | CPU única | DSP e CPU de controle com *audio link* | decidir (ver 5.2) |
| Taxa de áudio | 48 kHz | **44,1 kHz** | medir |
| Imagem `.bin` | HTFW (V1.1.1 também comprimida, esquema não identificado) | HTFW não comprimido | HTFW **LZO**, resolvido |
| Memória | grande | DSP: 19.712 B de variáveis + 122.880 B de buffers (orçamento do OpenGP5) | medir no firmware original |

Riscos principais (todos tratados como bloqueantes até haver mitigação):

- **R1 — Recompressão:** **resolvido (2026-12-04):** `lzo1x_1_compress` da liblzo2 recomprime o payload do original **byte a byte igual** ao arquivo da Valeton (`tools/build_htfw_gp50.py --selftest`). Texto original do risco: o bootloader pode esperar um fluxo LZO com propriedades específicas (tamanho de janela, fim de bloco). Mitigação: primeiro um *round-trip* (descomprimir, recomprimir sem mudar nada, comparar tamanho e comportamento do loader no Suite/`gp5tool`); alternativa: header com flag 0 (sem compressão) se o loader aceitar, o que o GP-5 faz.
- **R2 — Updater do DSP trava:** falha conhecida em pelo menos uma unidade GP-5 (erase da seção `0x63` sem resposta; ver `../j7-hardware-report-v2.md` e `OpenGP5/docs/platform/dsp-updater-fault.md`). **Só gravar com plano de recuperação (J7/SWD) comprovado.** Preferir gravar só a seção `0x62` quando o patch não tocar o DSP.
- **R3 — Loader de fábrica `0x0–0xFFFF` não é regravável por USB**, o que ajuda: o modo de atualização sobrevive a um app ruim.
- **R4 — Endereços do GP-150/GP-5 não valem aqui.** Reverificar bytes originais antes de qualquer patch (`AGENT.md`, regra 3).
- **R5 — Armazenamento do usuário:** no GP-5 a área `0x13F000–0x189FFF` é do firmware instalado e `0x171000+` guarda presets do usuário. Escolher slots VFX sem apagar presets (lição "Changing a storage geometry may erase the user's data").
- **R6 — Porta MIDI exclusiva** no Linux pode travar quem abre (lição do GP-150): abrir só com o app do Suite fechado.

## 5. Plano de trabalho

Segue a ordem de `AGENT.md` seção 3. Cada fase tem um artefato e um critério de saída.

### Fase 0 — Preparação e segurança
1. Ler `LESSONS.md` e registrar quais lições se aplicam ao GP-50 (primeiro item do relatório).
2. Backup: guardar o `.bin` original (hash SHA-256 no relatório) e **ler a flash do pedal** pela via que o `gp5_link.py flash-read` oferece, se o GP-50 responder igual. Confirmar o modo de atualização (qual combinação de botões) e se o Suite oficial consegue regravar o `.bin` original.
3. Decidir o plano de recuperação: SWD/J7 existe no GP-50? Mesma placa que o GP-5?

**Saída:** documento de recuperação testado (só leitura/gravação do original).

### Fase 0b — Prova de hardware comum com o GP-5 (somente leitura)
1. Copiar para a máquina remota as ferramentas necessárias e rodar contra o GP-50: `gp5tool.py status`, `flash_hash.py`/`probe_gp5_startup.py` (leitura), para ver se o GP-50 responde ao mesmo protocolo de atualização e de sondagem.
2. Comparar a placa do GP-50 com a do GP-5 (fotos, ID da flash JEDEC `85 60 15`, DSP, tela). Procurar J7/SWD.
3. Confirmar se o loader do GP-50 aceita HTFW **sem compressão** (flag 0), como o do GP-5. Só lendo o Suite/loader; teste real só com autorização.

**Saída:** tabela "GP-5 x GP-50": igual, diferente, desconhecido. Define a trilha.

### Fase 1 — Ferramenta de imagem
1. Estender/derivar o `htfw.py` do OpenGP5 (o mesmo que o frost-gp5 usa) para GP-50: `unpack` com LZO (decodificador já funcional em `tools/lzo1x_decode.py`). Na Trilha A, `pack` pode gravar com flag 0 (sem compressão) se a Fase 0b provar que o loader aceita; senão falta o compressor e o teste R1.
2. Testes: *round-trip* byte a byte do payload descomprimido; CRCs; `info` sem "BAD".

**Saída:** `tools/htfw_gp50.py` + testes; imagem repack idêntica em conteúdo ao original.

### Fase 2 — Análise do firmware (desmontagem NDS32)
1. Carregar a seção `0x62` no Ghidra/radare2 como NDS32 (base `0x00000000`, conferindo com os destinos do loader). Reaproveitar `OpenGP5/platform/nds32` como referência de registradores e *linker*.
2. Localizar e documentar, para cada requisito de `spec/10-firmware.md`:
   - listas de efeitos por bloco e **todos** os leitores (tela, carga de preset, protocolo MIDI/USB);
   - o ponto de boot após carregar a biblioteca e antes do primeiro preset;
   - armazenamento gravável pelo usuário legível nesse ponto;
   - memória por bloco, provada livre (emulador, depois *canary* no dispositivo);
   - como os presets referenciam efeitos (por identificador ou posição);
   - onde fica o processamento real: CPU de controle, DSP (seções `0x63/0x66/0x67`) ou ambos.
3. Medir a taxa de áudio.

**Saída:** `docs/specs/gp50-firmware-map.md` com endereços, evidência (análise/emulador/dispositivo) e o que não foi provado.

### Fase 3 — Target `gp50`
1. Perfil `target.json` (`spec/09`): `cpu` (Arm GNU do frost-gp5 ou Zig para o DSP; NDS32 só se o efeito for ao controlador), `audio.rate`, `blocks` e memória, `reserved`, `container.max_bytes`, `midi.port = "GP-50"`.
2. Adaptador, *runtime* e *packer* (`record(job)`).
3. Compilar os exemplos do spec e comparar o áudio emulado com `tools/vfxhost.py`.

**Saída:** pasta de target no repositório do spec; exemplos construídos.

### Fase 4 — Boot loader e comandos (só em emulador)
1. Patch do loader (`spec/10`, seção *Loading*): validar container (magic, versão, tamanhos, target, ABI, CRC sobre a cópia), ignorar identificador já existente, anexar às listas, trocar a lista em uma única escrita.
2. Comandos `0x1000`–`0x1003` com o framing SysEx do `spec/08`, testados contra `tools/transport.py`; implementados ao lado do protocolo próprio do GP-50 (mapear primeiro esse protocolo na Fase 2).
3. Testar containers inválidos, preset com efeito ausente, coerência de cache ao executar código copiado.

**Saída:** firmware patcheado passando em emulador, incluindo casos ruins.

### Fase 5 — Dispositivo (somente com autorização explícita do dono)
1. Somente leitura: `0x1003`, `0x1001`.
2. Uma escrita em um slot vazio escolhido pelo dono; depois reinício e conferência.
3. Rodar a lista de firmware de `spec/07` e registrar a prova por bloco no perfil (`device`, `emulator` ou `build`).

**Saída:** relatório separando o verificado em computador, em emulador, em dispositivo, e o não verificado.

### Fase 6 — Lições
Registrar em `LESSONS.md` (modelo da seção 6 do `AGENT.md`) cada hipótese errada, diferença emulador/dispositivo e achado novo (ex.: HTFW com LZO no GP-50). Sem endereços como regra geral, sem caminhos da máquina. Mostrar ao dono antes de qualquer publicação.

## 5.1 Estado do ambiente (2026-12-03)

- `../frost-work/` criado fora dos repositórios: plataforma OpenGP5 no commit fixado `ce8417c` e toolchains Arm GNU 14.2 e Andes NDS32 v3s, ambos com SHA-256 verificado (log em `../frost-work/setup.log`).
- Verificado: `nds32le-elf-objdump -D -b binary -m nds32` desmonta a seção `0x62` descomprimida do GP-50 com instruções NDS32 coerentes (`ret5 $lp`, `movi`, `addi10.sp`). Isso confirma que o app é NDS32.
- As seções extraídas ficam por enquanto no scratchpad da sessão; precisam ir para `work/gp50-v1.1.0/` (a gerar com `tools/lzo1x_decode.py`).
- Não rodado ainda: a linha de base de testes do frost-gp5 (`unittest`, `cmake`).

## 5.1b Resultado da Fase 0b, sonda 1 (2026-12-03, somente leitura)

Executada no GP-50 remoto com firmware original, sem instalar nada lá. Foi gerado o frame de `gp5tool.py status` (consulta de estado, payload `12 30`) com `gp5_proto.build_sysex` e enviado com `amidi` (`hw:2,0,0`, porta `GP-50 MIDI 1`), com timeout.

| | Bytes |
|---|---|
| enviado | `F0 05 09 00 01 00 00 00 02 01 02 03 00 F7` |
| recebido | `F0 0D 05 00 01 00 00 00 04 01 01 03 00 00 01 00 00 F7` |
| decodificado | classe 1, índice 0, comprimento 4, payload `11 30 01 00`, CRC-8 válido |

Conclusões:
- **O GP-50 responde ao mesmo framing SysEx (nibbles, CRC-8 poly 0x07) e à mesma consulta `12 30` → `11 30` do GP-5.** Pelas regras do `gp5tool`, `payload[3] = 0` significa firmware original em execução (não modo de atualização).
- Isto prova só o framing e uma consulta de estado. **Não prova** que os comandos de atualização (`11 60`, `11 61`, `11 6E`, `11 6F`) nem os de leitura de flash funcionem igual. O significado dos bytes `01 00` do payload é desconhecido.
- Cuidado: o `gp5tool` seleciona a porta pelo nome contendo `GP-5`, e `GP-50 MIDI 1` também contém. **Ele aceitaria o GP-50 sem avisar**; qualquer `flash` precisa de verificação adicional de modelo antes de ser usado.

**Sonda 2 (mesmo dia): comandos do firmware aberto.** Foram enviados `7E 00` (versão do DSP) e `7E 05` (leitura de 16 bytes da flash em `0x10000`), comandos do `platform/nds32/proto.c` que o `gp5_link.py` documenta como somente leitura. **Nenhum teve resposta em 3 s.** O pedal continuou respondendo à consulta `12 30` logo depois (mesma resposta `11 30 01 00`). Conclusão: o firmware original do GP-50 ignora esses comandos, como o do GP-5 deveria; eles só existem em firmware modificado. **Não é possível fazer backup da flash por esta via com o firmware original.**

Consequência para o plano: o backup da Fase 0 precisa vir de outro caminho (SWD/J7, ou instalar antes um firmware com a ponte de leitura, o que já é gravar). Até haver um, a "volta" garantida é o `.bin` oficial no Suite e o loader de fábrica `0x0–0xFFFF`, ambos ainda não testados no GP-50.

Ainda não feito na Fase 0b: placa/JEDEC/J7, e se o loader aceita HTFW sem compressão.

## 5.1c Fase 2: estado (2026-12-03)

Primeira passada concluída; detalhes em [`gp50-firmware-map.md`](gp50-firmware-map.md). Resumo:
- Base do app resolvida: endereço da CPU = `0x10000` + offset do arquivo (ao contrário do GP-150).
- Blocos do GP-50: NR, PRE, DST, AMP, CAB, EQ, MOD, DLY, RVB. O wah está dentro de PRE; CAB não tem equivalente no VFX v5.
- A biblioteca de efeitos de guitarra (nomes, categorias, parâmetros e faixas) é **dado** na seção `0x65` (flash `0x190000`), junto com 55 presets de fábrica.
- **Resolvido depois (detalhes no mapa, seções 4.2, 4.3 e 5):** a biblioteca está em flash `0x1A0000`, lida por um getter único (`FUN_0001966a`) e carregada no boot por `FUN_000196d8(0x1a0000)` (`0x4C02A`); são 93 efeitos; os presets guardam o **id `u32`**; o app manda ao DSP o **índice** (posição) e uma flag, não o id.
- **DSP (parcial, mapa 5.1):** o DSP guarda, em `0x67`, uma biblioteca de 93 módulos com a **mesma estrutura de blocos** da do app, ligados para `0x10000000`; isso sugere que um módulo VFX novo possa ser carregado sem patch no código do DSP, mas o carregador ainda não foi encontrado. ~~Há 80 KB de flash apagada para registros do app (`0x1A4000`).~~ (corrigido em 5.1f)
- **Aberto e bloqueante:** o carregador do DSP e seus limites. O DSP original não tem algoritmo para um índice VFX e um valor errado pode travá-lo; falta analisar `0x63`/`0x67` e decidir entre patch do DSP e processamento na CPU de controle (seção 5.2). Também falta provar que nenhum outro código lê `0x190000`/`0x1A0000`. Um id ausente hoje seleciona o primeiro efeito do bloco, o que o spec não aceita (precisa de patch).

## 5.1d Ghidra (2026-12-03)

- Instalado em `/media/ricardo/Dados/Linux/hack-tools/Gindra/ghidra_12.2_PUBLIC/` (nome da pasta como o usuário escreveu). O Ghidra 12.2 **já traz** o módulo NDS32 (`NDS32:LE:32:default`, com instruções de 16 bits); o plugin comunitário `kagaimiq/ghidra-nds32` é incompleto e foi descartado.
- O Ghidra 12.2 exige **JDK 25**. Foi instalado um Temurin 25.0.5.1 (SHA-256 verificado) em `.../Gindra/jdk-25/`, configurado em `support/launch.properties` (`JAVA_HOME_OVERRIDE`). O Java do sistema não foi alterado.
- Projeto: `work/ghidra-proj`, programa `sec_62.bin`, carregado com `BinaryLoader`, base `0x10000`, linguagem NDS32 LE. Análise automática: 6.130 funções, 251.250 instruções, 8.755 símbolos; vetor de reset em `0x10000` = `j 0x11d24`. Há avisos de decompilação ("improperly aligned", "unable to resolve constructor") em alguns endereços, o que indica dados desmontados como código ou instruções ainda não suportadas pelo módulo; tratar cada decompilação com cautela.
- Scripts de análise em `tools/ghidra/` (rodar com `analyzeHeadless … -process sec_62.bin -noanalysis -scriptPath tools/ghidra -postScript X.java`).

## 5.1e Carregador do DSP (2026-12-03, só análise)

Detalhes no mapa, seção 5.2. Resumo:
- O DSP lê a sua biblioteca de módulos (flash do DSP `0x14000`, seção `0x67`) **uma vez no boot** e monta listas no heap. **Não há limite fixo de módulos por bloco.**
- Cada bloco tem uma **janela fixa** de código em `0x10000000`–`0x1001F3FF` (e, em alguns, de dados em `0x2800xxxx`). O módulo é ligado para o endereço da janela; a cópia **não confere o tamanho**. Capacidades medidas (ex.: DST 4 KB, MOD 8 KB, DLY 49 KB, AMP 11 KB).
- Formato do módulo decifrado (offset/tamanho do código e dos dados, entradas `init` e `process`); `process` roda em blocos de 64 amostras.
- Índice fora da lista → módulo 0, nos dois processadores (o "passa o sinal" exige patch).
- A seção `0x66` está na flash do DSP em `0x114000`; o DSP tem rotina própria de gravar a área do usuário em `0x158000`.

- **ABI decifrado (mapa 5.3):** `init(params, &batida_ms)` e `process(buf estéreo float de 64 quadros, 64, params, …, &ligado, &batida_ms)`, chamado mesmo desligado (cauda pelo módulo). Estado na sobra da janela. 44,1 kHz pelas constantes (não medido). O coprocessador em `0x28000000` fica de fora: um módulo VFX é só código M4F. O DSP já tem apagar/programar flash rodando em RAM e comandos de slot com ids conferidos.

**Consequência para a decisão "onde o efeito roda":** um módulo VFX no formato do DSP usa o caminho de cópia e chamada que já existe, mas instalar sem regravar firmware exige um patch no DSP que monte as listas a partir de slots VFX (a lista vem da flash e é lida uma vez). As alternativas são isso ou processar na CPU de controle. Antes de decidir: ABI de `process`, rotinas de gravação da flash do DSP e regiões de memória (`0x28004000`, `0x29000000`).

## 5.1f Leitores da flash e protocolo do PC (2026-12-03, só análise)

Detalhes no mapa, seções 4.4 e 5b.
- **Correção:** a área "80 KB apagados" não é contínua. `0x1B0000` (tabela) e `0x1B8000`–`0x1BCFFF` (dados) estão em uso, e a leitura de presets de fábrica alcança `0x1A8FFF` (protegida pela assinatura `A5 5A`). Trechos sem leitor: `0x1A9000`–`0x1AFFFF` (28 KB) e `0x1B0200`–`0x1B7FFF` (31,5 KB). Ainda falta o *canary* no pedal.
- **Nada no app grava `0x190000`–`0x1BCFFF`**; os presets do usuário ficam em `0x177000`–`0x18FFFF` (100 slots de 0x400).
- **Protocolo do PC:** quadros `F0` + nibbles + `F7`, pacotes com CRC-8 juntados até 0x2000 bytes; `12 xx` = consultas, `11 xx` = escritas, por tabelas de handlers. Há dois enlaces (USB e, provavelmente, BLE). Cinco códigos `11 xx` caem no handler "comando inválido". `11 6F` salta para o carregador: **não enviar**.
- **VFX ao lado:** quadros VFX (`F0 7F …`) se distinguem pelo segundo byte; o gancho é a entrada USB (`FUN_000438f0`), com buffer próprio para o container. O limite de 0x40 bytes na montagem do quadro USB precisa ser contornado.

## 5.1g Efeito ausente, espaço de código e onde guardar os slots (2026-12-03, só análise)

Detalhes no mapa, seções 4.5 e 4.6.
- **O id de um efeito desconhecido sobrevive a carregar e salvar o preset** (o salvamento grava o buffer como está; o id só é regravado quando o usuário troca o efeito). Desenho do "passa o sinal": um registro "ausente" no fim de cada lista VFX e um patch de 2 bytes em `FUN_00019782` (`0x197A6`: `84 C0` → `9F B9`, devolve `contagem − 1` em vez de 0), mais um módulo "ausente" (`process` vazio) na mesma posição no DSP.
- **Código novo no app:** sem área livre dentro da seção `0x62`; dá para anexar ≈ 38 KB depois de `0x16C6C0` (a cópia de `.data` usa tamanho fixo), ou usar `0x1A9000`–`0x1AFFFF` dentro de `0x65`. O getter da biblioteca não precisa de patch: tabelas e registros em RAM são alcançados por offset `u32` relativo a `0x1A0000`.
- **Decisão pendente: onde ficam os slots.** App e DSP têm flashes separadas e montam as listas cada um no seu boot; a posição (índice) tem de ser igual nos dois. Opções:
  - **S1. Slots na flash do app**; no boot o app valida, monta as listas e **envia o código de cada módulo ao DSP** por um comando novo do link, na ordem da lista. Ordem igual por construção; gravação de slot pelas rotinas do app (já usadas para presets). Custo: o DSP precisa guardar os módulos em RAM (32 KB + janelas; `0x29000000` tem uso desconhecido) ou gravá-los na própria flash.
  - **S2. Slots na flash do DSP** (≈ 675 KB sem referência depois de `0x6B3E8`, não provado livre); o DSP valida e anexa no boot; o app **pergunta ao DSP** a lista aceita (id, bloco, nome, parâmetros) e monta a sua igual (lição "Data only one processor can read needs a question to that processor"). O `0x1000` passa do app ao DSP, que grava com as rotinas em RAM que já tem. Custo: dois comandos novos no link e o app esperar o DSP no boot.
  - S3. Cópia nos dois lados: frágil (um lado pode aceitar o que o outro recusa).
- **Decisão do dono (2026-12-03): S2**, slots na flash do DSP; o app pergunta ao DSP a lista aceita.

**Arquitetura S2 (mapa 4.7 e 5.4; só análise):**
1. **DSP, no boot:** depois de `FUN_00005274(0x14000)`, ler os slots VFX da própria flash, validar (container v5, alvo, ABI, bloco, CRC sobre a cópia, tamanho ≤ janela do bloco, entradas dentro do código), ordenar por id, pular id repetido, e trocar o vetor de cada bloco por fábrica + VFX + "ausente" (heap: ≈ 3,5 KB livres).
2. **DSP, comandos novos no link:** "lista VFX" (índice → bloco, id, nome, parâmetros com mín./máx./passo/padrão; resposta ≤ 0x1FC bytes) e "gravar/apagar slot" em partes, com as rotinas de flash em RAM que o DSP já tem.
3. **App, no boot:** gancho em `0x46C6E` (antes do preset inicial, na tarefa que já pergunta ao DSP as listas de IR e Tone Clone): perguntar a lista VFX, montar registros no formato da biblioteca em RAM, reapontar o cabeçalho e as contagens; patch de 2 bytes em `FUN_00019782` (efeito ausente).
4. **App, protocolo do PC:** desviar quadros `F0 7F` na entrada USB para os comandos `0x1000`–`0x1003`; o `0x1000` repassa ao DSP em partes (como o envio de IR, `FUN_00019a4e`); `0x1001`/`0x1003` respondem a partir da lista em RAM ou perguntando ao DSP.
5. **Espaço de código:** app ≈ 38 KB depois de `0x16C6C0`; DSP ≈ 17 KB depois de `0xFD38` (limite de 64 KB da seção ainda não confirmado no GP-50). Ambos exigem refazer o HTFW e gravar as seções `0x62` e `0x63` (risco R2 do atualizador do DSP).

**Pontos de patch do S2 (mapa 5.5, 2026-12-04; só análise, bytes originais conferidos):** o DSP ganha o comando `0x3000` preenchendo o slot vazio do grupo 3 do despachante (DSP flash `0x949C`, 4 bytes), e o gancho de boot é o `bl 0x5274` em `0x65D6`. O app não precisa de desvio no receptor: a resposta fica em `gp-0xD30` depois da espera síncrona, e o código novo confere o comando e repete a consulta se outro quadro chegou antes. O módulo "ausente" do DSP é um único cabeçalho com código de tamanho 0 e entradas num `bx lr`. Proposta de slots: 8 × 64 KB em DSP flash `0x80000`–`0xFFFFF`. ~~Com o byte "válido" gravado por último.~~ Cada slot guarda o contêiner v5 como chegou, e o CRC faz o papel de "válido" (mapa 5.6).

**Patch do DSP escrito e emulado (mapa 5.7, 2026-12-04):** `patch/dsp/vfx_dsp.c` (1.557 bytes), aplicado por `tools/patch_dsp63.py`. Em Unicorn, rodando o código original do carregador, da seleção e do despachante, as 38 verificações passam: listas ampliadas, ordenação e duplicatas, "ausente" passa o sinal, comando `0x3000` (lista, apagar, gravar, validar, ler) e novo boot. **Nunca rodou no pedal.** O CRC é conferido na flash, de onde o módulo é copiado a cada seleção, porque falta RAM no DSP para uma cópia; o `spec/10` foi ajustado para deixar esse lugar ao firmware (2026-12-04, a pedido do dono).

**Patch do app escrito e simulado (mapa 4.8 e 4.9, 2026-12-04):** `patch/app/vfx_app.c` (4.152 bytes, NDS32), aplicado por `tools/patch_app62.py` com quatro ganchos: boot `0x46C6E`, efeito ausente `0x197A6`, entrada USB `0x4C0A6` e respostas do DSP `0x46B76`. No simulador da toolchain Andes, rodando o código original da biblioteca, do getter, da busca de id e do montador USB, as 54 verificações passam: listas no boot (com recusas e quadro intrometido), e os comandos `0x1003`, `0x1001` e `0x1000` de ponta a ponta, com um PC falso e um DSP falso. **Nunca rodou no pedal.** Riscos abertos: tempo de gravação contra o tempo-limite da ferramenta, memória livre para a mensagem inteira, e a concorrência real entre as tarefas.

**Imagens prontas para gravação (2026-12-04, nunca gravadas):** `work/release/` tem a imagem completa (as 5 seções, com `0x63` e `0x62` trocadas) e uma só com `0x63`+`0x62`, as duas feitas por `tools/build_htfw_gp50.py`, com hashes, o que cada uma sobrescreve e o que falta verificar em `work/release/LEIAME.md`. As seções nelas são exatamente as testadas (DSP 40/40, app 54/54). Gravador: `tools/gp50tool.py` (o `gp5tool.flash()` do OpenGP5 com imagens GP-50, sem `11 6F` sem `--allow-loader-jump`, com log; 11/11 contra o pedal falso do OpenGP5 `936bf9f`, só portas `GP-50`: o OpenGP5 1.0, commit `7026746`, passou a ignorar o GP-50 no `gp5tool`; o processo de flash dele não mudou); pacote para a máquina do pedal em `work/remote-bundle/`. Gravação suspensa pelo dono até a próxima sessão.

## 5.2 Decisão em aberto: duas trilhas

A pergunta inicial (onde o efeito roda) agora depende de uma anterior: **o VFX entra por patch no firmware original do GP-50 ou dentro de uma versão do Frost para o GP-50?**

| | Trilha A: patch do `.bin` original | Trilha B: Frost no GP-50 + VFX |
|---|---|---|
| Ponto de partida | `Valeton GP-50 V1.1.0.bin` descomprimido | código-fonte do `frost-gp5` |
| Ferramental | falta quase tudo (desmontagem NDS32, emulação do app original) | já existe (seção 2.1) |
| Risco principal | engenharia reversa grande (listas de efeitos, todos os leitores, boot) e recompressão LZO | descobrir se o hardware do GP-50 aceita o código do GP-5 (pinos, tela, DSP) |
| O que o usuário ganha | mantém o firmware e os efeitos da Valeton | troca o firmware inteiro, perde os efeitos e presets da Valeton |
| Encaixe com o spec VFX | é o caso de "firmware fechado" que o `AGENT.md` descreve | o VFX vira uma camada no `engine/` do Frost; o loader é código-fonte, não patch |

O objetivo que você pediu (adicionar VFX ao `.bin` do GP-50) é a Trilha A. Mesmo nela, o frost-gp5 serve como **referência executável do hardware**: o mesmo SoC/DSP, o mapa de flash, o protocolo de atualização, o formato HTFW e a forma de chamar código no DSP e no controlador já estão resolvidos e testados lá.

**Decisão (2026-12-03): Trilha A.** O Frost fica como referência de hardware e fonte de ferramentas, não como base do firmware.

Abordagem recomendada antes da decisão: **começar pela prova de hardware comum** (Fase 0b abaixo), que serve às duas trilhas, e decidir depois. Se o GP-50 aceitar o Frost sem alterações de hardware, a Trilha B entrega VFX bem mais rápido; a Trilha A continua sendo a que preserva o firmware original.

**Onde o efeito roda** (vale nas duas): o DSP é Cortex-M4F (como no GP-150, compatível com Arm GNU ou Zig `thumb-freestanding-eabihf`) e a CPU de controle é NDS32 com atraso de 3 blocos (≈ 4,4 ms) no *audio link*. Decidir após medir a folga de memória e de ciclos do DSP do GP-50 (`library_cost.py`, `dsp_usage.c`, `*_meter.py` medem isso no Frost).

## 6. Forma de trabalho

- **Duas máquinas.** Análise, build e emulação rodam neste computador (`GP-5-50/GP50`, com `../frost-gp5`). O pedal está na máquina remota (x86_64, Linux, já com `frost-gp5` em `~/work/`); usar `ssh <pedal-host>` só para operações com o dispositivo. Os compiladores do frost-gp5 (Arm GNU, Andes) ainda não estão instalados lá: **compilar aqui, copiar o artefato, rodar lá**, ou instalar com `setup_toolchains.sh` se preferir.
- **Regras de `AGENT.md` seção 1 valem integralmente:** nenhuma gravação sem autorização explícita e sem dizer antes o que será sobrescrito; original e modo de recuperação antes da primeira escrita; conferir bytes originais antes de patch; relatórios separando verificado/não verificado.
- **Leitura primeiro.** Na máquina remota, apenas comandos de leitura (`lsusb`, `aseqdump -l`, consultas `0x1003`/`0x1001`) até a Fase 5.
- **Arquivos não confiáveis:** cada imagem extraída vai para uma pasta própria e vazia (`work/gp50-v1.1.0/`), scripts ficam fora dela, e Python que lê esses dados roda com `-I`.
- **Layout proposto da pasta:**

```
GP50/
  Valeton GP-50 V1.1.0.bin      original, intocado (registrar SHA-256)
  docs/specs/                   este documento, mapa do firmware, relatório de provas
  tools/                        htfw_gp50.py, decodificador/compressor LZO, scripts de análise
  work/gp50-v1.1.0/             seções extraídas (sec_62.bin etc.), nunca editar o original
  target/gp50/                  target.json, adapter, runtime, packer
  dist/                         imagens patcheadas, com versão e hash
```

- **Um passo por vez, um dado por vez** (lição "A short test, or one that changes two things, lies"): cada flash de teste muda uma coisa e confirma que a imagem tem a versão nova.
- **Registro contínuo** das conclusões novas em `LESSONS.md` durante o trabalho, não no fim.

## 7. Próximas ações imediatas

1. ~~Confirmar a trilha~~ Trilha A decidida.
2. Fase 0b: com autorização, rodar `gp5tool.py status` e uma sonda de leitura no GP-50 remoto, para saber se o protocolo do GP-5 vale.
3. Ambiente do frost-gp5 em `../frost-work/` (plataforma OpenGP5 fixada e toolchains Arm/Andes, log em `../frost-work/setup.log`); depois rodar a linha de base. Preparar o ambiente do frost-gp5 aqui (`fetch_platform.py`, `fetch_pinned_toolchains.py`, `setup_toolchains.sh`) e rodar `unittest` para ter a linha de base.
4. Fase 1: ferramenta de imagem GP-50 sobre o `htfw.py`, com teste de *round-trip*.

## Protocolo de gravação do Suite (captura `captures/FlashFirmware_Original_V1.1.0.pcapng`, 2026-12-04)

- Sequência: `12 30` (estado) → `11 69 "V110"\0` repetido até o loader responder `14 08 00` → `11 60` → para cada seção na ordem `0x63, 0x67, 0x66, 0x62, 0x65`: `11 61` (início), pacotes de 19 bytes (`[11 tipo]` + seção descomprimida), `11 6E tipo 00` → `11 6E 6E 00`. Os fluxos conferem byte a byte com `sec_6x.bin`.
- Ritmo (pare-e-espere, um ack por pacote): 120.872 pacotes em ~370 s. App (`0x62`, `0x65`) ~2 ms/pacote; DSP (`0x63`, `0x67`, `0x66`) ~5,5 ms/pacote. O Suite começa a seção seguinte ~0,1 s depois da anterior e manda o primeiro dado logo após o ack do `11 61`.
- `11 61`: `11 61 tipo 00 XX XX pktcnt(u32) len(u32)`, com `len` incluindo `11 tipo`. **XX XX não é um dado**: no `5868USB.dll` do Suite (`0x1800e46c0`, máquina de estados de `timerCallback`) o quadro é montado a partir de uma estrutura local cujos bytes 2 e 3 são os bits 16–31 de um ponteiro de heap já liberado. Por isso o valor varia entre seções (`0299, 02CD, 1F08, 1FA4, 224E`) e nenhuma função do conteúdo (CRC-16, somas, Fletcher, Adler) o reproduz. O loader aceita valores diferentes a cada seção, logo o campo é ignorado; enviar `00 00` (como o OpenGP5 no GP-5) é equivalente. Não verificado no GP-50 com zeros.
