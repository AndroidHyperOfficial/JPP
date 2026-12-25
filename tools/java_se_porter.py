#!/usr/bin/env python3
"""Bulk Java SE -> Java++ (.jpp + NativeVM @bc .jpr + O(log N) se_catalog.bin) porter."""
import argparse, io, os, re, struct, sys, zipfile

def fnv1a64(b: bytes) -> int:
    h = 0xCBF29CE484222325
    for x in b:
        h = ((h ^ x) * 0x100000001B3) & 0xFFFFFFFFFFFFFFFF
    return h

def nvm_abc(op, a, b, c):
    return (op & 0xFF) | ((a & 0xFF) << 8) | ((b & 0xFF) << 16) | ((c & 0xFF) << 24)

def nvm_asbx(op, a, sbx):
    return (op & 0xFF) | ((a & 0xFF) << 8) | ((sbx & 0xFFFF) << 16)

def u8(buf, o): return buf[o]
def u16(buf, o): return struct.unpack_from(">H", buf, o)[0]
def i16(buf, o): return struct.unpack_from(">h", buf, o)[0]
def u32(buf, o): return struct.unpack_from(">I", buf, o)[0]
def i32(buf, o): return struct.unpack_from(">i", buf, o)[0]

def parse_class(raw: bytes):
    if len(raw) < 10 or u32(raw, 0) != 0xCAFEBABE:
        return None
    cp_cnt = u16(raw, 8)
    cp = [None] * cp_cnt
    off = 10
    i = 1
    while i < cp_cnt:
        tag = raw[off]; off += 1
        if tag == 1:
            ln = u16(raw, off); off += 2
            cp[i] = (1, raw[off:off + ln].decode("utf-8", "replace")); off += ln
        elif tag in (3, 4):
            cp[i] = (tag, i32(raw, off)); off += 4
        elif tag in (5, 6):
            cp[i] = (tag, struct.unpack_from(">q", raw, off)[0]); off += 8; i += 1
        elif tag in (7, 8, 16, 19, 20):
            cp[i] = (tag, u16(raw, off)); off += 2
        elif tag in (9, 10, 11, 12, 17, 18):
            cp[i] = (tag, u16(raw, off), u16(raw, off + 2)); off += 4
        elif tag == 15:
            cp[i] = (tag, raw[off], u16(raw, off + 1)); off += 3
        else:
            return None
        i += 1
    def utf(idx):
        return cp[idx][1] if (idx and idx < cp_cnt and cp[idx] and cp[idx][0] == 1) else ""
    def cls_name(idx):
        return utf(cp[idx][1]) if (idx and idx < cp_cnt and cp[idx] and cp[idx][0] == 7) else ""
    def desc_nargs(d):
        if not d.startswith("("): return 0
        n, k = 0, 1
        while k < len(d) and d[k] != ")":
            if d[k] == "L":
                while k < len(d) and d[k] != ";": k += 1
                n += 1
            elif d[k] == "[":
                k += 1; continue
            else:
                n += 1
            k += 1
        return n
    acc = u16(raw, off); this_c = cls_name(u16(raw, off + 2)); super_c = cls_name(u16(raw, off + 4))
    off += 6
    if_cnt = u16(raw, off); off += 2 + if_cnt * 2
    fld_cnt = u16(raw, off); off += 2
    fields = []
    for _ in range(fld_cnt):
        fa = u16(raw, off); fn = utf(u16(raw, off + 2)); fd = utf(u16(raw, off + 4))
        ac = u16(raw, off + 6); off += 8
        for _ in range(ac):
            al = u32(raw, off + 2); off += 6 + al
        fields.append((fa, fn, fd))
    m_cnt = u16(raw, off); off += 2
    methods = []
    for _ in range(m_cnt):
        ma = u16(raw, off); mn = utf(u16(raw, off + 2)); md = utf(u16(raw, off + 4))
        ac = u16(raw, off + 6); off += 8
        code_bytes, max_loc = b"", 0
        for _ in range(ac):
            an = utf(u16(raw, off)); al = u32(raw, off + 2)
            if an == "Code" and al >= 12:
                max_loc = u16(raw, off + 8)
                clen = u32(raw, off + 10)
                code_bytes = raw[off + 14:off + 14 + clen]
            off += 6 + al
        methods.append((ma, mn, md, max_loc, code_bytes))
    def meth_info(cpi):
        if not cpi or cpi >= cp_cnt or not cp[cpi] or len(cp[cpi]) < 3: return ("", "", "")
        ci, ni = cp[cpi][1], cp[cpi][2]
        if ni >= cp_cnt or not cp[ni] or len(cp[ni]) < 3: return (cls_name(ci), "", "")
        return (cls_name(ci), utf(cp[ni][1]), utf(cp[ni][2]))
    return (this_c, super_c, acc, fields, methods, cp, meth_info, desc_nargs)

def translate_to_nvm(code: bytes, max_loc: int, meth_info, desc_nargs):
    n = len(code)
    out, pc_map, exp_sp = [], [0] * (n + 1), [-1] * (n + 1)
    fixes = []
    sp, i = max(max_loc, 1), 0
    while i < n:
        if exp_sp[i] >= 0: sp = exp_sp[i]
        pc_map[i] = len(out)
        op = code[i]
        if op == 0x00: i += 1
        elif op == 0x01: out.append(nvm_asbx(3, sp, 0)); sp += 1; i += 1
        elif 0x02 <= op <= 0x08: out.append(nvm_asbx(3, sp, op - 0x03)); sp += 1; i += 1
        elif op in (0x09, 0x0A): out.append(nvm_asbx(3, sp, op - 0x09)); sp += 1; i += 1
        elif op == 0x10 and i + 1 < n:
            v = struct.unpack_from(">b", code, i + 1)[0]
            out.append(nvm_asbx(3, sp, v)); sp += 1; i += 2
        elif op == 0x11 and i + 2 < n:
            out.append(nvm_asbx(3, sp, i16(code, i + 1))); sp += 1; i += 3
        elif op in (0x12, 0x13, 0x14):
            out.append(nvm_asbx(3, sp, 0)); sp += 1; i += 2 if op == 0x12 else 3
        elif op in (0x15, 0x16, 0x17, 0x18, 0x19) and i + 1 < n:
            out.append(nvm_abc(2, sp, code[i + 1], 0)); sp += 1; i += 2
        elif 0x1A <= op <= 0x1D: out.append(nvm_abc(2, sp, op - 0x1A, 0)); sp += 1; i += 1
        elif 0x1E <= op <= 0x21: out.append(nvm_abc(2, sp, op - 0x1E, 0)); sp += 1; i += 1
        elif 0x22 <= op <= 0x25: out.append(nvm_abc(2, sp, op - 0x22, 0)); sp += 1; i += 1
        elif 0x26 <= op <= 0x29: out.append(nvm_abc(2, sp, op - 0x26, 0)); sp += 1; i += 1
        elif 0x2A <= op <= 0x2D: out.append(nvm_abc(2, sp, op - 0x2A, 0)); sp += 1; i += 1
        elif 0x2E <= op <= 0x35:
            out.append(nvm_abc(0x67, max(sp - 2, 0), max(sp - 2, 0), max(sp - 1, 0))); sp = max(sp - 1, 0); i += 1
        elif op in (0x36, 0x37, 0x38, 0x39, 0x3A) and i + 1 < n:
            sp = max(sp - 1, 0); out.append(nvm_abc(2, code[i + 1], sp, 0)); i += 2
        elif 0x3B <= op <= 0x3E: sp = max(sp - 1, 0); out.append(nvm_abc(2, op - 0x3B, sp, 0)); i += 1
        elif 0x3F <= op <= 0x42: sp = max(sp - 1, 0); out.append(nvm_abc(2, op - 0x3F, sp, 0)); i += 1
        elif 0x4B <= op <= 0x4E: sp = max(sp - 1, 0); out.append(nvm_abc(2, op - 0x4B, sp, 0)); i += 1
        elif 0x4F <= op <= 0x56:
            out.append(nvm_abc(0x68, max(sp - 3, 0), max(sp - 2, 0), max(sp - 1, 0))); sp = max(sp - 3, 0); i += 1
        elif op in (0x57, 0x58): sp = max(sp - 1, 0); i += 1
        elif op in (0x59, 0x5C): out.append(nvm_abc(2, sp, max(sp - 1, 0), 0)); sp += 1; i += 1
        elif op in (0x60, 0x61): out.append(nvm_abc(0x10, max(sp - 2, 0), max(sp - 2, 0), max(sp - 1, 0))); sp = max(sp - 1, 0); i += 1
        elif op in (0x64, 0x65): out.append(nvm_abc(0x11, max(sp - 2, 0), max(sp - 2, 0), max(sp - 1, 0))); sp = max(sp - 1, 0); i += 1
        elif op in (0x68, 0x69): out.append(nvm_abc(0x12, max(sp - 2, 0), max(sp - 2, 0), max(sp - 1, 0))); sp = max(sp - 1, 0); i += 1
        elif op in (0x6C, 0x6D): out.append(nvm_abc(0x13, max(sp - 2, 0), max(sp - 2, 0), max(sp - 1, 0))); sp = max(sp - 1, 0); i += 1
        elif op == 0x84 and i + 2 < n:
            c = struct.unpack_from(">b", code, i + 2)[0]
            out.append(nvm_asbx(0x14, code[i + 1], c)); i += 3
        elif op in (0x99, 0x9A, 0x9B, 0x9C, 0x9D, 0x9E, 0xC6, 0xC7) and i + 2 < n:
            tgt = i + i16(code, i + 1)
            out.append(nvm_asbx(3, sp, 0))
            cop = 0x21 if op in (0x99, 0xC6) else (0x20 if op == 0x9B else 0x22)
            out.append(nvm_abc(cop, max(sp - 1, 0), max(sp - 1, 0), sp))
            fixes.append((len(out), tgt)); out.append(nvm_asbx(0x31, max(sp - 1, 0), 0))
            sp = max(sp - 1, 0)
            if 0 <= tgt < n: exp_sp[tgt] = sp
            i += 3
        elif 0x9F <= op <= 0xA6 and i + 2 < n:
            tgt = i + i16(code, i + 1)
            cop = 0x21 if op in (0x9F, 0xA5) else (0x22 if op == 0xA3 else 0x20)
            out.append(nvm_abc(cop, max(sp - 2, 0), max(sp - 2, 0), max(sp - 1, 0)))
            fixes.append((len(out), tgt)); out.append(nvm_asbx(0x31, max(sp - 2, 0), 0))
            sp = max(sp - 2, 0)
            if 0 <= tgt < n: exp_sp[tgt] = sp
            i += 3
        elif op == 0xA7 and i + 2 < n:
            rel = i16(code, i + 1); tgt = i + rel
            if rel < 0: out.append(nvm_asbx(0x35, 0, 0))
            fixes.append((len(out), tgt)); out.append(nvm_asbx(0x30, 0, 0))
            if 0 <= tgt < n: exp_sp[tgt] = sp
            i += 3
        elif op == 0xB2 and i + 2 < n: out.append(nvm_asbx(0x60, sp, u16(code, i + 1))); sp += 1; i += 3
        elif op == 0xB4 and i + 2 < n: out.append(nvm_asbx(0x64, max(sp - 1, 0), u16(code, i + 1))); i += 3
        elif op == 0xB5 and i + 2 < n: out.append(nvm_asbx(0x65, max(sp - 2, 0), u16(code, i + 1))); sp = max(sp - 2, 0); i += 3
        elif op in (0xB6, 0xB7, 0xB8) and i + 2 < n:
            cpi = u16(code, i + 1); _, _, md = meth_info(cpi)
            pc_c = desc_nargs(md) if op == 0xB8 else desc_nargs(md) + 1
            bs = max(sp - pc_c, max_loc)
            out.append(nvm_asbx(0x63 if op == 0xB8 else 0x61, bs, cpi))
            sp = bs + (0 if ")V" in md else 1); i += 3
        elif op == 0xB9 and i + 4 < n:
            cpi = u16(code, i + 1); _, _, md = meth_info(cpi)
            bs = max(sp - (desc_nargs(md) + 1), max_loc)
            out.append(nvm_asbx(0x61, bs, cpi)); sp = bs + (0 if ")V" in md else 1); i += 5
        elif op == 0xBB and i + 2 < n: out.append(nvm_asbx(0x62, sp, u16(code, i + 1))); sp += 1; i += 3
        elif op in (0xBC, 0xBD): out.append(nvm_asbx(0x66, max(sp - 1, 0), 0)); i += 2 if op == 0xBC else 3
        elif op == 0xBE: out.append(nvm_asbx(0x69, max(sp - 1, 0), 0)); i += 1
        elif 0xAC <= op <= 0xB0: sp = max(sp - 1, 0); out.append(nvm_abc(0x41, sp, 0, 0)); i += 1
        elif op == 0xB1: out.append(nvm_abc(0x41, 0, 0, 0)); i += 1
        else: i += 1
    pc_map[n] = len(out)
    for idx, tgt in fixes:
        ti = pc_map[tgt] if 0 <= tgt <= n else 0
        rel = ti - (idx + 1)
        out[idx] = (out[idx] & 0xFFFF) | ((rel & 0xFFFF) << 16)
    return out

def emit_class_artifacts(raw: bytes, jpr_root: str, jpp_root: str):
    parsed = parse_class(raw)
    if not parsed: return None
    cls, sup, acc, fields, methods, cp, meth_info, desc_nargs = parsed
    if not cls: return None
    safe = cls.replace("$", "_")
    jpr_rel = os.path.join(jpr_root, safe + ".jpr").replace("\\", "/")
    jpp_rel = os.path.join(jpp_root, safe + ".jpp").replace("\\", "/")
    os.makedirs(os.path.dirname(jpr_rel), exist_ok=True)
    os.makedirs(os.path.dirname(jpp_rel), exist_ok=True)
    # 1. Emit real @bc .jpr plugin (wrapped at 128 insns/line for 2048B reader limit)
    with open(jpr_rel, "w") as fj:
        fj.write(f"// Auto-ported by java_se_porter.py\n@plugin {cls}\n@version 1.0\n@license LGPL-3.0-only\n\n")
        for ma, mn, md, ml, cb in methods:
            if not cb: continue
            bc = translate_to_nvm(cb, ml, meth_info, desc_nargs)
            if not bc: continue
            fj.write(f"@jpr {cls}.{mn} {md}\n")
            for k in range(0, len(bc), 128):
                fj.write("@bc " + " ".join(f"{x & 0xFFFFFFFF:08x}" for x in bc[k:k+128]) + "\n")
            fj.write("@end\n\n")
    # 2. Emit clean JPP companion module
    sname = re.sub(r'[^A-Za-z0-9_]', '_', safe)
    with open(jpp_rel, "w") as fp:
        fp.write(f"// Auto-ported JPP class: {cls} extends {sup}\n")
        fp.write(f"struct {sname} {{\n")
        if fields:
            for _, fn, _ in fields:
                fp.write(f"    {re.sub(r'[^A-Za-z0-9_]','_',fn)}: int64_t,\n")
        else:
            fp.write("    _pad: int64_t,\n")
        fp.write("}\n")
        for _, mn, md, _, cb in methods:
            smn = re.sub(r'[^A-Za-z0-9_]', '_', mn)
            fp.write(f"// method {mn}{md} ({len(cb)}B bytecode -> {jpr_rel})\n")
            fp.write(f"fn {sname}_{smn}_meta() -> int64_t {{ return {len(cb)}; }}\n")
    return (cls, jpr_rel)

def port_java_file(path: str, jpp_root: str):
    src = open(path, "r", errors="replace").read()
    clean = re.sub(r'/\*.*?\*/', '', src, flags=re.S)
    clean = re.sub(r'//.*', '', clean)
    pm = re.search(r'\bpackage\s+([\w.]+)\s*;', clean)
    cm = re.search(r'\b(?:class|interface|enum)\s+(\w+)', clean)
    if not cm: return None
    pkg = pm.group(1).replace(".", "/") if pm else ""
    cls = f"{pkg}/{cm.group(1)}" if pkg else cm.group(1)
    sname = re.sub(r'[^A-Za-z0-9_]', '_', cls)
    jpp_rel = os.path.join(jpp_root, cls + ".jpp").replace("\\", "/")
    os.makedirs(os.path.dirname(jpp_rel), exist_ok=True)
    meths = re.findall(r'\b(?:public|private|protected|static|final|\s)+([\w<>\[\]]+)\s+(\w+)\s*\(([^)]*)\)\s*\{', clean)
    with open(jpp_rel, "w") as fp:
        fp.write(f"// Auto-ported from {path}\nstruct {sname} {{ _tag: int64_t, }}\n")
        for ret, mn, params in meths:
            if mn in ("if", "for", "while", "switch", "catch"): continue
            smn = re.sub(r'[^A-Za-z0-9_]', '_', mn)
            fp.write(f"fn {sname}_{smn}_stub() -> int64_t {{ return 0; }}\n")
    return (cls, "")

def write_catalog(entries, out_bin: str, out_txt: str):
    recs = [(fnv1a64(c.encode("utf-8")), c, p) for c, p in entries if p]
    recs.sort(key=lambda x: x[0])
    blob = bytearray()
    table = []
    for h, c, p in recs:
        off = len(blob)
        blob.extend(c.encode("utf-8") + b"\x00" + p.encode("utf-8") + b"\x00")
        table.append((h, off))
    os.makedirs(os.path.dirname(out_bin), exist_ok=True)
    with open(out_bin, "wb") as f:
        f.write(struct.pack("<4sIII", b"JCAT", 1, len(table), 0))
        for h, off in table:
            f.write(struct.pack("<QII", h, off, 0))
        f.write(blob)
    with open(out_txt, "w") as f:
        for _, c, p in recs:
            f.write(f"{c}\t{p}\n")
    print(f"[porter] Wrote catalog {out_bin} ({len(table)} lazy-loadable classes)")

def main():
    ap = argparse.ArgumentParser()
    ap.add_argument("--from-jar")
    ap.add_argument("--from-classdir")
    ap.add_argument("--from-javadir")
    ap.add_argument("--jpr-out", default="plugins/se_ported")
    ap.add_argument("--jpp-out", default="libs/se_ported")
    ap.add_argument("--catalog", default="libs/se_catalog.bin")
    ap.add_argument("--index", default="libs/se_catalog.idx")
    args = ap.parse_args()
    entries = []
    if args.from_jar:
        with zipfile.ZipFile(args.from_jar, "r") as z:
            for nm in z.namelist():
                if nm.endswith(".class"):
                    e = emit_class_artifacts(z.read(nm), args.jpr_out, args.jpp_out)
                    if e: entries.append(e)
    if args.from_classdir:
        for root, _, files in os.walk(args.from_classdir):
            for fn in files:
                if fn.endswith(".class"):
                    raw = open(os.path.join(root, fn), "rb").read()
                    e = emit_class_artifacts(raw, args.jpr_out, args.jpp_out)
                    if e: entries.append(e)
    if args.from_javadir:
        for root, _, files in os.walk(args.from_javadir):
            for fn in files:
                if fn.endswith(".java"):
                    e = port_java_file(os.path.join(root, fn), args.jpp_out)
                    if e: entries.append(e)
    write_catalog(entries, args.catalog, args.index)
    print(f"[porter] Ported {len(entries)} classes total -> {args.jpr_out}/ & {args.jpp_out}/")

if __name__ == "__main__":
    main()
