# tools/vendor

Copies of the third-party modules the GP-50 tools need, so `tools/` works on its own and in the bundle for the pedal's host:

| File | Origin | Used by |
|---|---|---|
| `gp5_proto.py`, `gp5tool.py`, `htfw.py` | OpenGP5 `tools/` (commit `936bf9f`) | `gp50tool.py` |
| `upload.py`, `transport.py`, `vfxfile.py` | VFX spec repository `tools/` (`GP-150_V1.1.1/vfx-guitar-plugin-spec`) | `gp50_vfx.py` |

Do not edit them here; update them from their origin.
