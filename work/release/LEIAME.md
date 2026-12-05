# GP-50 V1.1.0 + VFX: imagens para gravação (2026-12-04)

**Atualizado em 2026-12-05.** O DSP e o app destas imagens foram gravados no GP-50 e um VFX de teste (`VFX Trem`) foi instalado, apareceu na lista e tocou (`docs/specs/vfx-gp50.md` 5.7). As imagens anteriores tinham um bug no DSP (o retorno de `fw_erase` não é confiável) e foram substituídas. Detalhes de emulação: DSP em Unicorn e app 54/54 no simulador da toolchain Andes. Gravar exige autorização explícita do dono e um caminho de recuperação comprovado (risco R2, `vfx-gp50.md`).

## Arquivos

| Arquivo | Bytes | SHA-256 | Seções |
|---|---|---|---|
| `GP-50 V1.1.0 VFX.bin` | 1.421.577 | `2aa877774e7e31025e90cf96454ffdd8cbabe83b5e6109de2dd4bb1e1f8433e7` | todas as 5: `0x63`*, `0x67`, `0x66`, `0x62`*, `0x65` |
| `GP-50 V1.1.0 VFX (so 0x63+0x62).bin` | 1.018.408 | `0b565eaf87a8bd3f44f24b8be12aa9043e749f00df5661e251df21a1c9ea41ce` | só `0x63`* e `0x62`* |
| original `Valeton GP-50 V1.1.0.bin` | 1.425.393 | `0e14f2b0293be233db3da8dc3573bf9135dddc575992055570842433dadae836` | volta ao firmware de fábrica |

\* alterada. As outras seções são idênticas byte a byte às do original.

Feitas por `tools/build_htfw_gp50.py` a partir do original. O formato é o mesmo: LZO1X-1, flag de compressão 1, cabeçalho igual ao original exceto o tamanho do arquivo, o tamanho descomprimido e (na segunda) o número de seções. Prova do compressor: recomprimir o original a partir das próprias seções dá o arquivo original **byte a byte** (`--selftest`). Cada imagem foi lida de novo pelos dois descompressores (liblzo2 e `tools/lzo1x_decode.py`), com CRC e tamanho de cada seção conferidos.

## O que cada gravação sobrescreve

- **`0x62`, app, flash do controlador a partir de `0x0`** (0x15C6C0 → 0x15D6F8 bytes): 4 trechos (`0x197A6` 2 bytes, `0x46B76`, `0x46C6E` e `0x4C0A6`, 4 bytes cada) e 0x1038 bytes de código novo depois de `0x16C6C0`.
- **`0x63`, firmware do DSP, flash do DSP a partir de `0x4000`** (0xBD38 → 0xC360 bytes): 2 trechos (`0x65D6` 4 bytes, `0x949C` 2 bytes) e 0x628 bytes de código novo depois de `0xFD38`.
- Imagem completa: também regrava `0x67` (biblioteca de módulos do DSP), `0x66` (cabs/Tone Clone de fábrica) e `0x65` (presets de fábrica e biblioteca do app) com o conteúdo **original**. Não se sabe o que o atualizador apaga ao redor de cada seção (mapa 5.6). Pelo que o GP-5 faz, os presets e IRs do usuário não são afetados, mas isso **não foi verificado no GP-50**.
- Slots VFX (flash do DSP `0x80000`–`0xFFFFF`): nenhuma imagem grava ali. Uma atualização que inclua `0x67` pode apagá-los, porque o atualizador talvez apague a faixa inteira.

**As duas seções precisam ir juntas.** Com só o app novo, ele pergunta a lista a um DSP que não conhece o comando `0x3000`, desiste depois de 4 tentativas e continua com as listas de fábrica (simulado, mas o tempo real não foi medido). Com só o DSP novo, o app não pede nada e o pedal funciona como o original.

## Qual usar

- **Imagem completa:** tem o mesmo arranjo do arquivo oficial, por isso é o que o Valeton Suite mais provavelmente aceita.
- **Só `0x63`+`0x62`:** grava menos (R2 recomenda gravar o mínimo) e não toca `0x67`. Mas **não se sabe se o Suite aceita uma imagem parcial** (o OpenGP5 aceita no GP-5).

## Não verificado

- Se o Suite ou o carregador do GP-50 confere algum campo não entendido do cabeçalho: `0x04` (u16, muda entre imagens e não é nenhum CRC testado), `0x06`, `0x20`, `0x23`. Eles foram mantidos do original.
- Se o atualizador aceita `0x63` maior que a original (o limite pelo arranjo é 64 KB; a nova tem 49 KB).
- Tudo que só o pedal mostra: cache, rotinas reais de flash, tempo de gravação de um VFX contra os 5 s da ferramenta, heap livre do app, concorrência entre as tarefas.

## Como gravar (só com autorização)

`tools/gp50tool.py`, ou `work/remote-bundle/` (gerado por `tools/make_bundle.sh`) copiado para a máquina do pedal, com mido instalado:

    python3 -I gp50tool.py status
    python3 -I gp50tool.py check "GP-50 V1.1.0 VFX.bin"
    python3 -I gp50tool.py flash "GP-50 V1.1.0 VFX.bin"            # dsp + app; recusa se o pedal não estiver em modo de atualização
    python3 -I gp50tool.py flash "GP-50 V1.1.0 VFX.bin" --allow-loader-jump   # deixa enviar 11 6F
    python3 -I gp50tool.py vfx-info                                 # depois: só o app com o patch responde

O gravador é o `gp5tool.flash()` do OpenGP5 sem mudança no protocolo. O protocolo de atualização (11 60/61/6E, 19 bytes por pacote) **não foi verificado no GP-50**: só o framing e a consulta `12 30` foram. Testado contra o pedal falso do OpenGP5 (11/11, `tools/test_gp50tool.py`), com o OpenGP5 `936bf9f`. Só reconhece portas `GP-50`; o nome da porta do carregador do GP-50 não é conhecido.

## Recuperação

Antes de gravar, comprove o caminho de volta: o `.bin` original pelo Suite e o carregador de fábrica, ambos ainda não testados no GP-50, ou J7/SWD. O app patchado só intercepta quadros `F0 7F`, então o modo de atualização do Valeton passa pelo código original. Mesmo assim, **não envie `11 6F`** sem autorização.
