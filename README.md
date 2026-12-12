# Supernova
Supernova is a Just-In-Time (JIT) compiler based on LLVM 18 ORC v2. 
It was created as part of a master's thesis at MIM UW (University of Warsaw).
The Supernova Language supports:

- static types 
- structures
- unions
- references
- pointers
- arrays
- SIMD vector operations with broadcasting
- C++ <-> Supernova function calls compatible with the Windows x64 ABI

The Supernova project also provides its own interpreter for the custom intermediate representation (IR)
and JIT support.

## CLI Usage
Commands list:
```powershell
supernova.exe <file.sn> [--interpret] [--verbose]
supernova.exe run <file.sn> [--interpret] [--verbose]
supernova.exe --tests [tests_dir]
supernova.exe --abi [tests_dir]
supernova.exe --benchmarks [tests_dir]
supernova.exe --all [tests_dir]
supernova.exe --help
```

## Language Example
```cpp
struct Sample {
    int [4] values;
};

void normalize(Sample& s) {
    // Scalar broadcasting + branchless SIMD select (clamp to [0, 100])
    int [4] shifted = s.values + 10;
    s.values = select(shifted < 0, 0, select(shifted > 100, 100, shifted));
}

int main() {
    Sample s;
    s.values[0] = -30;
    s.values[1] = 15;
    s.values[2] = 85;
    s.values[3] = 140;

    normalize(s);
    print(s.values); // [0,25,95,100]
    return 0;
}
```

## Embedding in C++
```cpp
struct Sample {
    int values[4];
};

SupernovaCompiler compiler;
compiler.compile(source_code, false);

IRDataTypeManager* dtm = compiler.get_dtm();
TypeRef sample_ref = dtm->add_reference(dtm->get_struct("Sample"));

using NormalizeFn = void(*)(Sample&);
auto normalize = compiler.get_function<NormalizeFn>("normalize", { sample_ref });

Sample s{ { -30, 15, 85, 140 } };
normalize(s); // s.values is now { 0, 25, 95, 100 }

```

## Building (Windows x64)

### Prerequisites

- CMake 3.20 or newer
- Visual Studio 2022 (MSVC with C++20 support)
- LLVM 18 and Lua (e.g. installed via `vcpkg`)
- ANTLR4 C++ runtime (via `vcpkg`, or built locally and passed through `-DANTLR4_ROOT`)

### Build with CMake

If `VCPKG_ROOT` is set and `antlr4-runtime` is installed via `vcpkg`:

```powershell
cmake --preset windows-vcpkg
cmake --build --preset release
```

If you use a local ANTLR4 C++ runtime build:

```powershell
cmake -S . -B build -G "Visual Studio 17 2022" -A x64 `
  -DCMAKE_TOOLCHAIN_FILE="<vcpkg-root>/scripts/buildsystems/vcpkg.cmake" `
  -DANTLR4_ROOT="<path-to-antlr4-cpp-runtime>"
cmake --build build --config Release
```

The built executable is located at `build/Release/supernova.exe` (together with the required runtime DLLs copied by `vcpkg`).

### Regenerating the Parser

If you modify `src/grammar/Grammar.g4`, regenerate the ANTLR4 C++ files (requires Java):

```powershell
java -jar tools/antlr-4.13.2-complete.jar -Dlanguage=Cpp -Xexact-output-dir -o src/grammar/generated src/grammar/Grammar.g4
```

### Benchmark Reference DLLs

When running `--benchmarks`, the benchmark suite loads `ClangAOT_SSE2.dll` and `ClangAOT_AVX2.dll` from the current working directory.
Build both reference libraries from `src/benchmarks/ClangAOTBenchmarks.cpp` using Clang 18 (tested with Clang 18.1.6):

```powershell
clang++ -shared -O3 -std=c++20 -mno-avx -msse2 src/benchmarks/ClangAOTBenchmarks.cpp -o ClangAOT_SSE2.dll
clang++ -shared -O3 -std=c++20 -mavx2 -mfma src/benchmarks/ClangAOTBenchmarks.cpp -o ClangAOT_AVX2.dll
```

Note: `benchmark_results.csv` tracked in this repository comes from a sample control run. The full measurement tables analyzed in the thesis are reported in Chapter 6 of the thesis document.

## Repository Structure

```text
.
├── CMakeLists.txt
├── CMakePresets.json
├── LICENSE
├── src/
│   ├── ast/         # Abstract Syntax Tree nodes
│   ├── frontend/    # ANTLR4 listener, AST builder, and error reporting
│   ├── ir/          # Custom IR, type system, pruned SSA conversion, inliner, and IR interpreter
│   ├── codegen/     # IR to LLVM IR translation, SIMD/broadcasting, and Windows x64 ABI handling
│   ├── compiler/    # SupernovaCompiler embeddable JIT and interpreter facade
│   ├── cli/         # Command-line interface (SupernovaCLI)
│   ├── grammar/     # Grammar.g4 and generated ANTLR4 C++ lexer/parser
│   ├── testing/     # Language test runner, Win64 ABI tests, and JIT interop test suites
│   └── benchmarks/  # Benchmark harness (Supernova JIT vs Lua vs C++ / Clang AOT)
├── tests/           # Language test cases (.sn) and benchmark scripts (tests/benchmarks/)
├── examples/        # Example programs
└── tools/           # ANTLR 4.13.2 jar for regenerating the parser
```

## License

This project is licensed under the MIT License. See [LICENSE](LICENSE) for details.