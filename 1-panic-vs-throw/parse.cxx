#include <iostream>
#include <stdexcept>

int parse_positive(int n) {
    if (n < 0) {
        throw std::invalid_argument("expected a non-negative number, got " + std::to_string(n));
    }
    return n;
}

int main() {
    std::cout << "parsed: " << parse_positive(5) << std::endl;
    std::cout << "parsed: " << parse_positive(-3) << std::endl;
    std::cout << "unreachable" << std::endl;
}
