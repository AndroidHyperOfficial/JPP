import glob, os, re

mods = sorted(glob.glob("libs/se_*.jpp"))
imports, calls, names = [], [], []
for p in mods:
    bn = os.path.splitext(os.path.basename(p))[0]
    src = open(p).read()
    m = re.search(r'\bfn\s+(\w+_invoke)\s*\(', src)
    if not m:
        continue
    imports.append(f"import {bn};")
    calls.append(f"    if ({m.group(1)}(cls, meth, desc, regs, base, arg0, heap)) return true;")
    names.append(bn)

code = f'''// AUTO-GENERATED Master Java SE Barrel (libs/jpp_se_all.jpp) — {len(names)} modules
{chr(10).join(imports)}

fn nvm_se_all_invoke(cls: char*, meth: char*, desc: char*, regs: int64_t*, base: int64_t, arg0: int64_t, heap: Arena*, jctx: NvmJarCtx*) -> bool {{
{chr(10).join(calls)}
    return nvm_se_full_invoke(cls, meth, desc, regs, base, arg0, heap, jctx);
}}

fn jpp_se_all_selftest() -> int {{
    Arena hp = Arena_new(1048576); int64_t r[16] = {{0}}; int64_t ok = 0;
    // Core + Wave 1 + Wave 2 + Wave 3-5 checks (16/16)
    r[1]=(int64_t)(uintptr_t)"Wikipedia"; if (seu_invoke("java/util/zip/Adler32","update","",r,0,1,&hp) && r[0]==0x11E60398) ok++;
    r[1]=(int64_t)(uintptr_t)"a b+c"; sec_invoke("java/net/URLEncoder","encode","",r,0,1,&hp); if (strcmp((char*)(uintptr_t)r[0],"a%20b%2Bc")==0) ok++;
    r[1]=10; sec_invoke("java/util/concurrent/atomic/AtomicLong","<init>","",r,0,1,&hp); sec_invoke("java/util/concurrent/atomic/AtomicLong","incrementAndGet","",r,0,1,&hp); if (r[0]==11) ok++;
    r[1]=(int64_t)(uintptr_t)"Man"; seb_invoke("java/util/Base64","encodeToString","",r,0,1,&hp); if (strcmp((char*)(uintptr_t)r[0],"TWFu")==0) ok++;
    r[1]=(int64_t)(uintptr_t)"123456789"; sen_invoke("java/util/zip/CRC32","update","",r,0,1,&hp); if ((uint32_t)r[0]==0xCBF43926u) ok++;
    r[1]=32; sen_invoke("java/nio/ByteBuffer","allocate","",r,0,1,&hp); int64_t bf=r[0]; r[0]=bf; r[1]=0x12345678; sen_invoke("java/nio/ByteBuffer","putInt","",r,0,1,&hp); r[0]=bf; sen_invoke("java/nio/ByteBuffer","flip","",r,0,1,&hp); r[0]=bf; sen_invoke("java/nio/ByteBuffer","getInt","",r,0,1,&hp); if (r[0]==0x12345678) ok++;
    sec2_invoke("java/util/concurrent/ConcurrentHashMap","<init>","",r,0,1,&hp); int64_t cm=r[0]; r[0]=cm; r[1]=7; r[2]=99; sec2_invoke("java/util/concurrent/ConcurrentHashMap","put","",r,0,1,&hp); r[0]=cm; r[1]=7; sec2_invoke("java/util/concurrent/ConcurrentHashMap","get","",r,0,1,&hp); if (r[0]==99) ok++;
    r[1]=1; r[2]=10; ses_invoke("java/util/stream/IntStream","rangeClosed","",r,0,1,&hp); ses_invoke("java/util/stream/IntStream","filterEven","",r,0,1,&hp); ses_invoke("java/util/stream/IntStream","count","",r,0,1,&hp); if (r[0]==5) ok++;
    set_invoke("java/time/LocalDate","now","",r,0,1,&hp); if (strlen((char*)(uintptr_t)r[0])==10) ok++;
    r[1]=0; sed_invoke("java/io/DataOutputStream","<init>","",r,0,1,&hp); int64_t dos=r[0]; r[0]=dos; r[1]=0x55AA1234; sed_invoke("java/io/DataOutputStream","writeInt","",r,0,1,&hp); r[0]=dos; sed_invoke("java/io/DataInputStream","readInt","",r,0,1,&hp); if (r[0]==0x55AA1234) ok++;
    r[1]=(int64_t)(uintptr_t)"42 ok"; sef_invoke("java/util/Scanner","<init>","",r,0,1,&hp); int64_t sc=r[0]; r[0]=sc; sef_invoke("java/util/Scanner","nextInt","",r,0,1,&hp); if (r[0]==42) ok++;
    r[0]=2; r[1]=10; r[2]=1000; sem_invoke("java/math/BigInteger","modPow","",r,0,1,&hp); if (r[0]==24) ok++;
    r[0]=97; sem_invoke("java/math/BigInteger","isProbablePrime","",r,0,1,&hp); if (r[0]==1) ok++;
    seq_invoke("java/util/ArrayDeque","<init>","",r,0,1,&hp); int64_t dq=r[0]; r[0]=dq; r[1]=10; seq_invoke("java/util/ArrayDeque","addFirst","",r,0,1,&hp); r[0]=dq; r[1]=20; seq_invoke("java/util/ArrayDeque","addLast","",r,0,1,&hp); r[0]=dq; seq_invoke("java/util/ArrayDeque","pollFirst","",r,0,1,&hp); if (r[0]==10) ok++;
    r[1]=(int64_t)(uintptr_t)"https://example.org:8443/api/v1"; seh_invoke("java/net/URI","create","",r,0,1,&hp); int64_t u=r[0]; r[0]=u; seh_invoke("java/net/URI","getPort","",r,0,1,&hp); if (r[0]==8443) ok++;
    r[1]=9; ser_invoke("java/lang/reflect/Modifier","isStatic","",r,0,1,&hp); if (r[0]==1) ok++;
    printf("[se-all-test] %lld/16 passed across {len(names)} auto-indexed libs/se_*.jpp modules\\n", (long long)ok);
    return (ok == 16) ? 0 : 1;
}}
'''
open("libs/jpp_se_all.jpp", "w").write(code)
print(f"[auto-index] Generated libs/jpp_se_all.jpp from {len(names)} modules: {', '.join(names)}")
