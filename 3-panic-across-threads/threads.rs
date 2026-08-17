use std::thread;
use std::time::Duration;

fn worker(id: i32) {
    thread::sleep(Duration::from_millis((3 - id as u64) * 100)); // stagger completion order
    if id == 1 {
        let reason = "worker 1 hit a bad value";
        panic!("{reason}");
    }
    println!("worker {id} done");
}

fn main() {
    let workers: Vec<_> = (0..3).map(|id| thread::spawn(move || worker(id))).collect();

    for (id, handle) in workers.into_iter().enumerate() {
        match handle.join() {
            Ok(()) => println!("main: worker {id} joined normally"),
            Err(payload) => {
                let reason: Option<&String> = payload.downcast_ref();
                match reason {
                    Some(reason) => println!("main: worker {id} panicked: {reason}"),
                    None => println!("main: worker {id} panicked: unknown panic"),
                }
            }
        }
    }
    println!("main: all workers joined");
}
