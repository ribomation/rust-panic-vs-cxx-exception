fn parse_number(s: &str) -> Result<i32, String> {
    let value: i32 = s.parse().map_err(|_| format!("not a number: {s}"))?;
    if value < 0 {
        return Err(format!("must be non-negative: {s}"));
    }
    Ok(value)
}

fn compute(s: &str) -> Result<i32, String> {
    let n = parse_number(s)?;
    Ok(n * 2)
}

fn main() {
    for input in ["21", "-5", "abc"] {
        match compute(input) {
            Ok(n) => println!("{input:?} -> {n}"),
            Err(e) => println!("{input:?} -> error: {e}"),
        }
    }
}
