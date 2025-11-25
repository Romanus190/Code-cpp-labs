#include <cmath>
#include <cstdint>
#include <iostream>

uint32_t isqrt(uint32_t n) {
    return static_cast<uint32_t>(std::sqrt(static_cast<double>(n)));
}
void print_factorization(uint32_t n) {
    bool first = true;
    auto print = [&first](uint32_t factor) {
        if (!first) {
            std::cout << '*';
        }
        std::cout << factor;
        first = false;
    };
    if (n <= 1) {
        print(n);
    } else {
        for (; n % 2 == 0; n /= 2) {
            print(2);
        }
        uint32_t i = 3;
        uint32_t n_sqrt = isqrt(n);
        while (i <= n_sqrt) {
            if (n % i == 0) {
                do {
                    print(i);
                    n /= i;
                } while (n % i == 0);
                n_sqrt = isqrt(n);
            }
            i += 2;
        }
        if (n > 1) {
            print(n);
        }
    }
    std::cout << '\n';
}
int main() {
    uint32_t n;
    std::cin >> n;
    print_factorization(n);
}