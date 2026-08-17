#include <iostream>
#include <thread>
#include <vector>
#include <stdexcept>
#include <chrono>

void worker(int id) {
    using namespace std::chrono_literals;
    std::this_thread::sleep_for((3 - id) * 100ms);   // stagger completion order
    if (id == 1) {
        throw std::runtime_error("worker 1 hit a bad value");
    }
    std::cout << "worker " << id << " done" << std::endl;
}

int main() {
    auto workers = std::vector<std::thread>{};
    for (int id = 0; id < 3; ++id) {
        workers.emplace_back(worker, id);
    }
    for (auto& t : workers) {
        t.join();
    }
    std::cout << "main: all workers joined" << std::endl;
}
