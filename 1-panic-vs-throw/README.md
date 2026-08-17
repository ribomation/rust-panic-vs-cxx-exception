# 1. panic! vs throw

Same shape of bug in both languages: a function rejects bad input by abandoning
normal control flow instead of returning. Uncaught, both crash the process —
but the diagnostics look different.

## C++

```bash
g++ -std=c++23 -Wall -Wextra parse.cxx -o parse-c++ && ./parse-c++
```

```
parsed: 5
terminate called after throwing an instance of 'std::invalid_argument'
  what():  expected a non-negative number, got -3
```

Exit code 134 (SIGABRT). `std::invalid_argument` propagates out of `main`
uncaught, `std::terminate()` is invoked, and the process aborts.

## Rust

```bash
rustc --edition 2024 parse.rs -o parse-rust && ./parse-rust
```

```
parsed: 5

thread 'main' (19873) panicked at parse.rs:3:9:
expected a non-negative number, got -3
note: run with `RUST_BACKTRACE=1` environment variable to display a backtrace
```

Exit code 101. Same shape: normal flow abandoned, process ends non-zero, a
diagnostic points at the failure site.

## Toolchain

g++ (GCC) 16.1.0 · rustc 1.97.1, edition 2024
