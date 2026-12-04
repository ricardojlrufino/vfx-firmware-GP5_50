# Continuar: gravar o VFX no Valeton GP-50 (Trilha A, Fase 5)

Pasta de trabalho: `/media/ricardo/Work/Testes/Matribox1_WebController/Fw_RevEng/GP-5-50/GP50`. Leia primeiro `docs/specs/vfx-gp50.md` (plano; R1 resolvido, R2 aberto) e, em `docs/specs/gp50-firmware-map.md`, as seções 4.8, 4.9, 5.5–5.7 e o item 7. Depois leia `work/release/LEIAME.md` (imagens, hashes, o que cada gravação sobrescreve). Spec VFX: `/media/ricardo/Work/Testes/Matribox1_WebController/Fw_RevEng/GP-150_V1.1.1/vfx-guitar-plugin-spec/` (`AGENT.md`, `LESSONS.md`).

## Regras (do dono, valem sempre)
- **Nenhuma gravação no pedal sem autorização explícita do dono, dada nesta sessão, e sem dizer antes o que será sobrescrito.** A autorização de 2026-12-04 foi suspensa pelo próprio dono ("aguarde para fazer o flash"): **peça de novo antes de gravar.**
- **Não enviar `11 6F`** (salta para o carregador) sem autorização específica. O `gp50tool.py` só o envia com `--allow-loader-jump`.
- Separar verificado e não verificado; não reutilizar endereços de outro firmware; Python sobre dados do firmware com `-I`; lições novas em `LESSONS.md`, mostradas ao dono antes de publicar; achados no mapa.
- Não atualizar este prompt por conta própria: só quando o dono pedir.

## Estado (2026-12-04)
- **Imagens prontas** em `work/release/`, feitas por `tools/build_htfw_gp50.py` (LZO1X-1; recomprimir o original dá o arquivo byte a byte igual, `--selftest`):
  - `GP-50 V1.1.0 VFX.bin` (sha256 `888cbd7a…ca7677`): todas as 5 seções, `0x63` e `0x62` trocadas;
  - `GP-50 V1.1.0 VFX (so 0x63+0x62).bin` (`283ecb79…18b3bd`);
  - volta: `Valeton GP-50 V1.1.0.bin` (`0e14f2b0…`).
- **Testes, sobre os mesmos bytes das imagens:**
  - DSP 40/40: `work/.venv/bin/python -I tools/emu_dsp_vfx.py work/patched/sec_63_vfx.bin work/gp50-v1.1.0/sec_67.bin work/gp50-v1.1.0/dsp_ram`;
  - app 54/54: `tools/sim_app_vfx.sh`;
  - gravador 9/9: `python3 -I tools/test_gp50tool.py`.
  - Rebuild: `patch/dsp/build.sh`, `patch/app/build.sh` e depois `build_htfw_gp50.py`.
- **Gravador `tools/gp50tool.py`:** é o `gp5tool.py` do OpenGP5 adaptado; o protocolo, as esperas e as tentativas são o próprio `gp5tool.flash()`, sem mudança. Ele acrescenta:
  - aceita só as 3 imagens conhecidas (por hash) e confere as seções;
  - seções padrão `dsp,app`;
  - sem `--allow-loader-jump`, recusa se o pedal não estiver em modo de atualização;
  - pede que se digite `GRAVAR`;
  - registra cada quadro em `work/flash-logs/`;
  - `vfx-info` (comando `0x1003`, só leitura) confere o patch depois.
  - **Usa mido** (`pip install mido python-rtmidi` na máquina remota; o dono vai instalar).
- **Pacote para a máquina remota:** `work/remote-bundle/`, com o gravador, `gp5tool.py`, `gp5_proto.py`, `htfw.py`, o leitor LZO, as 3 imagens e `SHA256SUMS`.

## Ambiente
- Pedal em `ssh <pedal-host>` (via `a tunnel`; em 2026-12-04 o túnel respondia `websocket: bad handshake`). Porta `hw:2,0,0`, `GP-50 MIDI 1`. Antes do flash, só leitura.

## Próximos passos
1. Conferir o túnel SSH (`ssh <pedal-host> hostname`) e se o mido está instalado lá (`python3 -c "import mido, rtmidi"`).
2. Copiar `work/remote-bundle/` para a máquina remota (por exemplo `~/gp50-flash/`) e conferir `sha256sum -c SHA256SUMS`.
3. Só leitura, lá:
   - `python3 -I gp50tool.py status`: o esperado é "stock firmware", resposta `11 30 01 00`;
   - `python3 -I gp50tool.py check "GP-50 V1.1.0 VFX.bin"`;
   - `python3 -I gp50tool.py vfx-info`: com o firmware original, o esperado é "No answer".
4. **Antes de pedir a autorização, levantar o caminho de volta** (hoje nenhum foi testado no GP-50):
   - como entrar em modo de atualização pelos botões: não achado no manual; o GP-5 usa footswitch + PARA, o GP-100 usa os 2 footswitches + PARA, o GP-200 entra ligando com o USB conectado; nada disso foi confirmado no GP-50;
   - o nome da porta MIDI em modo de atualização;
   - se o Suite regrava o `.bin` original;
   - J7/SWD.
   - Riscos: R2 (atualizador do DSP trava; `../OpenGP5/docs/platform/dsp-updater-fault.md`) e não se saber o que o carregador apaga em volta de cada seção.
5. Com autorização explícita, dizendo o que é sobrescrito:
   - `0x63` = flash do DSP a partir de `0x4000`, 50.016 bytes;
   - `0x62` = flash do controlador a partir de `0x10000`, 1.431.288 bytes;
   - comando: `python3 -I gp50tool.py flash "GP-50 V1.1.0 VFX.bin"`, com `--allow-loader-jump` só se o dono autorizar o `11 6F`.
   - Duração esperada: ≈ 78 mil pacotes com ACK, provavelmente dezenas de minutos (não medido no GP-50).
   - Não desconectar.
6. Depois:
   - `gp50tool.py status` e `gp50tool.py vfx-info`;
   - o pedal toca? (o dono confere);
   - instalar um VFX de teste com a ferramenta do spec (`tools/upload.py` do repositório do spec; o tempo de gravação pode passar dos 5 s de espera da ferramenta, risco anotado no mapa 4.9);
   - registrar tudo no mapa e no `vfx-gp50.md`, separando o que foi verificado no pedal.
7. Se der errado: guardar o log, não repetir às cegas, e voltar ao original:
   - `gp50tool.py flash "Valeton GP-50 V1.1.0.bin" --sections all`, ou só `dsp,app`;
   - e então o caminho de recuperação levantado no passo 4.
