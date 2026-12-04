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

## Próximos passos
- Achar o driver de teclas/encoders: `KeyCheck.c`, `Encoder.c`, `gpio_key.c` (strings em `0xC3F34`+). Descobrir como eventos chegam ao LVGL (`indev`).
- Achar o tick do FreeRTOS e quais periféricos o boot toca antes de `0x279c8`.
- Interpretador NDS32 e validação contra `nds32le-elf-run`.
- Confirmar no pedal real (resolução, cores, ordem R/B).
