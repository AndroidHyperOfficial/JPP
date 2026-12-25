#!/usr/bin/env bash
set -euo pipefail
if [ $# -lt 1 ]; then
    echo "Usage: bash tools/port_all_se.sh <file.jar | class_dir | java_src_dir | --test>"
    exit 1
fi
if [ "$1" = "--test" ]; then
    TMPD="$(mktemp -d "./.jpp_cat_XXXXXX")"
    trap 'rm -rf "$TMPD"' EXIT
    python3 - "$TMPD/FastOps.class" <<'PYT'
import struct, sys
def u16(v): return struct.pack(">H", v)
def u32(v): return struct.pack(">I", v)
def utf(s): b = s.encode(); return b"\x01" + u16(len(b)) + b
cp = [
    utf("math/FastOps"), b"\x07" + u16(1),
    utf("java/lang/Object"), b"\x07" + u16(3),
    utf("square"), utf("(I)I"), utf("Code"),
    utf("add3"), utf("(III)I"),
]
bc1 = bytes([0x1A, 0x1A, 0x68, 0xAC])             # iload_0; iload_0; imul; ireturn
bc2 = bytes([0x1A, 0x1B, 0x60, 0x1C, 0x60, 0xAC]) # iload_0; iload_1; iadd; iload_2; iadd; ireturn
def meth(ni, di, ml, bc):
    attr = u16(2) + u16(ml) + u32(len(bc)) + bc + u16(0) + u16(0)
    return u16(0x0009) + u16(ni) + u16(di) + u16(1) + u16(7) + u32(len(attr)) + attr
data = (b"\xCA\xFE\xBA\xBE" + u16(0) + u16(52) + u16(len(cp) + 1) + b"".join(cp) +
        u16(0x0001) + u16(2) + u16(4) + u16(0) + u16(0) + u16(2) +
        meth(5, 6, 1, bc1) + meth(8, 9, 3, bc2) + u16(0))
open(sys.argv[1], "wb").write(data)
PYT
    python3 tools/java_se_porter.py --from-classdir "$TMPD"
    exit 0
fi
SRC="$1"
if [ -f "$SRC" ]; then
    python3 tools/java_se_porter.py --from-jar "$SRC"
elif find "$SRC" -name '*.class' -print -quit | grep -q .; then
    python3 tools/java_se_porter.py --from-classdir "$SRC"
else
    python3 tools/java_se_porter.py --from-javadir "$SRC"
fi
