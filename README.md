# Java++ (jpp)

![Language](https://img.shields.io/badge/language-C-blue)
![Backend](https://img.shields.io/badge/backend-custom-informational)
![License](https://img.shields.io/badge/license-GPL--3.0-green)

A statically typed language. Like modern languages, it contains features including `struct` / `impl`, `defer`, `?`, and string interpolation. Low-level control is also available, and there is no VM or GC overhead.

As Java++ transpiles to C11 and is subsequently compiled with Clang’s `-O3` optimization, native performance is achieved. Native system headers and libraries can also be easily incorporated.

---

## How Java++ Works Under the Hood

Both the Java++ compiler and standard library are implemented in `jpp.jpp` and `jpp_std.jpp`. Compilation comprises:

* **Lexer** – The `Lexer` tokenizes `.jpp` files. It identifies comments, preprocessor commands, hex and decimal numbers, strings, and keywords.
* **Import** – Imports (such as `import jpp_std;`) are searched for in the current project folder, in `~/jpp-compiler/`, and/or in a local `libs/` folder. Identified imports are combined into the current compilation.
* **Compiler** – `CompilerState` takes the tokenized source and translates it to C11 code. Type mapping is performed (for example, `int` -> `int64_t`, `float` -> `double`, and `string` -> `String`). `impl` methods are restructured to `Struct_method(&self, ...)`, `for i in 0..n` is expanded out, `defer` statements are placed so that they run as a function scope is exited, and `{var}` string interpolations are transformed into calls to `jpp_fmt`.
* **Native Compilation** – The generated C11 file is natively compiled using `clang -O3`. Native compilation for the host computer and cross-compilation to other CPUs (by specifying `--target`) are supported.

---

## Language Features

### Simple Types & Methods
Structs, enums, and methods can all easily be created in Java++. Header files are not required:

    import jpp_std;

    struct Counter {
        value: int,
    }

    impl Counter {
        fn new(start: int) -> Counter {
            Counter c = { start };
            return c;
        }

        fn increment(self) {
            self.value = self.value + 1;
        }
    }

### String Interpolation
Native support for string interpolation is available. The `println` macro exploits C11’s `_Generic` facility to format strings, integers, floats, and booleans without format specifiers:

    let name = "Java++";
    let version = 1;
    println("{name} {version}.0 is running natively.");

### Error Management
Unlike Java, Java++ does not support exception-throwing. Instead, there is a `Result` type. Values can be wrapped in either `ok(...)` or `err(...)`. The `?` operator (corresponding to `jpp_try`) can be used to retrieve a value, or exit with an error message on failure:

    let content = File.read("config.json")?;
    println(content);

### Automatic Resource Release
`defer` actions can be set up to automatically run as a function scope is about to end, keeping resource cleanup next to where resources are obtained:

    fn process() {
        let items = IntList.new();
        defer free(items.items);

        items.push(42);
        println(items.get(0));
    }

### Integrated Testing & Benchmarking
Built-in testing and benchmarking capabilities exist:

    test "addition works" {
        let sum = 2 + 2;
        if (sum != 4) exit(1);
    }

    bench "loop speed" {
        let mut total = 0;
        for i in 0..1000000 {
            total = total + i;
        }
    }

---

## Standard Library (`jpp_std`)

Written in Java++, the standard library encompasses widely used data structures and system facilities:

* **Data Structures** – Dynamic `IntList` (including `.map` and `.filter` methods), `StringList`, and `Map` (key-value store).
* **String** – A dynamically allocated `String` type. Includes methods `.from`, `.concat`, and `jpp_fmt` for formatting.
* **Files and Arguments** – `File.read` and `File.write` enable file input and output. Command-line flags can be parsed using `Args.flag` and `Args.opt`.
* **Network and Data** – `Json.parse` and `Json.stringify`, `Http.get` and `Http.post`, and POSIX-compliant regular expression matching (`Regex.match`).
* **Time and Threads** – Precise monotonic clocks (`Time.now_ms`) and sleeping (`Time.sleep_ms`). Thread-safe `Channel` FIFOs are also available, using POSIX mutexes to coordinate threads.

---

## Included Toolchain

All project development, checking, and maintenance tools are included in one `jpp` application:

* **Compiler & Runner** – Compile to native code, cross-compile for differing CPU types, build and run source directly, or carry out fast syntax checks.
* **Test Runner** – Identify and execute `test` code sections within a file. Outcomes are shown as pass or fail.
* **REPL** – Evaluate and run source expressions and statements in a terminal.
* **Terminal-Based In-Built Editor** – Edit `.jpp` source files with a lightweight terminal editor (triggered by `jpp edit`), using raw `termios` mode.
* **Project and Dependency Control** – `jpp init` is used to create new projects, and `.jpp` libraries can be added to a project’s `libs/` folder using `jpp add`.

---

## Java++ vs. Java and Kotlin

| Feature | Java | Kotlin | Java++ (`jpp`) |
| :--- | :--- | :--- | :--- |
| **Compilation and Running** | Compiled to `.class` bytecode and run under the JVM (with JIT compilation) | Compiled to JVM bytecode (or native code using LLVM in Kotlin/Native) | Transpiled to C11 and natively compiled using Clang `-O3` optimization |
| **Memory Allocation** | Stop-the-world tracing garbage collection; heap size can be tuned | Garbage collection on JVM; Automatic Reference Counting on Kotlin/Native | Memory is manually allocated and deallocated; stack memory, pointers, and `defer` cleanup are used |
| **Cold Start and Binary Size** | Substantial JVM runtime is required, with an observable warm-up period | JVM runtime or large (>MB) native runtime binary | No cold-start latency; compact native binaries are generated |
| **Integration with C / System** | JNI or Project Panama FFM integration is required | JNI (on JVM) or cinterop interface definitions (on Native) | C headers can directly be `#include`d with zero-overhead access to C libraries |
| **Toolchain** | JDK and build tools (Maven/Gradle) plus external IDEs | JDK, Gradle, and Kotlin compiler daemon | All tools are combined in one self-hosted application (compiler, test runner, REPL, and terminal editor) |

---

## License

This project is licensed under the **GNU General Public License v3.0 (GPLv3)** — see the [LICENSE](LICENSE) file for details.
