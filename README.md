# SodiumPlus (sodiumplus)

SodiumPlus (sodiumplus) is a self-hosted programming language and compiler with an integrated execution engine called NativeVM. It compiles directly to standalone machine code without depending on an external assembler, linker, or C runtime for pure sodiumplus source code.

Memory is managed using arena bump allocators and scoped mark/restore mechanics instead of a tracing garbage collector. Java SE APIs are provided via clean-room native implementations rather than an external JVM runtime.

## Benchmark: ProgramBench 1.0

The following benchmark measures wall-clock execution time across six workloads:
- LCG (Linear Congruential Generator, 5,000,000 iterations)
- Arithmetic sum (5,000,000 iterations)
- Xorshift32 (5,000,000 iterations)
- Fibonacci (recursive, n = 32)
- Sieve of Eratosthenes (primes up to 250,000)
- FNV-1a hash (5,000,000 iterations)

Timings were recorded on an ARMv7 Linux environment using CLOCK_MONOTONIC.

| Implementation | Compile Time | Binary Size | LCG 5M | SUM 5M | XORSHIFT 5M | FIB 32 | SIEVE 250k | HASH 5M | Total Wall Time |
|---|---:|---:|---:|---:|---:|---:|---:|---:|---:|
| **sodiumplus NativeVM** | 11.4 ms | 1,044 B | 11.4 ms | 10.4 ms | 21.7 ms | 30.3 ms | 12.4 ms | 18.2 ms | **105.4 ms** |
| **GCC -O3** | 348.5 ms | 4,600 B | 16.6 ms | 10.1 ms | 20.9 ms | 37.0 ms | 12.1 ms | 18.8 ms | **117.2 ms** |
| **Clang -O3** | 343.8 ms | 4,600 B | 16.7 ms | 10.3 ms | 21.2 ms | 36.5 ms | 13.3 ms | 19.7 ms | **119.2 ms** |
| **Rust (-O)** | 2,729.5 ms | 428,512 B | 16.8 ms | 23.3 ms | 21.4 ms | 32.2 ms | 12.6 ms | 18.4 ms | **125.3 ms** |
| **OpenJDK Java** | 3,967.4 ms | 1,554 B | 642.8 ms | 634.9 ms | 655.9 ms | 660.0 ms | 653.6 ms | 656.1 ms | **3,959.3 ms** |
| **Python 3** | N/A | 749 B | 2,635.5 ms | 1,765.2 ms | 9,856.4 ms | 1,882.4 ms | 340.5 ms | 3,167.5 ms | **19,646.0 ms** |

## Target Architectures

sodiumplus contains native machine code emitters and ELF generators for seven targets:

- **ARMv7** (`arm`, `armv7l`): 32-bit Little-Endian ELF32. Uses callee-saved registers r4-r7, barrel-shifter instruction fusion, hardware multiply-accumulate (mla), and branchless counting.
- **ARM64** (`aarch64`, `arm64`): 64-bit Little-Endian ELF64. Uses register allocation across x19-x25, single-instruction shifted eor, and madd.
- **x86_64** (`x86_64`, `x64`): 64-bit Little-Endian ELF64. Uses rbx, r13, r14, r15, and unrolled loop decrements.
- **x86** (`i386`): 32-bit Little-Endian ELF32 with cdecl ABI.
- **PPC64** (`ppc64le`): 64-bit Little-Endian ELFv2. Promotes registers across r15-r26 and uses hardware CTR loop branching (bdnz).
- **PPC32** (`powerpc`, `ppc`): 32-bit Big-Endian ELF32. Promotes registers across r14-r27 with hardware CTR loop branching.
- **m68k** (`68020+`): 32-bit Big-Endian ELF32. Uses data registers d2-d7 and post-increment addressing (move.b (a0)+).

## Compiler Pipeline

1. **Lexer / Parser**: Converts source text into a token stream.
2. **Intermediate Representation**: Builds a linear 3-address IR (`sdp_multipass_ir.sdp`).
3. **Optimization Passes**:
   - Constant folding and constant propagation
   - Global value numbering (GVN) and common subexpression elimination (CSE)
   - Loop-invariant code motion (LICM)
   - Strength reduction (powers of two converted to shift operations)
   - Dead code elimination (DCE)
   - Superinstruction fusion (combining compares with branches, and multiplications with additions)
   - Linear-scan register allocation with loop-depth weighting
4. **Code Generation**: Emits raw machine code and directly packages static ELF or PE binaries.

## Memory Model

sodiumplus does not run a tracing garbage collector or runtime thread pauses. Memory allocations use arenas:
- Arena_new(size) creates a contiguous memory block via anonymous mmap.
- Arena_alloc(arena, bytes) bumps an allocation pointer with 8-byte alignment.
- Scoped allocations can record the current allocation offset with Arena_save and reclaim memory in constant time with Arena_restore.

## Clean-Room Java SE Library

Core Java SE APIs are implemented as native modules inside libs/. These run without HotSpot or third-party dependencies:

- **se_core_lang.sdp**: java.lang.Runtime, StringJoiner, StringBuffer, Character, Boolean, numeric wrappers.
- **se_util_extra.sdp**: java.util.Properties, Hashtable, StringTokenizer, UUID (v4 via /dev/urandom), Date, Locale, OptionalInt, OptionalLong, Adler32.
- **se_io_nio_extra.sdp**: java.io.ByteArrayOutputStream, StringWriter, BufferedReader, BufferedWriter, FileReader, FileWriter.
- **se_concurrent_net_sec.sdp**: AtomicLong, AtomicBoolean, ReentrantLock, URLEncoder, URLDecoder, SecureRandom, BigDecimal, basic XML tag parsing.
- **se_collections_bits.sdp**: java.util.BitSet, PriorityQueue (binary min-heap), Random (xorshift64*), Base64 (RFC 4648).
- **se_nio_codec.sdp**: java.nio.ByteBuffer (Big-Endian put/get/flip/clear), java.util.zip.CRC32 (IEEE 802.3), java.util.regex.Pattern.
- **se_awt_geom.sdp**: java.awt.Color, Point, Dimension, Rectangle (intersection and containment).
- **se_concurrent_map.sdp**: java.util.concurrent.ConcurrentHashMap (mutex-guarded open addressing), java.lang.Thread (sleep, yield).
- **se_stream_ops.sdp**: java.util.stream.IntStream (rangeClosed, filter, distinct, skip, limit, min, max, count).
- **se_time_cal.sdp**: java.time.LocalDate, LocalTime, LocalDateTime, java.util.Calendar.
- **se_io_data.sdp**: java.io.DataOutputStream, DataInputStream (Big-Endian binary wire format).
- **se_text_fmt.sdp**: java.util.Scanner (next, nextInt, whitespace delimiting).
- **se_math_sec2.sdp**: java.math.BigInteger (modPow, pow, isProbablePrime), 64-bit FNV-1a hashing.
- **se_collections_deque.sdp**: java.util.ArrayDeque (circular ring buffer), java.util.Collections utilities.
- **se_net_http.sdp**: java.net.URI parser, java.net.http.HttpClient (HTTP/1.1 over BSD sockets).
- **se_meta_reflect.sdp**: java.lang.reflect.Modifier, java.lang.ProcessBuilder, java.util.Objects.checkIndex.

All modules in libs/se_*.sdp can be indexed into libs/sdp_se_all.sdp by running:
```bash
python3 libs/gen_se_index.py
```

### Loading External Java Bytecode

tools/java_se_porter.py parses .class and .jar files, translates JVM bytecode to NativeVM instructions, and exports .sdp plugins along with an O(log N) binary catalog (libs/se_catalog.bin).

To convert a JAR or directory of class files:
```bash
python3 tools/java_se_porter.py --from-jar path/to/library.jar
```

## Building the Compiler

To bootstrap sodiumplus on a system with a C compiler:

```bash
# Stage 1: Build initial binary from bootstrap.c
clang -O3 -Wno-everything bootstrap.c -pthread -lm -o sodiumplus

# Stage 2: Self-host (sodiumplus compiles its own source)
./sodiumplus sodiumplus.sdp -o sodiumplus
```

## CLI Usage

### Compiling Programs

Compile a sodiumplus file directly to a native executable:
```bash
./sodiumplus main.sdp -o main
./main
```

Compile and run immediately:
```bash
./sodiumplus run main.sdp
```

Cross-compile to another target architecture:
```bash
./sodiumplus main.sdp -o main_arm64 --arch arm64
./sodiumplus main.sdp -o main_x64   --arch x64
./sodiumplus main.sdp -o main_arm32 --arch armv7
./sodiumplus main.sdp -o main_ppc32 --arch ppc32
./sodiumplus main.sdp -o main_m68k  --arch m68k
```

### Running Java Archives (.jar)

Run a .jar file directly through the NativeVM JIT:
```bash
./sodiumplus jar application.jar
```

Convert a .jar into a NativeVM plugin (.sdp):
```bash
./sodiumplus jar2jpr application.jar plugins/application.sdp
```

### Running Test Suites

```bash
# Run Java SE modular test suites
./sodiumplus se-all-test

# Run SQL, crypto, and headless graphics tests
./sodiumplus se-full-test

# Run binary catalog lookup test
./sodiumplus se-catalog-test
```

### Running Benchmarks

```bash
# Compile and run the ProgramBench multi-language suite
./sodiumplus programbench.sdp -o programbench
./programbench
```

## Language Overview

```sodiumplus
import sdp_std;

struct Vector2D {
    x: int,
    y: int,
}

impl Vector2D {
    fn new(x: int, y: int) -> Vector2D {
        Vector2D v;
        v.x = x;
        v.y = y;
        return v;
    }

    fn length_sq(self) -> int {
        return self.x * self.x + self.y * self.y;
    }
}

fn sum_range(n: int) -> int {
    let mut total = 0;
    let mut i = 1;
    while i <= n {
        total = total + i;
        i = i + 1;
    }
    return total;
}

fn main() -> int {
    let v = Vector2D_new(3, 4);
    let len = v.length_sq();
    say len;

    let s = sum_range(100);
    say s;

    return 0;
}
```

## License

Core compiler and toolchain: GPL-3.0.  
Plugin interfaces and generated .sdp plugins: LGPL-3.0-only.
