# 3. panic across threads

Three worker threads, one of which fails partway through. In C++ that's an
uncaught exception escaping a thread's entry function. In Rust it's a panic
inside a spawned closure. Does the whole program go down, or just the one
thread?

## C++

```bash
g++ -std=c++23 -Wall -Wextra threads.cxx -o threads-c++ -pthread && ./threads-c++
```

```
worker 2 done
terminate called after throwing an instance of 'std::runtime_error'
  what():  worker 1 hit a bad value
```

Exit code 134. `worker 0` (staggered to finish last) never gets to run its
`std::cout` line, `main` never gets past the first `join()` — the exception
escaping the thread function calls `std::terminate()`, which tears down the
*entire process*, other threads included.

## Rust

```bash
rustc --edition 2024 threads.rs -o threads-rust && ./threads-rust
```

```
worker 2 done

thread '<unnamed>' (29966) panicked at threads.rs:8:9:
worker 1 hit a bad value
note: run with `RUST_BACKTRACE=1` environment variable to display a backtrace
worker 0 done
main: worker 0 joined normally
main: worker 1 panicked: worker 1 hit a bad value
main: worker 2 joined normally
main: all workers joined
```

Exit code 0. `worker 0` and `worker 2` both finish. `JoinHandle::join()` on
the panicked thread returns `Err` carrying the panic payload instead of
`Ok(())` — the panic is contained to the thread it happened in, and `main`
decides what to do about it.

## Toolchain

g++ (GCC) 16.1.0 · rustc 1.97.1, edition 2024
