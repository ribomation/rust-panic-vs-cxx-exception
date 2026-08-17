struct Trace {
    name: &'static str,
}

impl Trace {
    fn new(name: &'static str) -> Self {
        println!("  enter {name}");
        Trace { name }
    }
}

impl Drop for Trace {
    fn drop(&mut self) {
        println!("  exit {}", self.name);
    }
}

fn inner() {
    let _t = Trace::new("inner");
    let reason = "something went wrong in inner()";
    panic!("{reason}");
}

fn outer() {
    let _t = Trace::new("outer");
    inner();
}

fn main() {
    outer(); // nothing catches this
    println!("unreachable");
}
