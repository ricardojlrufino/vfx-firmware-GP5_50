# tools/vendor

Copies of the third-party modules the GP-50 tools need, so `tools/` works on its own and in the bundle for the pedal's host:

| File | Origin | Used by |
|---|---|---|
| `gp5_proto.py`, `gp5tool.py`, `htfw.py` | OpenGP5 `tools/` (commit `936bf9f`) | `gp50tool.py` |
| `test_gp5tool.py` | OpenGP5 `tools/` (commit `936bf9f`): the fake pedal used by `tools/test_gp50tool.py` | `test_gp50tool.py` |
| `upload.py`, `transport.py`, `vfxfile.py` | VFX spec repository `tools/` (`GP-150_V1.1.1/vfx-guitar-plugin-spec`) | `gp50_vfx.py` |

Licenses: `LICENSE-OpenGP5` and `LICENSE-vfx-guitar-plugin-spec` (MIT, the copies of their origin's license).

Do not edit them here; update them from their origin.
