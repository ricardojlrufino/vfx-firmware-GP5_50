# Núcleo NDS32 do GP-50

Biblioteca C e wrapper ctypes para executar funções do app V1.1.0. A implementação é parcial: não executa o boot completo.

```
make -C emu
make -C emu test
make -C emu sanitize
PYTHONDONTWRITEBYTECODE=1 python3 emu/benchmark.py
```

`make` passa com `-Wall -Wextra -Werror`. **`make test` retorna falha** por 342 registros de decodificação ainda sem suporte; os testes de execução passam. Resultados completos: `validation-summary.json`, `tests/build/report.json`, `tests/build/decode-mismatches.jsonl` e `tests/build/decode-mnemonic-coverage.json`. A toolchain padrão está no caminho relativo da especificação; `ANDES_PREFIX` permite substituí-la. Artefatos temporários ficam em `tests/build/`.

## API

Veja `nds32.h`: `nds32_create/destroy`, `map/map_mmio`, `read/write`, `add_hook`, `set_stop/set_trace`, `step/run`, `raise_irq`. O estado contém `r[32]` (`fp=28`, `gp=29`, `lp=30`, `sp=31`), `pc`, `sr[1024]`, `fd[32]` em bits brutos, `fcsr`, `instructions`, `status` e `error`. `nds32_decode` é declarado em `decode.h`.

No Python, `from nds32 import CPU, decode`. `CPU` aceita `with`; expõe `.r/.sr/.fd/.fcsr/.pc`, `.map(addr,size,rom=False,data=None)`, `.map_mmio(addr,size,read,write)`, `.read(addr,size)`, `.write(addr,size,value)`, `.read_bytes/.write_bytes`, `.hook(addr,callback)`, `.trace(callback)`, `.stop(addr)`, `.step()` e `.run(max_instr)`. `decode(pc,bytes)` retorna mnemônico, operandos, tamanho, opcode e suporte. Arrays perdem validade ao destruir a CPU; uma CPU não deve ser acessada concorrentemente.

MMIO recebe endereço absoluto e tamanho em bytes. Hooks podem alterar registradores, memória e PC; mantendo o PC original, retornam por LP. Cada hook conta como uma instrução. Callbacks Python são mantidos vivos e suas exceções são propagadas ao chamador. O núcleo não aloca por instrução; trace é opcional.

`run` retorna 0 ao esgotar o orçamento, 1 no endereço de parada, 2 em instrução desconhecida/sem execução implementada, 3 em falha de memória e 5 em falha aritmética. Inspecione `.error`; `.status=0` permite continuar explicitamente. Instrução desconhecida informa PC/bytes, mantém PC e não incrementa contador. Operações múltiplas podem deixar efeitos parciais em falhas. `raise_irq(n)` marca `irq_pending` e retorna 4, sem entregar interrupção nem alterar o status de execução; `vector_base` é reservado.

## Validação

| Verificação | Passou | Falhou / sem suporte |
|---|---:|---:|
| API | 16 | 0 |
| Diferenciais contra Andes `run` | 13 | 0 |
| Firmware: memset + seis snprintf | 7 | 0 |
| Decodificação reconhecida pelo objdump | 415.920 | 342 |
| Divergências em decodificações suportadas | — | 0 |
| ASan/UBSan: chamadas do decodificador | 1.163.840 | 0 |

Os diferenciais comparam 416 valores de registradores e 624 bytes de memória; incluem FP double por auxiliares C **e** instruções `faddd/fsubd/fmuld/fdivd`. Snprintf cobre literal, truncamento, tamanho zero, `%d`, `%u/%x` e `%s`. Os 37.041 registros desconhecidos no objdump são todos rejeitados. Há correspondência em pelo menos uma ocorrência de 412 dos 484 nomes reconhecidos; 81 nomes têm alguma ocorrência sem suporte. Outros 92.662 bytes do binário não aparecem nas linhas de instrução da desmontagem.

## Semântica e limites

Instruções têm bytes em ordem big endian; bit alto do primeiro byte indica 16 bits. Dados são little endian. Regiões não se sobrepõem; stores em ROM e acessos sem mapa falham. Dados desalinhados são permitidos e testados no simulador, sem confirmação no hardware; instruções exigem alinhamento de dois bytes.

Conferido no simulador: quociente prevalece quando destinos de `divr` coincidem; locais de `push25` ficam abaixo dos registradores salvos; `fexti33 #n` extrai `n+1` bits; `bmski33` produz `1<<n`; `x11b33` extrai 11 bits; `beqc/bnec` usam imediato com sinal. GP usa offsets de 19/18/17 bits para byte/halfword/word. Pares inteiros guardam a metade baixa no registrador menor; `fs[2*n]` é a metade alta de `fd[n]`. `fcpysd` usa magnitude do primeiro operando e sinal do segundo.

Sem cobertura completa: EX9/IFC, DSP de áudio, `lmwzb/smwzb`, efeitos de sistema/MMU/cache, exceções, `iret/syscall/trap`, arredondamento/flags/NaNs/denormais da FPU. `mfsr/mtsr` são armazenamento plano. **Zero** execuções em hardware, boots completos, modelos de periféricos ou testes de entrega de IRQ. O laço sintético de 5 milhões de `j8` mediu 78,6 milhões de instruções/s; não representa o boot.

Entrada e assinatura: `firmware-input.json`. Proveniência e licença GPL-3.0-or-later dos metadados do decodificador: `DECODER-NOTES.md`. Versões incompatíveis encontradas durante a integração foram preservadas em `integration-backup/`; não participam do build.
