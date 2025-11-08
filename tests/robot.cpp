#include <iostream>
#include <vector>

#include "walk.h"

int main() {
    int steps = 0;
    int n = 0;
    if (!(std::cin >> steps >> n)) {
        return 0;
    }

    std::vector<int> gold(2 * n);
    std::vector<int> value(n);
    for (int i = 0; i < n; ++i) {
        std::cin >> gold[2 * i] >> gold[2 * i + 1] >> value[i];
    }

    DATA_STRUCTURE::walk w(steps, n, gold.data(), value.data());
    std::cout << w.get_value() << std::endl;
    return 0;
}

