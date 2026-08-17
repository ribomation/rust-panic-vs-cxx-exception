fn parse_positive(n: i32) -> i32 {
    if n < 0 {
        panic!("expected a non-negative number, got {n}");
    }
    n
}

fn main() {
    println!("parsed: {}", parse_positive(5));
    println!("parsed: {}", parse_positive(-3));
    println!("unreachable");
}
