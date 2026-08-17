#include <iostream>
#include <stdexcept>
#include <string>

struct Trace {
    std::string name;
    explicit Trace(std::string n) : name(std::move(n)) {
        std::cout << "  enter " << name << std::endl;
    }
    ~Trace() {
        std::cout << "  exit " << name << std::endl;
    }
};

void inner() {
    auto t = Trace("inner");
    throw std::runtime_error("something went wrong in inner()");
}

void outer() {
    auto t = Trace("outer");
    inner();
}

int main() {
    try {
        outer();
    } catch (const std::exception& e) {
        std::cout << "caught: " << e.what() << std::endl;
    }
    std::cout << "still running" << std::endl;
}
