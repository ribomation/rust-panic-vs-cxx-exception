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
    outer();   // nothing catches this
    std::cout << "unreachable" << std::endl;
}
