#!/usr/bin/env python3
"""Install and list VFX effects on a GP-50 running the VFX patch (spec/08 transport over USB-MIDI).

    gp50_vfx.py list                          what the 8 slots hold (read only)
    gp50_vfx.py modlist                       the pedal's MOD list (0x1001), to see an installed VFX
    gp50_vfx.py install FILE.vfx --slot N [--yes]

It is the spec repository's tools/upload.py with what the GP-50 needs, all measured on the pedal (vfx-gp50.md 5.7):
  - frames of at most 44 bytes (CHUNK 16): the app loses longer ones that cross a USB-MIDI transfer (48 bytes);
  - a slot is only overwritten with --yes: slots 2-8 hold data that is neither erased nor a VFX (their use is not
    known), and an install erases the 4 KB sectors it uses;
  - a message that is not acknowledged is sent again (the receiver drops out-of-order frames, so a repeat is safe);
  - a refused write shows where it failed (the app's reply carries the phase and the DSP's status);
  - there is no restart command (0x1002 is not in the app): the pedal must be powered off and on to list the effect.

Needs the tools/ folder of the VFX spec repository (https://github.com/ricardojlrufino/vfx-guitar-plugin-spec), a
reference download that is not part of this repository: set VFX_SPEC_TOOLS to it (upload.py, transport.py, vfxfile.py).
Needs mido and python-rtmidi. Run as `python3 -I gp50_vfx.py ...`.
"""
import argparse
import os
import struct
import sys

SPEC = os.environ.get('VFX_SPEC_TOOLS', '')
if not os.path.isfile(os.path.join(SPEC, 'transport.py')):
    sys.exit('gp50_vfx.py needs the tools/ folder of the VFX spec repository (a reference, not in this repository):\n'
             '  git clone https://github.com/ricardojlrufino/vfx-guitar-plugin-spec.git\n'
             '  VFX_SPEC_TOOLS=<clone>/tools python3 -I gp50_vfx.py ...')
sys.path.insert(0, SPEC)
import transport                                     # noqa: E402
import upload                                        # noqa: E402
import vfxfile                                       # noqa: E402

transport.CHUNK = 16                                 # frames <= 44 bytes: see the module docstring
PHASES = {1: 'erase', 2: 'program', 3: 'check'}
TRIES = 3


def ask(link, msg, cmd):
    for n in range(TRIES):
        try:
            return link.ask(msg, cmd)
        except RuntimeError as e:
            if 'did not acknowledge' not in str(e) or n == TRIES - 1:
                raise
            print('no acknowledgement, sending again (%d/%d)' % (n + 2, TRIES), file=sys.stderr)


def slot_kind(s):
    if s['empty']:
        return 'empty'
    return 'VFX %s %s' % (s['id'], s['name']) if s['name'] else 'other data (not erased, not a VFX)'


def cmd_list(link):
    pedal = transport.parse_info(ask(link, transport.info_request(), transport.CMD_INFO))
    print('%s, ABI %d' % (pedal['target'], pedal['abi']))
    for s in pedal['slots']:
        print('%3d  %6d bytes  %s' % (s['slot'], s['max_bytes'], slot_kind(s)))


def cmd_modlist(link, block):
    i = 0
    while True:
        r = transport.parse_query(ask(link, transport.query_request(block, i), transport.CMD_QUERY), 'gp50')
        m = r['manifest']
        if m is None:
            break
        print('%2d  %-12s %s%s' % (i, m['name'], m['id'], '  (VFX)' if r['installed'] else ''))
        i += 1
        if i >= r['count']:
            break


def cmd_install(link, path, slot, yes):
    with open(path, 'rb') as f:
        doc = vfxfile.load(f.read(vfxfile.MAX_FILE + 1))
    pedal = transport.parse_info(ask(link, transport.info_request(), transport.CMD_INFO))
    manifest, container = vfxfile.select(doc, pedal['target'], pedal['abi'])
    where = next((s for s in pedal['slots'] if s['slot'] == slot), None)
    if where is None:
        raise RuntimeError('the pedal has no slot %d' % slot)
    if len(container) > where['max_bytes']:
        raise RuntimeError('%d bytes, slot %d takes %d' % (len(container), slot, where['max_bytes']))
    if not where['empty'] and not yes:
        raise RuntimeError('slot %d holds %s: nothing written (--yes erases it)' % (slot, slot_kind(where)))
    args = ask(link, transport.write_request(slot, container), transport.CMD_WRITE)
    status, got = transport.write_reply(args)
    if status:
        why = transport.STATUS[status] if status < len(transport.STATUS) else 'unknown'
        extra = ''
        if len(args) >= 8:
            phase, dsp = struct.unpack_from('<HH', args, 4)
            if phase:
                extra = ' (%s, DSP status %s)' % (PHASES.get(phase, phase), 'none' if dsp == 0xFF else dsp)
        raise RuntimeError('the pedal refused the effect: %s%s' % (why, extra))
    print('stored %s in slot %d; power the pedal off and on to list it' % (manifest['name'], slot))


def main():
    ap = argparse.ArgumentParser(description=__doc__, formatter_class=argparse.RawDescriptionHelpFormatter)
    ap.add_argument('--port', default='GP-50')
    sub = ap.add_subparsers(dest='cmd', required=True)
    sub.add_parser('list')
    m = sub.add_parser('modlist')
    m.add_argument('--block', default='mod')
    i = sub.add_parser('install')
    i.add_argument('file')
    i.add_argument('--slot', type=int, required=True)
    i.add_argument('--yes', action='store_true')
    a = ap.parse_args()
    try:
        link = upload.Link(upload.Midi(a.port), timeout=20.0 if a.cmd == 'install' else 5.0)
        if a.cmd == 'list':
            cmd_list(link)
        elif a.cmd == 'modlist':
            cmd_modlist(link, a.block)
        else:
            cmd_install(link, a.file, a.slot, a.yes)
    except (vfxfile.BadFile, RuntimeError, OSError, ImportError) as e:
        print('error: %s' % e, file=sys.stderr)
        return 1
    return 0


if __name__ == '__main__':
    sys.exit(main())
