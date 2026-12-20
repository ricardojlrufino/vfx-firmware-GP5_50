# tools/vendor

Copies of the third-party modules the GP-50 tools need, so `tools/` works on its own and in the bundle for the pedal's host:

| File | Origin | Used by |
|---|---|---|
| `gp5_proto.py`, `gp5tool.py`, `htfw.py` | OpenGP5 `tools/` (commit `936bf9f`) | `gp50tool.py` |
| `test_gp5tool.py` | OpenGP5 `tools/` (commit `936bf9f`): the fake pedal used by `tools/test_gp50tool.py` | `test_gp50tool.py` |

License: `LICENSE-OpenGP5` (MIT, a copy of the origin's license).

The VFX spec tools (`upload.py`, `transport.py`, `vfxfile.py`) are not copied here: the VFX spec repository is a reference,
downloaded separately; `gp50_vfx.py` and the VFX tests take its `tools/` folder from `VFX_SPEC_TOOLS`.

Do not edit them here; update them from their origin.
