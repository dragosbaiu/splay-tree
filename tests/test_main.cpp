#include "test_framework.hpp"

int main() {
    test_edge_cases();
    test_random();

    if (failures != 0) {
        std::cerr << failures << " check(s) failed\n";
        return 1;
    }
    std::cout << "All tests passed\n";
    return 0;
}
