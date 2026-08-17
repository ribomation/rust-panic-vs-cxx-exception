# 5. Result<T, E> vs std::expected<T, E>

The recoverable-error case: parse a string to a non-negative integer, double
it, report an error message otherwise. This is the comparison the panic vs.
exception framing skips — the thing you reach for instead of a panic/throw
when the caller is expected to handle failure.

## C++ (C++23)

```bash
g++ -std=c++23 -Wall -Wextra compute.cxx -o compute-c++ && ./compute-c++
```

```
"21" -> 42
"-5" -> error: must be non-negative: -5
"abc" -> error: not a number: abc
```

`std::expected<int, std::string>` carries the error in the return type.
`.and_then()` chains a fallible step onto another without an intermediate
`if (!result) return ...` — the monadic C++23 answer to Rust's `?`.

## Rust

```bash
rustc --edition 2024 compute.rs -o compute-rust && ./compute-rust
```

```
"21" -> 42
"-5" -> error: must be non-negative: -5
"abc" -> error: not a number: abc
```

Identical output — `{input:?}` (Rust's `Debug` formatting for `&str`) quotes the
same way `std::quoted` does on the C++ side. `parse_number(s)?` inside `compute` does the same job as
the `.and_then()` chain: propagate `Err` immediately, keep going only on
`Ok`. No panic, no throw, no unwinding anywhere in this file — the failure
is just a value.

## Toolchain

g++ (GCC) 16.1.0 · rustc 1.97.1, edition 2024
