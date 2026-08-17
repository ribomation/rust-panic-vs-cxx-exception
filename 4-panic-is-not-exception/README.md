# 4. panic is closer to terminate than to throw

The same `Trace`/`inner`/`outer` program as directory 2, but this time
nothing catches anything. Compiled three ways: C++ as-is, Rust with the
default panic strategy (`panic=unwind`), and Rust with `panic=abort`.

## C++, uncaught

```bash
g++ -std=c++23 -Wall -Wextra uncaught.cxx -o uncaught-c++ && ./uncaught-c++
```

```
  enter outer
  enter inner
terminate called after throwing an instance of 'std::runtime_error'
  what():  something went wrong in inner()
```

Exit code 134. No `exit` lines — GCC calls `std::terminate()` without
unwinding the stack, so the traces' destructors never run.

## Rust, default (panic=unwind)

```bash
rustc --edition 2024 uncaught.rs -o uncaught-rust && ./uncaught-rust
```

```
  enter outer
  enter inner

thread 'main' (28206) panicked at uncaught.rs:21:5:
something went wrong in inner()
note: run with `RUST_BACKTRACE=1` environment variable to display a backtrace
  exit inner
  exit outer
```

Exit code 101 (not aborted). Even with nothing to catch it, Rust's default
strategy still unwinds and runs `Drop` on the way out — cleanup happens
regardless of whether anyone's listening.

## Rust, panic=abort

```bash
rustc --edition 2024 -C panic=abort uncaught.rs -o uncaught-abort-rust && ./uncaught-abort-rust
```

```
  enter outer
  enter inner

thread 'main' (28234) panicked at uncaught.rs:21:5:
something went wrong in inner()
note: run with `RUST_BACKTRACE=1` environment variable to display a backtrace
```

Exit code 134 — same as the C++ run. No `exit` lines here either: with
`panic=abort` there's no unwinding at all, `Drop` never runs, the process
just aborts. This is the mode that actually matches C++'s uncaught-exception
behavior; the default `panic=unwind` is doing more work than C++'s
`std::terminate()` does.

## Toolchain

g++ (GCC) 16.1.0 · rustc 1.97.1, edition 2024
