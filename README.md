# Java++ (jpp)

Java++ is a statically typed programming language designed for native systems performance, instant compilation, and low-memory execution. The entire toolchain is **100% self-hosted and written in pure Java++**—no C, Python, or shell dependencies.

Java++ features a **dual-path execution model**:
1. **Direct Native Compiler:** Compiles .jpp source code directly into standalone machine code (ELF64, PE32+, APK) in milliseconds without Clang, LLVM, or external linkers.
2. **NativeVM:** A lightweight register-based virtual machine with an ARM64/x86_64 trace JIT that executes **standard .jar files and Java libraries** with zero OpenJDK, zero GraalVM, and zero garbage collection pauses.

---

## 1. Language Syntax & Tour

Java++ supports progressive syntax: write simple scripts with say, or build low-level systems with structs, methods, explicit bump arenas, and error handling.

### Beginner Scripting
Top-level code runs automatically without requiring boilerplate classes or function wrappers:

```rust
say "Hello from Java++"

let mut count = 0
for i in 1..11 {
    count = count + i
}
say "Count: {count}"
```

### Systems Programming & Functions
Full control over hardware registers, memory layout, and control flow:

```rust
fn fib(n: int) -> int {
    let mut a = 0;
    let mut b = 1;
    let mut i = 0;
    while i < n {
        let temp = a + b;
        a = b;
        b = temp;
        i = i + 1;
    }
    return a;
}

fn main() -> int {
    let result = fib(10);
    say result; // prints 55
    return 0;
}
```

### Structs & Methods
Data structures and implementation blocks:

```rust
struct Vector2 {
    x: int,
    y: int,
}

impl Vector2 {
    fn new(x: int, y: int) -> Vector2 {
        let v: Vector2;
        v.x = x;
        v.y = y;
        return v;
    }

    fn add(self, other: Vector2) -> Vector2 {
        return Vector2_new(self->x + other.x, self->y + other.y);
    }
}
```

### Error Handling (Result and ?)
No heavy runtime exceptions. Functions return a Result value containing either an ok or an err, unwrapped via the ? operator:

```rust
fn load_config(path: string) -> Result {
    let content = File.read(path)?;
    return ok(content);
}
```

### Deterministic Cleanup (defer)
Scoped statement execution guaranteed to run at function exit:

```rust
fn process_file(path: string) {
    let fd = sys_open(path, 0, 0);
    defer sys_close(fd);

    // do work with fd; sys_close is called automatically on return
}
```

---

## 2. How Native Compilation Works (Zero-Clang / Zero-LLVM)

Unlike languages that rely on large LLVM backends, the Java++ compiler (jpp_pure.jpp / jpp_native_backend.jpp) generates raw machine code directly:

- **Instant Compile Times:** Compiles directly to disk in milliseconds because it emits binary opcodes in a single linear pass rather than running hundreds of LLVM optimization passes.
- **Hardware-Register Locals:** Hot local variables are kept directly in CPU registers (x19..x25 on ARM64; rbx, r12, r13 on x86_64), minimizing stack memory traffic.
- **Custom All-Register ABI:** Internal function calls pass up to 6 arguments and return values entirely through hardware registers, avoiding standard System V / Windows ABI stack-spill overhead.
- **Bump Arena by Default:** Instead of slow malloc/free calls, Java++ maps a dedicated sys_mmap memory arena at startup and pins it in dedicated hardware registers (x27/x28 on ARM64; r14/r15 on x86_64). Calling arena_alloc() takes only 3 assembly instructions.

---

## 3. Running .jar Files & Java Libraries (NativeVM)

Java++ can run compiled Java .jar files and Java classes without Oracle JVM, OpenJDK, GraalVM, or tracing garbage collection.

### Can it run Java libraries?
**Yes.** NativeVM parses .class bytecode and maps common runtime calls to arena-backed implementations:
- **java.lang.System.out.println**: Direct console output for primitives and strings.
- **java.lang.StringBuilder & String**: Arena-backed dynamic string builder, concatenation, and comparisons.
- **java.lang.Math**: Direct CPU-level implementations of abs, max, min, math ops.
- **java.util.ArrayList & java.util.HashMap**: Bump-allocated, zero-GC collections.
- **invokedynamic & invokeinterface**: Resolves dynamic string concatenations (Java 9+) and interface calls.
- **Object Fields (getfield, putfield, new)**: Instantiates Java objects directly inside fast memory arenas.

### How NativeVM achieves high speed:
1. **Stack-to-Register Translation:** JVM stack instructions (iload, bipush, iadd, istore) are converted at load time into a 32-bit register ISA, eliminating JVM operand-stack push/pop overhead.
2. **Register-Promoted Trace JIT:** Hot loops are compiled into host machine code (ARM64 or x86_64). VM registers R0..R5 are mapped directly to physical CPU registers (x20..x25 on ARM64; r8..r11 on x86_64) for zero-memory-overhead loop iterations.
3. **.nvmc Disk Cache:** Compiled traces can be serialized to .nvmc binary files and loaded in <1 ms on subsequent runs without recompiling.
4. **No Garbage Collection Pauses:** Java objects and strings live inside NativeVM bump arenas that allocate in 3 instructions and reset in bulk, avoiding JVM stop-the-world GC pauses.

---

## 4. Cross-Platform Targets

Java++ generates three production binary formats from the same codebase:

| Target | Format | Implementation Details |
| :--- | :--- | :--- |
| **Linux / Android CLI** | PIE ELF64 | Emits ELF64 header, PT_PHDR, PT_LOAD, PT_DYNAMIC, .hash, .dynstr, .dynsym, and .shstrtab sections compatible with Android linker64 and Linux desktops. |
| **Windows** | PE32+ (.exe) | Emits DOS stub MZ, PE signature, COFF header, Optional Header 64, .text, and .idata importing kernel32.dll. |
| **Android GUI / App** | .apk Package | Builds binary AndroidManifest.xml (AXML format), embeds native library (lib/arm64-v8a/libjppmain.so), zip-aligns to 4-byte boundaries, and auto-signs via apksigner. |

---

## 5. Architectural Comparison

Trade-off comparison against industry standards:

| Metric | Java++ (Direct Native) | Java++ (NativeVM + JIT) | Rust (rustc -O3) | Java (OpenJDK HotSpot) | Python 3 |
| :--- | :--- | :--- | :--- | :--- | :--- |
| **Compiler Dependency** | **None (Pure .jpp)** | **None (Pure .jpp)** | LLVM + rustc | javac + JVM | CPython |
| **Compile Speed** | **Instant (milliseconds)** | **Instant (<10 ms)** | Slow (LLVM passes) | Fast (javac) | None (Interpreted) |
| **Memory Architecture** | **Bump Arena (Zero GC)** | **Bump Arena (Zero GC)** | RAII / Allocator | Tracing GC (Heap) | Reference Counting |
| **Runtime Footprint** | **~2 KB – 112 KB** | **<5 MB** | ~300 KB – 5 MB | ~50 MB – 200 MB+ | ~15 MB – 40 MB |
| **Cold Startup Time** | **<1 ms** | **<2 ms** | <2 ms | 50 – 200 ms | 30 – 100 ms |
| **Tight Math Compute** | Fast single-pass | Fast JIT traces | **Fastest (LLVM SIMD)** | Fast (HotSpot C2 JIT) | Slow |
| **Java Ecosystem** | Via NativeVM | **Direct .jar support** | JNI bindings needed | **Full Java SE** | Py4J / Jython |

*Note: Rust with rustc -O3 wins on tight numerical loops due to multi-pass LLVM vectorization and global scheduling. Java++ prioritizes instant compilation, tiny binary size, zero-GC arenas, and embedded .jar execution.*

---

## 6. Project Architecture

The Java++ codebase is 100% self-hosted:

- `jpp_pure.jpp`: 100% Zero-C self-hosting compiler (no Clang/libc)
- `jpp.jpp`: Full toolchain CLI (compiler, runner, REPL, editor)
- `jpp_native_backend.jpp`: Direct ARM64 & x86_64 machine-code emitter
- `jpp_cross.jpp`: Windows PE32+ (.exe) and Android .apk builder
- `nativevm.jpp`: NativeVM engine, Trace JIT, .jar runner, and Java shims
- `jpp_std.jpp`: Core standard library (Arena, ByteBuf, String, Collections)
- `build.jpp`: Multi-target build & test verification harness
- `examples/`: Sample programs and tests

---

## 7. Command Reference

```sh
# Run .jpp source code natively:
jpp run app.jpp

# Compile directly to standalone native ELF64 binary:
jpp native app.jpp -o app

# Cross-compile to Windows 64-bit executable (.exe):
jpp win64 app.jpp app.exe

# Package and build an Android .apk package:
jpp apk app.jpp app.apk

# Run a .jar file on NativeVM (zero JVM):
jpp jar app.jar

# Run a pre-compiled native trace cache file:
jpp vm trace.nvmc

# 100% Zero-C pure compilation without Clang:
jpp_pure app.jpp app_binary
```

---

## License

GNU General Public License v3.0 (LICENSE).
