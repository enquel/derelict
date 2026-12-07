#!/usr/bin/env python3
# SPDX-License-Identifier: GPL-3.0-only
"""Complete FM-1 backup over USB-MIDI: a Python port of Felucca's web/fm1backup.js captureBackup.
Writes the same felucca-backup JSON the web editor's "Restore backup" accepts. Read-only on the device.

  fm1_backup.py OUT.json [--port NAME]
"""
import argparse, base64, datetime, json, sys, time, zlib
import mido

HDR = [0x7D, 0x46, 0x4C]
LIST, GET, INFO = 65, 66, 1
CHUNK = 256
IDS = [[0, 1, 2, 3, 4, 5, 6, 7, 8, 9, 32, 33, 34]]
IDS.append([i for i in IDS[0] if i != 9])
IDS.append([i for i in IDS[1] if i != 8])
ERR = {1: "Invalid archive object", 2: "Archive data failed validation", 3: "Stop playback first",
       4: "Flash write failed", 5: "Start a fresh backup"}


def u32(n): return [(n >> (i * 7)) & (15 if i == 4 else 127) for i in range(5)]


def r32(a, off=0):
    if len(a) < off + 5 or a[off + 4] > 15: raise ValueError("Invalid archive number")
    return a[off] | a[off + 1] << 7 | a[off + 2] << 14 | a[off + 3] << 21 | a[off + 4] << 28


def unpack(a, size):
    out, i = bytearray(), 0
    while len(out) < size:
        n = min(7, size - len(out)); mask = a[i]; i += 1
        if mask >> n: raise ValueError("Invalid archive bytes")
        for k in range(n):
            out.append(a[i] | ((mask >> k) & 1) << 7); i += 1
    if i != len(a): raise ValueError("Trailing archive bytes")
    return bytes(out)


def check(rc):
    if rc: raise RuntimeError(ERR.get(rc, f"Archive error {rc}"))


class Dev:
    def __init__(self, name):
        self.i = mido.open_input(name)
        key = name.rsplit(' ', 1)[0].lower()
        self.o = mido.open_output(next(n for n in mido.get_output_names() if key in n.lower()))

    def req(self, cmd, args, timeout, retries=0):
        for attempt in range(retries + 1):
            for _ in self.i.iter_pending(): pass
            self.o.send(mido.Message("sysex", data=HDR + [cmd] + args))
            end = time.time() + timeout
            while time.time() < end:
                m = self.i.poll()
                if m is None: time.sleep(0.001); continue
                d = list(m.data) if m.type == "sysex" else []
                if d[:3] == HDR and len(d) > 3 and d[3] == cmd: return d[4:]
        raise TimeoutError(f"no reply to cmd {cmd}")


def main():
    ap = argparse.ArgumentParser(); ap.add_argument("out"); ap.add_argument("--port", default="Felucca")
    a = ap.parse_args()
    names = [n for n in mido.get_input_names() if a.port.lower() in n.lower()]
    if not names: sys.exit("FM-1 not found; ports: " + ", ".join(mido.get_input_names()))
    dev = Dev(names[0])
    m = dev.req(LIST, [], 3.0)
    if m[0] != 1: raise RuntimeError("Unsupported archive protocol")
    check(m[1])
    ids = next((x for x in IDS if len(x) == m[2]), None)
    if not ids or len(m) != 3 + m[2] * 11: raise RuntimeError("Incomplete archive manifest")
    manifest = []
    for k, oid in enumerate(ids):
        p = 3 + k * 11
        if m[p] != oid: raise RuntimeError("Unexpected archive object")
        manifest.append((oid, r32(m, p + 1), r32(m, p + 6)))
    objects = []
    for oid, size, crc in manifest:
        buf = bytearray()
        for off in range(0, size, CHUNK):
            n = min(CHUNK, size - off)
            r = dev.req(GET, [oid] + u32(off) + [n & 127, n >> 7], 1.0, retries=1)
            check(r[1])
            if r[0] != oid or r32(r, 2) != off or (r[7] | r[8] << 7) != n: raise RuntimeError("Unexpected backup reply")
            buf += unpack(r[9:], n)
        if zlib.crc32(bytes(buf)) != crc: raise RuntimeError(f"object {oid} changed during backup; stop playback, retry")
        objects.append({"id": oid, "size": size, "crc": crc, "data": base64.b64encode(bytes(buf)).decode()})
        print(f"object {oid}: {size} B ok")
    if not objects[0]["size"] or not objects[1]["size"]: raise RuntimeError("missing current music or settings")
    f = {"format": "felucca-backup", "version": 1, "firmware": "felucca",
         "created": datetime.datetime.now(datetime.timezone.utc).isoformat().replace("+00:00", "Z"), "objects": objects}
    with open(a.out, "w") as fh: json.dump(f, fh)
    print(f"saved {a.out}: {sum(o['size'] for o in objects)} B in {len(objects)} objects")


if __name__ == "__main__":
    main()
