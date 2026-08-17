#include <iostream>
#include <iomanip>
#include <expected>
#include <string>
#include <charconv>

auto parse_number(const std::string& s) -> std::expected<int, std::string> {
    auto value = 0;
    auto [ptr, ec] = std::from_chars(s.data(), s.data() + s.size(), value);
    if (ec != std::errc{} || ptr != s.data() + s.size()) {
        return std::unexpected("not a number: " + s);
    }
    if (value < 0) {
        return std::unexpected("must be non-negative: " + s);
    }
    return value;
}

auto compute(const std::string& s) -> std::expected<int, std::string> {
    return parse_number(s).and_then([](int n) -> std::expected<int, std::string> {
        return n * 2;
    });
}

int main() {
    for (const auto& input : {"21", "-5", "abc"}) {
        auto result = compute(input);
        if (result.has_value()) {
            std::cout << std::quoted(input) << " -> " << result.value() << std::endl;
        } else {
            std::cout << std::quoted(input) << " -> error: " << result.error() << std::endl;
        }
    }
}
