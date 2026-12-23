# Java++ (`jpp`)

Java++ (`.jpp`) is a statically typed language that compiles directly to native ELF binaries without Clang or LLVM, and runs `.jar` bytecode and **JPP SE** Java libraries through **NativeVM** without a JVM, GraalVM, or a garbage collector.

The codebase has two layers:

- `jpp_pure.jpp` (prebuilt zero-C binaries in `bin/`): self-hosting compiler using raw Linux/Android syscalls and 32 MB `sys_mmap` bump arenas. No C, no libc, no Clang.
- `jpp.jpp`, `nativevm.jpp`, `jpr_engine.jpp`, `jpp_se.jpp`, `jpp_std.jpp`, `jpp_native_backend.jpp`, `jpp_arm32.jpp`, `jpp_x86.jpp`, `jpp_ppc64.jpp`, `jpp_cross.jpp`: extended host compiler with NativeVM, JPP SE, `.jpr` plugins, `jar2jpr`, Windows `PE32+`, and Android `.apk` output.

## Building

Build the bootstrap binary with Clang, then self-host `jpp.jpp` so your `./jpp` binary includes `jpp_se`, `jpp_x86`, `jpp_ppc64`, and the latest `nativevm` changes:

```sh
clang -O3 -Wno-everything bootstrap.c -pthread -o jpp
./jpp jpp.jpp -o jpp_new && mv jpp_new jpp
```

*(Note: `bootstrap.c` builds the base stage-1 host; running `./jpp jpp.jpp -o jpp_new` picks up edits in `.jpp` modules until `bootstrap.c` is regenerated.)*

If you only want the pure zero-C compiler, use the prebuilt binaries in `bin/` directly:

```sh
./bin/jpp-linux-armv7 examples/hello_systems.jpp -o hello && ./hello
./bin/jpp-linux-armv7 jpp_pure.jpp -o bin/jpp-linux-armv7 --arch armv7
./bin/jpp-linux-armv7 jpp_pure.jpp -o bin/jpp-linux-aarch64 --arch arm64
./bin/jpp-linux-armv7 jpp_pure.jpp -o bin/jpp-linux-x86_64 --arch x64
```

## Language Syntax

```rust
fn fib(n: int) -> int {
    if n <= 1 { return n; }
    return fib(n - 1) + fib(n - 2);
}

fn main() -> int {
    say "hello"

    let mut sum = 0;
    for i in 1..101 {
        sum = sum + i;
    }
    say sum

    let buf = arena_alloc(64);
    buf[0] = 42;
    say buf[0]

    defer sys_write(1, "done\n", 5);
    return 0;
}
```

The extended compiler (`jpp.jpp`) also supports `import`, `struct`, `impl`, `enum`, `Result` (`ok` / `err` / `?`), `test`, `bench`, and `{var}` string interpolation.

## How Compilation Works

- **Pure native AOT (`jpp_pure.jpp` / `jpp native`)**: parses `.jpp` in a single pass, folds constant expressions, assigns hot loop variables to hardware registers (`r4..r6` on ARMv7, `x19..x25` on ARM64, `rbx`/`r13` on x86_64), uses compact frames on small functions, fuses `MOV+ADD/SUB` and `MUL+ADD` into `MLA`/`MADD` on ARM, converts binary self-tail recursion (`return f(n - a) + f(n - b)`) into an accumulator loop, and emits `ELF32` / `ELF64` binaries straight to disk.
- **Zero-GC memory**: at `_start`, standalone binaries map a 32 MB `sys_mmap` bump arena pinned in two registers (`r9`/`r10` on ARMv7, `x27`/`x28` on ARM64, `r14`/`r15` on x86_64). NativeVM uses a shared `Arena` (`g_nvm_heap`) instead of tracing GC.

## NativeVM, JPP SE, and `.jpr` Plugins

**NativeVM (`nativevm.jpp`)** parses `.jar` archives via its own ZIP Central Directory reader and RFC 1951 Deflate decompressor (including `flag = 8` streaming JARs), reads `.class` constant pools and `BootstrapMethods` (`invokedynamic` string concatenation), translates stack bytecode into 32-bit register instructions, caches JIT output to `.nvmc` files, and compiles integer/branch kernels to native machine code:

- **Targets in tree**: ARMv7 (`__arm__`), ARM64 (`__aarch64__`), x86_64, 32-bit x86 (`jpp_x86.jpp`), and PPC64 ELFv2 (`jpp_ppc64.jpp`). ARMv7 is tested on real hardware; x86 and PPC64 code generation is newly added and has not yet been executed on native x86/PPC64 hardware.
- **ARMv7 JIT optimizations**: 4 promoted registers (`r4..r7`), `CMP + JMP_IF` fusion, loop-tail rotation to a single backward conditional branch, `LOAD + SHIFT`/`UBFX` fusion, `DIV`/`MOD` via `/proc/cpuinfo` `idiva` `SDIV`/`MLS` or software fallback, general Hacker's Delight `SMMUL`/`MLS` for constant divisors `>= 3`, straight-line `DIV+MOD` quotient reuse, 4x strength-reduced counting `ADD` loops, and fast stack register passing (`rf[0..15]` zeroing instead of 2 KB `memset`).

**JPP SE (`jpp_se.jpp`)** provides arena-backed, zero-GC implementations for common Java SE classes:
- `java.lang`: `String`, `StringBuilder`, `Math`, `Integer`, `Long`, `System`
- `java.util`: `ArrayList`, `List`, `HashMap`, `Map`, `HashSet`, `Set`, `ArrayDeque`, `PriorityQueue` (min-heap), `BitSet`, `Random` (xorshift64*), `Base64` (RFC 4648), `regex.Pattern`, `zip.CRC32` (IEEE 802.3), `concurrent.atomic.AtomicInteger`
- `java.io` / `java.nio`: `ByteBuffer` (BE/LE), `PrintStream`, `File`, `Files`

*(Not implemented: Swing/AWT, `java.lang.reflect`, `java.sql`, `java.net` sockets, ASM/Mixins, or full OpenJDK.)*

**`.jpr` Plugins (`jpr_engine.jpp`)** load at runtime from `plugins/` using metadata tags (`@plugin`, `@version`, `@author`, `@license`), built-in string/math ops, or `@bc` register bytecode blocks that JIT-compile on load:
- `plugins/jpp_se.jpr`: `@bc` JIT implementations for `Math.clamp`, `Math.abs`, `Integer.signum`, `Math.min`, `Math.max`, `Math.square`, `Math.sumRange`, `Math.powInt`.
- `plugins/aggressive.jpr`: `@bc` JIT kernels (`Aggressive.sumLoop`, `Aggressive.bwMix`, `Aggressive.divMod7Sum`, `Aggressive.clamp`, `Aggressive.abs`, `Aggressive.powInt`).
- `plugins/java_extra.jpr`: string/time helpers (`parseInt`, `currentTimeMillis`, `toUpperCase`, `toLowerCase`, `trim`, `contains`).

## CLI Commands

```sh
./jpp native <file.jpp> [out]   # Compile directly to ELF without Clang
./jpp run [file.jpp|.jar]       # Compile/run .jpp or .jar
./jpp <file.jpp> [-o out]       # Transpile and build via Clang
./jpp check <file.jpp>          # Syntax check only
./jpp test [file.jpp]           # Run test blocks
./jpp bench <file.jpp>          # Native compile/run/size benchmark
./jpp repl | edit <file> | init <dir>
./jpp jar <app.jar>             # Run .jar on NativeVM
./jpp jar2jpr <in.jar> [out.jpr]
./jpp plugins                   # List loaded .jpr plugins
./jpp vm <file.jpp|.nvmc>       # Run on NativeVM
./jpp win64 <file.jpp> [out.exe]
./jpp apk <file.jpp> [out.apk]

# JPP SE & NativeVM checks/benchmarks
./jpp se-test                   # Self-test JPP SE collections, CRC32, Base64, JIT, .nvmc cache
./jpp se-bench                  # Measure JIT compile (us), sum50k x500, 1M clamp
./jpp se-fast                   # Direct r0..r2 leaf ABI benchmark (116B across 1 W^X page)
./jpp se-rt                     # Bitwise, divmod, ArrayList 200k, HashMap 100k benchmark
./jpp se-aggr                   # Sub-millisecond (0.00x ms) JIT compile & runtime check
```

## Benchmarks

Measured on **Android Termux (`Linux armv8l`, 32-bit ARMv7 userland)** using `./bench/bench_all.sh` and `./jpp se-*` across three integer loops (`sum(1..50,000) x 500`, `i/7 + i%7 (1..10,000) x 100`, and `((x^i)<<1)&0x7FFF (1..50,000) x 200`) plus `./jpp bench bench/aggressive_se.jpp`:

| Toolchain | Compile | `sum50k x 500` | `divmod x 100` | `bw50k x 200` |
| :--- | ---: | ---: | ---: | ---: |
| **JPP NativeVM JIT** | **0.15-0.84 ms** | **13-14 ms** | **7 ms** | 36-37 ms |
| **JPP Native ELF** (`bench/aggressive_se.jpp`) | 1 ms *(in-proc)* / 28 ms *(CLI)* | 203-208 ms *(1,052 B ELF)* | — | — |
| **OpenJDK `java`** | 3,527-4,468 ms (`javac`) | 20 ms | 15 ms | **22 ms** |
| **`clang -O3`** | 398-433 ms | 37-38 ms *(w/ asm barrier)* | 8.5-8.9 ms | **22 ms** |
| **`gcc -O3`** | 389-409 ms | 36-37 ms *(w/ asm barrier)* | 8.5-8.7 ms | **22 ms** |
| **`rustc -O`** | 1,730-2,192 ms | 84-86 ms *(w/ `black_box`)* | **5.9 ms** | 50-51 ms |
| **Python 3** (`1x` run) | interpreted | 6.1-6.5 ms *(`1x`)* | 7.0-7.2 ms *(`1x`)* | 52-54 ms *(`1x`)* |

Other device timings on the same ARMv7 phone:
- `./jpp se-aggr`: 3 kernels JIT-compiled in **`0.157 ms`**; single runs: `sum50k = 0.028 ms`, `divmod10k = 0.066 ms`, `bw50k = 0.181 ms`, `PriorityQueue 10k = 3.677 ms`.
- `./jpp se-fast`: 10 direct-ABI ARMv7 leaf ops (`116 B` in 1 W^X page) mapped in **`15 us`**, `clamp x 1,000,000` in **`5 ms`** (vs `clang -O3` `4 ms`).
- `./jpp se-rt`: `ArrayList 200k add+get = 6-7 ms`, `HashMap 100k put+get = 44-45 ms`.

*Notes on fairness:* `clang -O3` and `gcc -O3` included an empty `asm volatile` loop barrier inside each inner loop so the compiler wouldn't delete or fold `sum(1..n)` to `n*(n+1)/2` at compile time, `rustc -O` used `std::hint::black_box`, and `Python 3` ran 1x instead of 500x/100x/200x. OpenJDK ran a 200-iter warmup before timing with `System.currentTimeMillis()`.

## License

- Core compiler and runtime: **GNU General Public License v3.0** (`LICENSE`).
- `.jpr` plugins in `plugins/`: **GNU Lesser General Public License v3.0** (`plugins/LICENSE`). Changes to a `.jpr` plugin stay open source, while applications or games using `.jpr` plugins can stay proprietary.
