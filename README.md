# Valeton GP-50: engenharia reversa, suporte a VFX e emulador

Trabalho sobre o firmware **V1.1.0** da pedaleira Valeton GP-50 (controlador NDS32 com FreeRTOS + LVGL, display 160x128;
DSP Cortex-M4F). O projeto tem dois objetivos centrais, que se alimentam:

1. **Engenharia reversa e suporte a VFX.** Mapear o firmware (app, DSP, biblioteca de efeitos, protocolo do link entre
   processadores) e, a partir disso, acrescentar suporte a **VFX** (efeitos programáveis instalados sem regravar o
   firmware): patches para o app e para o DSP, um efeito de exemplo e as ferramentas para montar as imagens.
2. **Emulador do app.** Executar o `sec_62.bin` real num núcleo NDS32 próprio e ver a interface funcionando (LCD, teclas,
   encoders, LEDs) no navegador ou numa janela, sem o pedal. Serve para entender o firmware e testar o patch sem hardware.

> **Nada aqui foi gravado nem testado num pedal real.** O patch VFX foi validado só em emulação (DSP em Unicorn, app no
> simulador da toolchain Andes). Gravar exige autorização do dono do aparelho e um caminho de recuperação
> (`docs/specs/vfx-gp50.md`, risco R2). Resolução, cores e ordem R/B do LCD também não foram comparadas com o aparelho.

## Estrutura

| Caminho | Conteúdo |
|---|---|
| `Valeton GP-50 V1.1.0.bin` | firmware oficial de entrada (HTFW, seções comprimidas com LZO1X) |
| `docs/specs/` | `gp50-firmware-map.md` (mapa do firmware), `vfx-gp50.md` (necessidade, riscos, plano VFX), `gp50-gui-emulator.md` (emulador e como executar), `emu-nds32-task.md` |
| `emu/` | núcleo NDS32 em C + wrapper Python, `run_app.py` (boot do app real), `viewer.py` (Tk), `webui.py` + `webui/` (navegador). Veja `emu/README.md` |
| `patch/app`, `patch/dsp` | código do patch VFX para o app (NDS32) e para o DSP (Cortex-M4F) |
| `effects/gp50_trem` | efeito VFX de exemplo (tremolo, bloco MOD) |
| `tools/` | montagem e conferência das imagens (`build_htfw_gp50.py`, `patch_app62.py`, `patch_dsp63.py`, `make_vfx_gp50.py`, `make_effect_gp50.py`), leitura/gravação (`gp50tool.py`, `gp50_read_slots.py`), análise (`parse_lib65.py`, scripts Ghidra em `tools/ghidra`), emuladores de teste (`emu_dsp_vfx.py`) |
| `work/gp50-v1.1.0/` | seções extraídas (`sec_62.bin` app, `sec_63.bin` DSP, `sec_65.bin` biblioteca/presets, `sec_66.bin` cabs/Tone Clone, `sec_67.bin` módulos do DSP) e `sec_62.dis` |
| `work/release/` | imagens VFX geradas e `LEIAME.md` (hashes, o que cada gravação sobrescreve) |

Convenção de endereços no app: **endereço de CPU = offset no arquivo + `0x10000`**; os alvos de `jal` em `sec_62.dis` são offsets de arquivo.

## Ferramentas necessárias

### Comuns
- Linux x86-64, Python 3.9 ou mais novo, `git`, `gcc` e `make`.
- Estrutura de pastas **ao lado** deste diretório (os scripts usam caminhos relativos):

  ```
  GP-5-50/
    GP50/            <- este projeto
    frost-work/      <- toolchains (abaixo)
    OpenGP5/         <- ferramentas GP-5/GP-50 (htfw.py, gp5tool.py, gp5_link.py) e docs de plataforma
  ```

### Toolchains cruzadas (em `../frost-work/toolchains/`)
| Para quê | Toolchain | Caminho esperado |
|---|---|---|
| Patch do app, simulador de referência, desmontagem | **Andes NDS32** `nds32le-elf-mculib-v3s` (`-gcc`, `-ld`, `-objdump`, `-run`) | `../frost-work/toolchains/andes/v3s/nds32le-elf-mculib-v3s/bin/` |
| Patch do DSP e efeitos VFX | **GNU Arm Embedded** (`arm-none-eabi-gcc`, 14.2.rel1) | `../frost-work/toolchains/arm/bin/` |

O emulador aceita outra toolchain Andes pela variável `ANDES_PREFIX` (usada só nos testes).

### Python
- **Emulador:** só a biblioteca padrão. O viewer Tk precisa de `tkinter` (`apt install python3-tk`); a web UI não.
- **Testes do DSP/efeitos:** `unicorn` (2.x) e `numpy`; o repositório usa o venv `work/.venv`
  (`python3 -m venv work/.venv && work/.venv/bin/pip install unicorn numpy`).
- **Imagens HTFW:** `liblzo2` instalada no sistema (`apt install liblzo2-2`); `tools/lzo1x_decode.py` é o descompressor de conferência.
- **Falar com o pedal (opcional, só com o aparelho):** `pip install mido python-rtmidi`.
- **Análise (opcional):** Ghidra para os scripts em `tools/ghidra`.

## Como compilar e rodar

Use `/usr/bin/make` se `make`/`rm` forem alias no seu shell.

### Emulador
```
/usr/bin/make -C emu                       # compila emu/libnds32.so (-Wall -Wextra -Werror)
python3 emu/webui.py                       # abre http://127.0.0.1:8050/ no navegador
python3 emu/viewer.py                      # janela Tk (precisa de tkinter)
python3 emu/run_app.py --gui --budget 60000000 --png out.png    # sem janela: salva o LCD em PNG
cd emu && /usr/bin/make test               # api 16/16; as 342 falhas do decode são linhas ASCII conhecidas
```
Teclas: `Q/A`, `W/S`, `E/D` = knobs Master/BPM/P-VOL; `↑/↓` ou roda do mouse = PARA (girar); `Enter` = PARA (apertar);
`1`/`←` FS1, `2`/`→` FS2, `3` DRUM, `4` GLOBAL, `5` SAVE, `Esc` EXIT. Detalhes em `docs/specs/gp50-gui-emulator.md`.

### Patch VFX e imagens
```
sh patch/app/build.sh        # compila (nds32le-elf-gcc) e aplica em work/patched/sec_62_vfx.bin
sh patch/dsp/build.sh        # compila (arm-none-eabi-gcc) e aplica em work/patched/sec_63_vfx.bin
sh effects/gp50_trem/build.sh                                  # módulo de exemplo (trem.elf)
python3 -I tools/make_effect_gp50.py effects/gp50_trem/trem.elf <pasta_de_saida>   # container .vfx
python3 -I tools/build_htfw_gp50.py ...    # monta a imagem HTFW (veja --help; --selftest recomprime o original byte a byte)
sh tools/sim_app_vfx.sh      # simula o app com patch no nds32le-elf-run
work/.venv/bin/python -I tools/emu_dsp_vfx.py work/patched/sec_63_vfx.bin work/gp50-v1.1.0/sec_67.bin work/gp50-v1.1.0/dsp_ram   # DSP 40/40
```
Os scripts só escrevem arquivos; **nada é enviado ao pedal**. `tools/gp50tool.py check <imagem>` mostra o que seria gravado sem enviar nada;
`gp50tool.py flash` só deve ser usado com autorização explícita e plano de recuperação (SWD/J7).

### Leitura dos slots de IR/NAM do usuário (só com o aparelho)
```
python3 -I tools/gp50_read_slots.py --dry-run    # imprime os dois quadros de leitura (12 20, 12 24), não envia nada
python3 -I tools/gp50_read_slots.py              # lê as listas e salva work/gp50-v1.1.0/dump/ (o emulador passa a usá-las)
```
Pendente: nunca foi executado num aparelho.

## Estado resumido

- **Emulador:** o app real inicia e desenha a GUI; a linha EFFECT mostra o nome de todos os blocos (biblioteca em `0x1A0000`; CAB e N→S pelas
  listas do DSP, simuladas a partir de `sec_66`). Falta: BT, DSP de áudio, UART, USB, pedal de expressão.
- **VFX:** imagens geradas e validadas só em emulação (`work/release/LEIAME.md`); gravação no pedal e decisões em aberto em `docs/specs/vfx-gp50.md`.
- **Licença:** o decodificador do emulador deriva das tabelas do `nds32le-elf-objdump` (binutils, GPL) e é marcado `GPL-3.0-or-later`
  (`emu/DECODER-NOTES.md`); não é "clean room". O firmware da Valeton não deve ser redistribuído sem permissão.
