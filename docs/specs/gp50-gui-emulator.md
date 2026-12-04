# Emulador da interface do GP-50 (display + botões): investigação

Data: 2026-12-04. Fonte inicial: análise (`work/app_all.c`, decompilado do `sec_62.bin`); as seções "Passo 1–3" abaixo são essa análise e foram depois **exercitadas no emulador** (`emu/`, ver "Como executar" e "Estado do emulador do app"). **Nada foi comparado com um pedal real** (resolução, cores e ordem R/B continuam sem confirmação). Endereços são de CPU (`0x10000` + offset), firmware V1.1.0.

## Como executar o emulador gráfico

Todos os comandos partem da raiz do projeto (`GP50/`). Compilar o núcleo C uma vez (use `/usr/bin/make`; no shell do autor `make` e `rm` são alias/função):

```
/usr/bin/make -C emu                                  # gera emu/libnds32.so
```

**Interface web** (recomendada; só precisa de Python 3). Abra `http://127.0.0.1:8050/` no navegador:

```
python3 emu/webui.py                                  # porta 8050, tempo real
python3 emu/webui.py --port 8051 --speed 2            # outra porta / tempo virtual 2x mais rápido
python3 emu/webui.py --host 0.0.0.0                   # acessível pela rede local (sem autenticação)
```

**Janela Tk** (precisa de `tkinter`):

```
python3 emu/viewer.py [--scale 4] [--speed 1.0]
```

**Sem janela** (gera um PNG do LCD depois de N instruções; ~60 M levam a tela principal):

```
python3 emu/run_app.py --gui --budget 60000000 --png out.png
```

Teclas (viewer e web UI): `Q/A`, `W/S`, `E/D` = knobs L/M/R (Master, BPM, P-VOL) +/−; `↑/↓` ou roda do mouse = PARA (girar); `Enter` = PARA (apertar); `1`/`←` = FS1, `2`/`→` = FS2, `3` = DRUM, `4` = GLOBAL, `5` = SAVE, `Esc` = EXIT. Na web UI o próprio LCD também gira/aperta o PARA (roda = girar, clique = apertar) e `P` liga/desliga o anti-aliasing. Um toque rápido é segurado por no mínimo 80 ms, que é o que a varredura de teclas do firmware precisa para ver a tecla.

Uso: com a tela principal (preset "GreatPedal"), **um** toque em PARA abre a edição de blocos; aí gire o PARA para mudar de bloco (a linha EFFECT mostra o nome do efeito). Um segundo toque em PARA abre "Manage Signal Chain" e girar passa a **reordenar** os blocos. O boot leva alguns segundos de tempo virtual; espere a tela principal antes de apertar teclas.

Testes: `cd emu && /usr/bin/make test` (api 16/16; as 342 falhas de decodificação são as linhas ASCII conhecidas).

## Plano (opção B)
Rodar o app numa CPU NDS32 emulada, sem o boot completo do SDK: desviar FreeRTOS e drivers por stubs, interceptar o flush do LVGL e ligar teclado → botões/encoders.

## Passo 1: driver do LCD (feito)

| Achado | Valor | Evidência |
|---|---|---|
| Controlador | ST7735 (mesma sequência de init do GP-5: `11 B1 B2 B3 B4 C0..C5 E0 E1 36 3A 2C 29`) | `FUN_0004879c` |
| **Resolução** | **160 × 128** (o GP-5 é 160 × 80) | `FUN_000407aa` (`hor_res=0xA0`, `ver_res=0x80`); `FUN_00048756` limpa 128 linhas de 160 px |
| Formato | RGB565 (`0x3A=0x55`), MADCTL `0x36=0x68` | `FUN_0004879c` |
| Offsets de janela | nenhum (o GP-5 soma 1/26) | `FUN_000486c8` |
| GUI | **LVGL** (v8: `lv_disp_draw_buf_init` com buffer de `0x640` px = 1600 px) | `FUN_000407aa`, asserts com `lv_draw_label_dsc_t` |

Funções:

| Endereço | Papel |
|---|---|
| `0x48620` | `lcd_cmd(byte)`: DC baixo, CS baixo, SPI 1 byte, CS alto, DC alto |
| `0x4865a` | `lcd_data(byte)` |
| `0x48680`, `0x486a4` | envio de pixels (`buf`, `n_pixels`; SPI com `n*2` bytes) |
| `0x486c8` | `set_window(x0,x1,y0,y1)`: `2A`, `2B`, `2C` |
| `0x48722` | `fill/blit(x0,x1,y0,y1,buf)` |
| `0x4879c` | init do painel |
| `0x4878c` | init do SPI (`0x636d2`, `0x634d4`) |
| `0x63662` | **`spi_send(buf, nbytes)`**: o ponto mais baixo para interceptar |
| `0x12230` / `0x12220` | GPIO `(grupo, máscara)`: baixa / alta (usados para DC=`0x80`, CS=`0x10000` no grupo 1; reset no grupo `0xD`, máscara `0x40`) |
| `0x40786` | **`flush_cb(drv, area, color_p)`** do LVGL: `area` = `{x1,y1,x2,y2}` int16; chama `0x48722` e `lv_disp_flush_ready` (`0x39eb6`) |
| `0x407aa` | registra o display LVGL (`0x39cb0` drv_init, `0x39cfc` buf_init, `0x39d18` drv_register); chamado de `0x279c8` |

## Como interceptar
Dois níveis, escolher conforme o que o emulador cobrir:
1. **Alto:** desviar `0x40786` e copiar `color_p` para um framebuffer 160×128 em `area`. Não precisa de SPI nem GPIO do LCD.
2. **Baixo:** desviar `0x63662` e seguir o D/C por `0x12220/0x12230`; reproduz o ST7735 de verdade (inclui o init).

## Passo 2: teclas, encoders e LEDs (feito, só análise)

**A entrada não passa pelo LVGL** (não há `lv_indev` nas strings): o LVGL só desenha. Os eventos vão para uma fila própria e são despachados ao "WinManager", que chama o callback de cada janela (`Dlg*`).

Cadeia, de baixo para cima:

| Camada | Função | O que faz |
|---|---|---|
| GPIO | `0x12220` / `0x12230` / `0x5fbec` | set / clear / leitura de bit em **registradores mapeados em `0x40010000 + 4*grupo`** (grupo 1 = `0x40010004`, `0xC` = `0x40010030`, `0xD` = `0x40010034`, `0` = `0x40010000`) |
| Registrador de deslocamento | `0x48e72(_, out, in, 2)` | por bit-bang, **desloca 2 bytes para fora (`out` = `gp-0xCAD8`, LEDs) e 2 bytes para dentro (`in` = `gp-0xCADC`, teclas/encoders)**. Latch: grupo 1 bit `0x20000`; dado de saída: grupo 1 bit `0x10000000`; clock: grupo `0xD` bit `0x20`; dado de entrada: leitura do grupo `0xC` bit `0x10` |
| Snapshot | `CtrlPinUpdate` `0x482be` (tarefa) e `0x4830a` (ISR); `CtrlPinReadPin` `0x4838c(pino 0–15)`; `0x4835a(porta 0–1)` | o bit lido é o nível do pino; **tecla pressionada = 0** |
| Teclas físicas | `0x17e8a` monta a palavra de 32 bits (bits 0–15 = snapshot; bit 11 = grupo 0 bit `0x8000`; bits 16/17 = pedais de expressão); `0x17bf8` detecta bordas | |
| `KeyCheck` | `0x15cfc` (e `0x15bc2`): 9 teclas, debounce, combinações; pinos **6, 12, 13, 14** → bits 1, 3, 4, 5 do bitmap `gp-0xCBA0` | evento tipo 2 via `0x17842(2, tecla, …)` |
| Encoder PARA (quadratura) | `0x49b52`: pinos **8 e 9**, com filtro de 10 amostras | evento tipo 5, sentido 0–3 |
| `EncCore` | `0x157c4`, `0x157fc`, `0x15922`: 4 encoders (L/M/R KNOB e PARA) lidos pelos GPIO do grupo 0 | evento tipo 3 (a cada 10 ticks, delta) |
| Evento | `0x17842(tipo, id, u16, u32)` → fila de 8 bytes em `gp-0xCB84` (`0x16e26` põe, `0x16e52` tira) | |
| Despacho | `0x17632` (chamado de `0x27ae4`) tira da fila e chama o callback da janela atual (tabela em `gp-0x407C`, 12 bytes por janela, até 32 janelas) | |
| Tarefa de varredura | `0x49c58`, a cada tick (os encoders só a cada 10) | |

Nomes das teclas pelo teste de fábrica (strings): PARA, SAVE, EXIT, GLOBAL, DRUM, FS (footswitch); encoders PARA, L/M/R KNOB. O mapa completo está na subseção seguinte.

### Mapa de pinos (passo 3, só análise; coerente entre quatro funções)

Os registradores `0x40010000 + 4*grupo` coincidem com o GPIO do OpenGP5 (`hal/gpio.h`): grupo 0 = entrada da porta A, grupo 1 = saída da porta A, grupo `0xC` = entrada da porta B, grupo `0xD` = saída da porta B.

**Registrador de deslocamento (`0x48e72`):** latch = A17, dado de saída = A28, clock = B5, dado de entrada = B4. O snapshot de 16 bits fica em `in[0]` (pinos 0–7) e `in[1]` (pinos 8–15). **Nível 0 = acionado.**

| Entrada | Onde | Evidência |
|---|---|---|
| Encoder **M KNOB** (id 2) | pinos 0, 1 do snapshot (A, B) | `0x157fc` caso 2 |
| Encoder **R KNOB** (id 3) | pinos 2, 3 | `0x157fc` caso 3 |
| Encoder **L KNOB** (id 1) | pinos 4, 5 | `0x157fc` caso 1 |
| Encoder **PARA** (id 0) | **GPIO direto**, `B_IN` bits 2 e 3 (nos dois em 1 no detent, como no GP-5) | `0x157fc` caso 0; OpenGP5 |
| Tecla **DRUM** (id 6) | pino 6 | `0x15bc2`, tabela `0x12da10` |
| Tecla **EXIT** (id 3) | pino 7 | tabela `0x12da10` |
| Tecla **PARA** (push, id 2) | **GPIO direto**, `A_IN` bit 15 (`0x8000`), que o `0x17e8a` copia para o bit 11 da palavra | `0x17e8a` |
| Tecla **GLOBAL** (id 4) | pino 12 | `0x15bc2`, `0x12da10` |
| Tecla **SAVE** (id 5) | pino 13 | idem |
| Footswitch **FS1** (id 0) | pino 14 | idem |
| Footswitch **FS2** (id 1) | pino 15 | idem |
| Quadratura tipo 5 | pinos 8, 9 (`0x49b52`, filtro de 10 amostras) | **papel desconhecido** (não é um dos 4 encoders) |
| Pino 10 | **não usado** na máscara de teclas | desconhecido |
| EXP1 / EXP2 (ids 7, 8) | bits 16/17 da palavra; vêm do ADC (`0x480be(canal) == 1`), não do GPIO | `0x17e8a` |

Como foi fechado: a máscara de teclas de `0x17e8a` é `0xF8C0` (bits 6, 7, 11–15; mais 16 e 17 conforme o modo de EXP); a tabela `0x12da10` converte o índice do bit no id de tecla (`FF FF FF FF FF FF 06 03 FF FF FF 02 04 05 00 01 07 08`); a tabela `0xd6814` converte o id no item do teste de fábrica (id 0→FS, 1→FS, 2→PARA, 3→EXIT, 4→GLOBAL, 5→SAVE, 6→DRUM, bate com as strings "Please Test Key …"); `0xd6860` dá encoder 0..3 → PARA, L, M, R. O `KeyCheck` (`0x15c36`) confirma por outro caminho: slots 1, 3, 4, 5 = ids 6, 4, 5, 0 nos pinos 6, 12, 13, 14.

**Combinações:** FS1 + FS2 (`0x17e68(14, 15)`) gera id `0x80`; no `KeyCheck`, GLOBAL + SAVE gera `0x85` e DRUM + FS1 gera `0x86` (code 4, com tempos de 500 e 1000 ms).

**Códigos de evento (inferidos do `0x17bf8`, sem teste):** 1 = acionou, 3 = clique curto (reportado ao soltar), 6 = clique longo, 4 = combinação. O limite curto/longo está em `gp-0xDB20` (ajustado por `0x17bce`).

**Receita do stub do `0x48e72`:** copiar para `in[0]` e `in[1]` os 16 bits com 1 = solto e 0 = acionado; os encoders de 2 bits (M, R, L) avançam em código Gray (00→01→11→10) com os dois em 1 no detent, o mesmo vale para o PARA em `B_IN`. Para o PARA e o push do PARA, o stub não basta: é preciso devolver `B_IN` bits 2/3 e `A_IN` bit 15 nas leituras de `0x5fbec` / `0x40010000`.

**Laço principal (para o próximo passo):** `FUN_00027af0` roda a inicialização e o laço: `17bd4` (registra o callback `0x27928`), `17e68(0xE, 0xF)`, `15c36`, `159e2`, depois `3c06c`, `39efa(1)` (LVGL), `5cb88(1)` (delay), `27ae4` (despacha eventos, `0x17632`), `45a48`, `46a0a`. A varredura de teclas está em `0x49c58`, em outra tarefa.

### Como injetar entrada (ordem de preferência)
1. **Desviar `0x48e72`**: o stub preenche `in[0..1]` com o estado do teclado do PC (bit alto = solto, 0 = pressionado) e lê `out[0..1]` para desenhar os LEDs. Cobre teclas, a quadratura do PARA e os LEDs de uma vez.
2. Para os 4 encoders do `EncCore` e a palavra de `0x17e8a`, modelar os bits de GPIO do grupo 0 (`0x40010000`) e `0x8000`.
3. Alternativa de maior fidelidade: modelar o MMIO do GPIO em `0x40010000` e o registrador de deslocamento pino a pino.

## Próximos passos
- Descobrir o papel da quadratura tipo 5 (pinos 8, 9) e do pino 10.
- Achar o tick do FreeRTOS e quais periféricos o boot toca antes de `0x279c8`.
- ~~Interpretador NDS32 e validação contra `nds32le-elf-run`.~~ Feito (seção abaixo); o app real já inicia e desenha a GUI (seção "Estado do emulador do app").
- Dump dos slots de IR/NAM do usuário num GP-50 real (pendente: ver "Nomes de CAB e N→S").
- Confirmar no pedal real (resolução, cores, ordem R/B).

## Estado do interpretador NDS32 (2026-12-04)

Escrito pelo Codex (rodado na TUI), em `emu/`; conferido aqui (build, `make test`, sanitizer e um teste próprio). Detalhes em `emu/README.md`.

- Núcleo em C + wrapper Python (`emu/nds32.py`): memória, MMIO por faixa, **ganchos de código**, trace, parada por endereço. Compila com `-Wall -Wextra -Werror`.
- Validado: 13 programas comparados com o `nds32le-elf-run` (registradores e memória iguais, inclui FPU double); `memset` e 6 `snprintf` do firmware real; decodificador sem divergência em 415.920 instruções do `sec_62.dis`; ASan/UBSan em 1.163.840 chamadas, 0 falhas; 85 M instr/s num laço sintético.
- Conferido por mim: `lcd_cmd(0x2A)` real (`0x48620`) roda em 39 instruções com MMIO em `0x40010004` e gancho em `0x63662` (SPI): DC e CS descem, o SPI recebe `0x2A`, CS e DC sobem.
- `make test` **retorna falha** (342 registros). Não são código: são bytes ASCII ("ADDR", "ange"…) que o objdump decodifica como extensões de áudio da Andes e o núcleo rejeita; 8 são `jr???` do próprio objdump.
- **Não coberto:** EX9/IFC, `lmwzb/smwzb`, interrupções (`raise_irq` só marca pendência), exceções, `iret/syscall/trap`, MMU/cache, detalhes da FPU (NaN, denormais, arredondamento). Esta seção descreve o estado do núcleo no dia; o boot do app e os periféricos em HLE estão na seção seguinte.
- **Licença:** o decodificador foi extraído das tabelas do `nds32le-elf-objdump` (binutils, GPL) e está marcado `GPL-3.0-or-later` (`emu/DECODER-NOTES.md`). Não é "clean room": vale para quem for redistribuir.

## Estado do emulador do app (2026-12-04)

`emu/run_app.py` (classe `Machine`), `emu/viewer.py` (Tk) e `emu/webui.py` + `emu/webui/` (servidor HTTP/SSE, navegador) executam o `sec_62.bin` real a partir do vetor de reset até a tela principal, com LCD, teclas, encoders, LEDs e PARA. Resumo e teclas: `emu/README.md`.

- `Machine.boot_gui()` pula o `MainApp` (Bluetooth/DSP) e roda, numa tarefa em lugar dele: **`0x196d8(0x1a0000)`** (biblioteca de efeitos), a rotina de partida `0x4b376`, `0x15894` (entrada), `0x49b16` (varredura de teclas) e uma tarefa que chama a ISR do timer `0x558b4` uma vez por tick.
- HLE: flash SPI (`0x11734/0x10f9e/0x11160/0x114be/0x110e2`), esperas, blit do LCD (`0x48722`), ADC, registrador de deslocamento `0x48e72`, link do DSP (`0x1574e`, `0x4692c`, `0x4699c`).
- Endereço de CPU = offset do arquivo + `0x10000`; os alvos de `jal` do `sec_62.dis` são offsets de arquivo.

### Nomes de efeito na linha EFFECT

A tela do patch mostrava `?` no campo EFFECT. A causa era dupla, e as duas correções são mínimas:

1. **Blocos 0–3 e 5–8 (NR, PRE, DST, AMP, EQ, MOD, DLY, RVB):** o nome vem da biblioteca de efeitos (flash `0x1A0000`, dentro de `sec_65`), que o `MainApp` carrega por `0x196d8(0x1a0000)` (`0x4c02a`) para tabelas em RAM. Sem essa chamada o getter `0x1966a` devolvia NULL e `0x19826` caía no fallback `"?"`. Correção: a chamada foi incluída no script de boot.
2. **Blocos 4 (CAB) e 9 (N→S, Tone Clone):** não usam essa biblioteca (seção 4.2 do `gp50-firmware-map.md`); os despachantes `0x199b0` e `0x19d62` leem tabelas em RAM de 0x48 bytes por entrada (`gp-13780`, 41 entradas; `gp-10824`, 80 entradas), preenchidas por respostas do DSP aos pedidos `0x2002` (`0x19990(id)`, ids 0–40) e `0x7002` (`0x19d42(id)`, ids 0–79) que a tarefa `0x46c60` faz no boot. Correção: dois hooks (`_dsp_list_hooks`) respondem a essas consultas gravando o registro onde os tratadores `0x19c9a`/`0x1a052` gravariam. Os registros vêm de `work/gp50-v1.1.0/sec_66.bin` (flash do DSP `0x114000`): a partir de `+0x10`, stride `0x48`; 0–40 cabs (0–20 fábrica, 21–40 "User IR n"), 41–120 Tone Clone (índice reiniciado em 0); layout `u16 índice, u16, u32 id, nome[16] em +8, categoria[16] em +0x18`.

Resultado conferido na web UI e nos PNGs de `run_app.py --gui --png`: NR "Gate", PRE "COMP", DST "Green OD", AMP "Mess DualV", CAB "Mess 4x12", N→S "Empty". Nomes longos são cortados pela largura do widget, como no firmware.

### Nomes de CAB e N→S do usuário (pendente)

IRs e capturas NAM carregados pelo usuário ficam na flash do DSP (área de usuário a partir de `0x158000`), fora de `sec_66`. Hoje o emulador mostra só o conteúdo de fábrica ("User IR n", "Empty"). O protocolo de leitura está no plugin `ho-tone-assistant-pedals/plugins/valeton-gp5-50` (`frame.ts`, `sync.ts`): pedido `[0x12, sel]`, resposta com eco `[0x12, sel]`; `0x20` = 20 flags (0 = carregado) + 20 nomes de 16 bytes; `0x24` = 80 flags + 80 nomes. `tools/gp50_read_slots.py` envia só esses dois pedidos e salva `work/gp50-v1.1.0/dump/slots_0x20.bin` / `slots_0x24.bin`; se existirem, `run_app.py` substitui os nomes dos slots preenchidos (IR 21–40, NAM 0–79). **Não foi executado num aparelho** (sem o equipamento); o lado do emulador foi testado com um dump sintético. Falta também confirmar que "Empty" é o que um aparelho sem capturas informa.

### Métodos de depuração úteis

- `m.run()` devolve 0 ok, 2 instrução desconhecida, 3 falha de memória; `m.cpu.error` descreve.
- `cpu.trace(fn)` recebe `(pc, op, nome)`: filtrar por `jal`/`jr` e inspecionar `r0..r3` achou o ponto onde o `"?"` era usado (`0x19826`). Ler memória de dentro do trace só em faixas mapeadas (flash `< 0x1ffff0` e RAM), senão o núcleo acusa falha de memória.
- Instruções DSP/SIMD ainda não implementadas podem aparecer; valide as novas contra `nds32le-elf-run`.
