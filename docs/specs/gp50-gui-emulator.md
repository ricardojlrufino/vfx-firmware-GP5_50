# Emulador da interface do GP-50 (display + botões): investigação

Data: 2026-12-04. Fonte: só análise (`work/app_all.c`, decompilado do `sec_62.bin`). **Nada verificado no pedal nem em emulador.** Endereços são de CPU (`0x10000` + offset), firmware V1.1.0.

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

Nomes das teclas pelo teste de fábrica (strings): PARA, SAVE, EXIT, GLOBAL, DRUM, FS (footswitch); encoders PARA, L/M/R KNOB. **O mapa pino → tecla ainda não está completo** (só os pinos 6, 8, 9, 12, 13, 14 estão identificados).

### Como injetar entrada (ordem de preferência)
1. **Desviar `0x48e72`**: o stub preenche `in[0..1]` com o estado do teclado do PC (bit alto = solto, 0 = pressionado) e lê `out[0..1]` para desenhar os LEDs. Cobre teclas, a quadratura do PARA e os LEDs de uma vez.
2. Para os 4 encoders do `EncCore` e a palavra de `0x17e8a`, modelar os bits de GPIO do grupo 0 (`0x40010000`) e `0x8000`.
3. Alternativa de maior fidelidade: modelar o MMIO do GPIO em `0x40010000` e o registrador de deslocamento pino a pino.

## Próximos passos
- Completar o mapa pino → tecla (bits 0, 2, 6, 7, 8 do `KeyCheck`; encoders do grupo 0) pela tabela de `0x17bf8`/`0x15cfc` e pelos testes de fábrica ("Please Test Key …").
- Achar o tick do FreeRTOS e quais periféricos o boot toca antes de `0x279c8`.
- Interpretador NDS32 e validação contra `nds32le-elf-run`.
- Confirmar no pedal real (resolução, cores, ordem R/B).
