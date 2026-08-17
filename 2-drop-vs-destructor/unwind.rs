use std::panic;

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
    let result = panic::catch_unwind(|| outer());
    match result {
        Ok(()) => println!("no panic"),
        Err(payload) => {
            let reason: Option<&String> = payload.downcast_ref();
            match reason {
                Some(reason) => println!("caught: {reason}"),
                None => println!("caught: unknown panic"),
            }
        }
    }
    println!("still running");
}
