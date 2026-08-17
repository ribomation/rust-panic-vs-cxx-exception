# 2. Drop vs destructor during unwinding

A `Trace` type that logs on entry and on cleanup, nested two calls deep,
with the innermost call throwing/panicking and a handler at the top that
catches it. Do the traces clean up in the right order before the handler
runs?

## C++

```bash
g++ -std=c++23 -Wall -Wextra unwind.cxx -o unwind-c++ && ./unwind-c++
```

```
  enter outer
  enter inner
  exit inner
  exit outer
caught: something went wrong in inner()
still running
```

Destructors run in reverse-of-construction order as the stack unwinds, then
the `catch` block runs, then execution continues normally past it.

## Rust

```bash
rustc --edition 2024 unwind.rs -o unwind-rust && ./unwind-rust
```

```
  enter outer
  enter inner

thread 'main' (28108) panicked at unwind.rs:23:5:
something went wrong in inner()
note: run with `RUST_BACKTRACE=1` environment variable to display a backtrace
  exit inner
  exit outer
caught: something went wrong in inner()
still running
```

Same cleanup order via `Drop`, same continuation afterwards via
`std::panic::catch_unwind`. One difference: Rust prints the panic diagnostic
to stderr regardless of whether something ends up catching it — C++ produces
no output at all for a caught exception unless the handler logs it itself.

## Toolchain

g++ (GCC) 16.1.0 · rustc 1.97.1, edition 2024
