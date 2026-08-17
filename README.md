# Rust panic vs C++ exception

Runnable companion code for the article
[*När Rust gör panik gör C++ ett undantag*](https://www.ribomation.se/blog/2026/nar-rust-gor-panik-gor-cxx-ett-undantag/)
(in Swedish).

Five programs comparing `panic!` to `throw`, starting from the assumption
that they're equivalent and ending somewhere else. Every output quoted in
the article and in the per-directory READMEs was produced by actually
running these programs.

## Build

One file per program, no Cargo, no CMake, no external crates:

```bash
g++ -std=c++23 -Wall -Wextra pgm.cxx -o pgm-c++ && ./pgm-c++
rustc --edition 2024 pgm.rs -o pgm-rust && ./pgm-rust
```

Each directory has a README with the exact commands and the exact output.

## Contents

| # | Topic | What it shows |
|---|---|---|
| 1 | [panic! vs throw](1-panic-vs-throw/) | Same shape of crash, different diagnostics |
| 2 | [Drop vs destructor](2-drop-vs-destructor/) | Cleanup order during unwinding, both languages match |
| 3 | [panic across threads](3-panic-across-threads/) | A C++ thread exception kills the whole process; a Rust thread panic doesn't |
| 4 | [panic is closer to terminate than to throw](4-panic-is-not-exception/) | `panic=abort` reproduces C++'s uncaught-exception behavior exactly; the Rust default does more |
| 5 | [Result\<T,E\> vs std::expected\<T,E\>](5-result-vs-expected/) | The actual recoverable-error mechanism in both languages |

## Toolchain

g++ (GCC) 16.1.0 · rustc 1.97.1, edition 2024
