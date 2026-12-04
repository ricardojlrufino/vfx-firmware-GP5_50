# Tarefa: interpretador NDS32 para o emulador do GP-50

Contexto: queremos rodar o app do Valeton GP-50 (CPU Andes NDS32, V3S, little-endian) num emulador no PC, para ver o display (160x128, LVGL) e acionar botões. Leia `docs/specs/gp50-gui-emulator.md` (achados) e `docs/specs/gp50-firmware-map.md` seção 1 (mapa de endereços). Esta tarefa é só o **núcleo da CPU**; o boot completo e os periféricos vêm depois.

## Entradas
- Código do app: `work/gp50-v1.1.0/sec_62.bin`. Endereço da CPU = `0x10000` + offset no arquivo (linkado em `0x10000`). Assinatura `0xB0BEBDC9` no offset `0xC0`.
- Desmontagem de referência (objdump da Andes, **sem** somar `0x10000`): `work/gp50-v1.1.0/sec_62.dis` (455.950 linhas).
- Toolchain: `../frost-work/toolchains/andes/v3s/nds32le-elf-mculib-v3s/bin/nds32le-elf-{gcc,as,ld,objdump,run}`. O `nds32le-elf-run` é o simulador de referência (use-o para validar).
- O firmware usa instruções de 16 e 32 bits misturadas (bit 31 da primeira meia-palavra = 0 → 32 bits? confirme na ISA), `push25`/`pop25`, `jr5`/`ret5`, `lmw`/`smw`, `maddr32`, `abs`, `add_slli`/`or_slli`, `bnec`/`beqc`, gp-relativo (`lwi.gp`, `addi.gp`), **ponto flutuante de dupla precisão** (`fmfdr`, `fmtdr`, `fcpysd`; registradores `fd0…`), possivelmente `ex9.it` e instruções de sistema (`mfsr`/`mtsr`, `iret`, `syscall`). Faça a lista real a partir do `.dis`.

## Entrega (tudo em `emu/`, nada fora)
1. **Núcleo em C** (`emu/nds32.c`, `emu/nds32.h`), sem dependências além da libc, compilável com `gcc` do host como biblioteca compartilhada (`emu/libnds32.so`). Pontos obrigatórios da API:
   - criar/destruir CPU; registradores `r0…r31` (`gp`=r29, `fp`=r28, `lp`=r30, `sp`=r31), `pc`, registradores de sistema usados, FPU.
   - memória: mapa de regiões RAM/ROM plano e **callbacks de MMIO** (`read(addr,size)` / `write(addr,size,val)`) por faixa de endereços (o GPIO fica em `0x40010000`, ver docs).
   - **ganchos de código**: registrar um callback em um endereço de função; quando o `pc` chega lá, o callback roda (pode ler/escrever registradores e memória) e a execução continua em `lp` (ou onde o callback mandar). É assim que vamos desviar `malloc`, FreeRTOS, `0x40786` (flush do LVGL) etc.
   - `run(max_instr)`, `step()`, parada por endereço, contagem de instruções, **trace opcional** (pc, opcode, mnemônico) para depuração, parada clara em instrução desconhecida (imprime pc e bytes, nunca segue em silêncio).
   - interrupções e exceções: só o necessário para um futuro tick (`raise_irq(n)`, vetores); pode ficar como esqueleto documentado.
2. **Wrapper Python** `emu/nds32.py` (ctypes) com a mesma API.
3. **Testes** em `emu/tests/`:
   - **Decodificação:** para cada instrução do `sec_62.dis`, o decodificador próprio deve concordar com o objdump (mnemônico, operandos, tamanho). Relate cobertura e as divergências.
   - **Execução diferencial:** compile programas pequenos com o gcc da Andes (aritmética, desvios, laços, `lmw/smw`, `push25/pop25`, acessos gp-relativos, double FP, divisão/multiplicação, load/store com sinal e sem sinal, desalinhado se o hardware permitir) e rode no `nds32le-elf-run` e no seu núcleo; compare registradores finais e memória. Automatize com um `Makefile` ou script (`make test`).
   - **Smoke no firmware real:** carregue `sec_62.bin` em `0x10000` e execute funções puras sem periféricos (ex.: `FUN_000d0c6c`, o memset em `0xd0c6c`, e `FUN_000d0d3c`, o snprintf em `0xd0d3c`) chamando-as via o wrapper; confira o resultado.
4. `emu/README.md` curto: como compilar, a API, o que foi validado, o que ficou sem suporte.

## Regras
- Escreva **só dentro de `emu/`**. Não altere `docs/`, `tools/`, `patch/`, `work/` nem a toolchain. Não faça commit nem use git (o dono do repo comita).
- Trate `sec_62.bin`/`sec_62.dis` como somente leitura. Sem rede.
- Desempenho importa (o firmware vai rodar milhões de instruções por segundo no boot): decodifique com tabela/switch, não com busca linear; evite alocação por instrução.
- Não invente semântica: onde a ISA for ambígua, confira com o `nds32le-elf-run` e anote a decisão no README.
- Ao final, diga exatamente o que passou, o que falhou e o que não foi coberto, com números.
