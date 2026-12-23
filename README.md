# Java++ 1.0

Java++ (`.jpp`) is a statically typed language that compiles directly to native machine code (`ARMv7`, `ARM64`, `x86_64`) without Clang or LLVM, and runs `.jar` files and Java libraries through **NativeVM** without a JVM, GraalVM, or a garbage collector.

Core files are split into two parts:
- `jpp_pure.jpp` (prebuilt in `bin/`): pure `.jpp` self-hosting compiler using raw Linux/Android syscalls and bump arenas. No C, no libc, no Clang, no shell calls.
- `jpp.jpp`, `nativevm.jpp`, `jpr_engine.jpp`, `jpp_cross.jpp`, `jpp_std.jpp`: extended host with NativeVM, `.jpr` plugins, `jar2jpr`, Windows `PE32+`, and Android `.apk` emitters. Builds from `bootstrap.c` with `clang` because it uses POSIX headers (`<sys/mman.h>`, `<dirent.h>`) and optional `apksigner`.

## Building from a fresh clone

Build the full `jpp` toolchain on ARMv7, ARM64, x86_64, Linux, or Termux:

```sh
clang -O3 -Wno-everything bootstrap.c -pthread -o jpp
```

Or run the zero-C prebuilt compilers in `bin/` (`568 KB` total) directly without C or Clang:

```sh
./bin/jpp-linux-armv7 examples/hello_systems.jpp -o hello && ./hello
./bin/jpp-linux-armv7 jpp_pure.jpp -o bin/jpp-linux-armv7 --arch armv7
./bin/jpp-linux-armv7 jpp_pure.jpp -o bin/jpp-linux-aarch64 --arch arm64
./bin/jpp-linux-armv7 jpp_pure.jpp -o bin/jpp-linux-x86_64 --arch x64
```

## Syntax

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

The extended compiler also supports `struct`, `impl`, `Result` (`ok` / `err` / `?`), and `{var}` string interpolation.

## How it compiles

`jpp_pure.jpp` parses `.jpp` in a single pass, folds constant expressions, assigns hot loop variables to CPU registers (`r4..r6` on ARMv7, `x19..x25` on ARM64, `rbx`/`r13` on x86_64), uses compact frames on small functions, fuses `MOV+ADD/SUB` and `MUL+ADD` into `MLA`/`MADD` on ARMv7/ARM64, turns binary self-tail recursion (`return f(n - a) + f(n - b)`) into an accumulator loop, and writes `ELF32` / `ELF64` headers straight to disk.

At `_start`, every binary maps a 32 MB `sys_mmap` arena into two pinned registers (`r9`/`r10` on ARMv7, `x27`/`x28` on ARM64, `r14`/`r15` on x86_64). `arena_alloc()` is a bump pointer add and bounds check.

## NativeVM, `.jar`, and `.jpr` Plugins

NativeVM reads `.jar` files through its own ZIP Central Directory parser and RFC 1951 Deflate decompressor (including `flag = 8` streaming JARs), allocates `.class` constant pools and method tables dynamically (no 512/128 caps), handles `BootstrapMethods` (`invokedynamic` string concat), translates stack bytecode into 32-bit register instructions, and runs hot loops through an ARMv7 / ARM64 / x86_64 register-promoted JIT with `.nvmc` disk caching.

Built-in arena-backed shims cover `System.out`, `StringBuilder`, `String`, `Integer` (`valueOf`/`intValue`), `Math`, `ArrayList`, `HashMap`, `List`, and OOP fields (`new`/`getfield`/`putfield`). It is tested on real OpenJDK 21 `javac` + `jar` output (`sum=5050 max=5050`), though it does not cover the full Java SE library (`java.nio`, reflection, Swing, ASM/Mixins).

**Java++ Plugins (`.jpr`)** let you replace Java library classes with lightweight zero-GC plugins stored in `plugins/`. Plugins support metadata (`@plugin`, `@version`, `@author`, `@license`), zero-GC built-in ops (`clamp`, `signum`, `abs`, `parse_int`, `str_upper`, `str_lower`, `str_trim`, `str_contains`, `now_ms`, etc.), and direct `@bc` NativeVM register bytecode blocks that JIT-compile on load.

Convert any `.jar` into a `.jpr` plugin with `jar2jpr`:

```sh
./jpp jar2jpr mathlib.jar plugins/mathlib.jpr
./jpp plugins
```

## Benchmarks

Measured on `Linux 5.4.274+ armv8l` (32-bit ARMv7 Termux userland) running `bench/aggressive.jpp` with runtime CLI arguments (`20,000,000` LCG/XOR iterations, recursive `fib(32)`, and `500,000` dynamic 32-byte allocations with read/write checksum). All five produced identical output (`[-375495, 2178309, 63746416]`). Best of 3 runs shown for Java++ O4, Clang, and Rust.

| Language | Compile | Run | Binary Size | Compile vs Rust | Run vs Rust | Size vs Rust |
| :--- | ---: | ---: | ---: | ---: | ---: | ---: |
| **Java++ 1.0 (O4, ARMv7)** | **16.8 ms** | 269.1 ms | **1,820 B** | **181.92x** | 0.73x | **224.36x** |
| **Clang `-O3`** | 1,760.4 ms | 206.2 ms | 4,928 B | 1.74x | 0.96x | 82.86x |
| **Rust `-O`** | 3,056.2 ms | **197.4 ms** | 408,328 B | 1.00x | **1.00x** | 1.00x |
| **Java 21 (OpenJDK)** | 4,396.9 ms | 677.4 ms | 1,240 B *(needs JRE)* | 0.70x | 0.29x | — |
| **Python 3** | N/A | 29,779.8 ms | N/A | — | 0.01x | — |

Higher `x` = faster or smaller. Java++ is still slightly behind LLVM (`clang -O3` / `rustc -O`) on raw CPU speed, and faster than OpenJDK 21 (`2.52x`) and Python 3 (`110.66x`), while compiling 104x–182x faster with tiny standalone binaries.

## License

- Core compiler and runtime: **GNU General Public License v3.0** (`LICENSE`).
- `.jpr` plugins in `plugins/`: **GNU Lesser General Public License v3.0** (`plugins/LICENSE`). Changes to a `.jpr` plugin stay open source, and apps or games that use `.jpr` plugins can stay proprietary.

---

## JPP SE & NativeVM Updates

- **JPP SE (`jpp_se.jpp`)**: Arena-backed Java SE core (`String`, `StringBuilder`, `Math`, `ArrayList`, `HashMap`, `HashSet`, `ArrayDeque`, `PriorityQueue`, `BitSet`, `Random`, `Base64`, `CRC32`, `Pattern`, `ByteBuffer`, `File`/`Files`, `AtomicInteger`) with O(1) `.jpr` hash lookup (`jpr_engine.jpp`).
- **NativeVM JIT Backends**: ARMv7, ARM64, x86_64, x86 (`jpp_x86.jpp`), and PPC64 ELFv2 (`jpp_ppc64.jpp`), with compare+branch fusion, loop rotation, magic-multiply constant division, and 4x unrolled counting loops.
- **Plugins**: `plugins/jpp_se.jpr` and `plugins/aggressive.jpr` (LGPL-3.0-only).

Commands:

    ./jpp se-test
    ./jpp se-bench
    ./jpp se-fast
    ./jpp se-rt
    ./jpp se-aggr
    ./bench/bench_all.sh

Device benchmark (Android Termux ARMv7):

| Toolchain | Compile | `sum50k x 500` | `divmod x 100` | `bw50k x 200` |
| --- | :---: | :---: | :---: | :---: |
| JPP NativeVM JIT | `0.15-0.28ms` | `13ms` | `7ms` | `36ms` |
| OpenJDK `java` | `3527ms` | `20ms` | `15ms` | `22ms` |
| `clang -O3` | `406ms` | `38ms` *(w/ asm barrier)* | `9ms` | `22ms` |
| `gcc -O3` | `409ms` | `36ms` *(w/ asm barrier)* | `9ms` | `22ms` |
| `rustc -O` | `1730ms` | `86ms` *(w/ black_box)* | `6ms` | `51ms` |
| Python3 (1x) | interp | `6.1ms` *(1x)* | `7.0ms` *(1x)* | `53.1ms` *(1x)* |
