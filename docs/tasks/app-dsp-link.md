# Tarefa: ligar o APP (NDS32) ao DSP (Cortex-M4F) no emulador

**Estado: planejada, não implementada.** Escrita em 2026-12-04, depois do mapa de memória do DSP (`docs/specs/dsp-memmap.md`).
Nada aqui foi medido no aparelho.

## Objetivo
Hoje o emulador web/Tk roda só o APP (`sec_62.bin`). O link com o DSP é respondido por hooks em Python (`0x1574e`, `0x4692c`,
`0x4699c`), e as listas de CAB (ids 0–40) e Tone Clone (ids 0–79) saem do `sec_66.bin` por hooks nos tratadores `0x19c9a` / `0x1a052`.
O DSP é testado à parte, em `tools/emu_dsp_vfx.py` (Unicorn), chamando funções soltas.

Meta: o APP faz os pedidos pelo link e **o firmware do DSP responde** (despachante `FUN_00006448`, com o patch VFX), sem áudio.
Resultado esperado: a interface mostra o que o DSP realmente informa (inclusive módulos VFX instalados) e dá para testar o fluxo
VFX de ponta a ponta: listar, selecionar, instalar em slot, conferir.

## Fora do escopo
- Áudio, I2S, DMA, interrupções do DSP, temporização, cache.
- Bluetooth, USB e o `MainApp` completo do APP (hoje pulado por `Machine.boot_gui()`).
- Rodar o reset real do DSP (as tarefas dele). O DSP continua chamado por função, como no `emu_dsp_vfx.py`.

## Ponto de partida (o que já existe)
- `emu/run_app.py`: `Machine.boot_gui()`, hooks HLE do link e das listas; `emu/viewer.py` (Tk) e `emu/webui.py` + `emu/webui/`.
- `tools/emu_dsp_vfx.py`: classe `Emu` (Unicorn), malloc/flash/reply em stub, `F_DISPATCH = 0x6448` recebe um quadro e responde por `F_REPLY = 0x8D10`; `frame(cmd, data)` monta o quadro (CRC-8 poly 7, `u16` tamanho, `u8` 1, `u16 cmd`, `u16 len`, dados).
- `tools/dsp_memmap.py`: seleção de módulo (`FUN_00005328`), chamada com mais de 4 argumentos (`call7`), janelas e companheiro do bloco 10.
- Comandos de link já exercitados no DSP: `0x3000` (lista VFX, check, apagar, escrever, ler slot).

## Passos

### 1. Mapear o lado do APP (só leitura, sem código novo)
- Funções que o APP chama para falar com o DSP: `0x4692c`, `0x4699c`, `0x1574e` e a camada de framing que as usa.
- Tabela de comandos e respostas que o APP espera: no mínimo `0x2002` (lista de cabs, `0x19990`), `0x7002` (lista de Tone Clone, `0x19d42`), seleção de efeito/parâmetro e `0x3000`.
- Formato do quadro do APP vs. o do DSP (`frame()` acima): conferir se são o mesmo.
- Resultado: tabela "comando → quem chama → o que o APP faz com a resposta" em `docs/specs/gp50-firmware-map.md`.

### 2. Ponte em Python entre as duas máquinas
- Um objeto `DspLink` com a instância do DSP (`Emu`) e uma fila de respostas.
- Hook de envio do APP: lê o quadro da memória do APP, entrega ao DSP (`mu.mem_write` + `call(F_DISPATCH, buf, len)`), recolhe `Emu.replies`.
- Entrega da resposta ao APP: gravar onde o tratador real de resposta gravaria (como já fazem os hooks de cabs/Tone Clone), ou chamar o tratador do APP com o quadro.
- Manter os hooks HLE atuais como **modo de reserva**, escolhido por opção, para comparar as duas respostas.

### 3. Estado inicial do DSP
- Carregar `sec_63_vfx.bin` (patchado), `sec_67.bin` e `work/gp50-v1.1.0/dsp_ram/` como em `emu_dsp_vfx.py`.
- Rodar `FUN_000065d0` (carga da biblioteca) uma vez no boot; opcionalmente slots VFX de uma pasta (`SLOT_BASE = 0x80000`).
- Trocar o malloc de stub pelo tamanho real `(n+11)&~7` (já feito em `dsp_memmap.py`).

### 4. Listas e seleção vindas do DSP
- Substituir, atrás da opção, os hooks de cabs/Tone Clone por respostas do DSP e comparar com o conteúdo atual (devem coincidir para os efeitos de fábrica).
- Seleção de efeito: o APP pede, o DSP executa `FUN_00005328` (no reverb, com o motor do bloco 10 na janela companheira).
- Módulos VFX: aparecem na lista do bloco certo, com id e nome.

### 5. Validação
- Sem VFX: a interface fica igual à de hoje (captura PNG antes/depois com `run_app.py --gui --png`).
- Com os slots de teste de `emu_dsp_vfx.py` (ids `0x7F000002`, `0x7F000005` no MOD; `0x7F000001` no bloco 7): listas mostram os módulos e a ordem por id.
- Slot com CRC errado, alvo errado e módulo grande demais: o DSP recusa, e o APP mostra o erro sem travar.
- Rodar `emu/` `make test` e `tools/emu_dsp_vfx.py` (hoje 40/40) sem regressão.

## Riscos e dúvidas em aberto
- O APP pode depender de **temporização** do link (espera de resposta com timeout, ACK, retransmissão). Se sim, a ponte precisa responder dentro do mesmo "tick" ou simular o atraso.
- O `MainApp` real, hoje pulado, é o dono do link; pode haver estado (por exemplo, `+0x17B` por bloco, que escolhe o módulo do bloco 10) que o `boot_gui()` não inicializa.
- O DSP chamado por função pode precisar de mais stubs (flash, outros comandos) do que `emu_dsp_vfx.py` já tem.
- Ordem de bytes e tamanho do quadro: `emu_dsp_vfx.py` usa o formato do DSP; falta provar que o APP usa o mesmo.
- A medição de memória do DSP é só do firmware emulado, sem comparação com o aparelho.

## Critério de pronto
Com a opção ligada, a web UI mostra CAB, Tone Clone e módulos VFX respondidos pelo firmware do DSP, a opção desligada reproduz o
comportamento atual, e os testes do emulador e do DSP passam.

## Relacionado
- `docs/specs/dsp-memmap.md` (janelas, heap, bloco 8 + bloco 10).
- `docs/specs/gp50-gui-emulator.md` (hooks HLE atuais, seção do link do DSP).
- `docs/specs/vfx-gp50.md` (comandos `0x3000` e plano dos slots VFX).
