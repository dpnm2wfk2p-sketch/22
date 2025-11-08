#include "walk.h"

#include <vector>

namespace DATA_STRUCTURE {

void walk::print_para() {
    std::cout << steps << std::endl;
    for (int i = 0; i < gold_num; i++) {
        std::cout << *(gold + 2 * i) << " " << *(gold + 2 * i + 1) << " " << *(gold_value + i) << std::endl;
    }
}

int walk::compute_distance(int i, int x, int y) {
    int target_x = *(gold + 2 * i);
    int target_y = *(gold + 2 * i + 1);

    int dx = target_x - x;
    if (dx < 0)
        dx = -dx;
    int dy = target_y - y;
    if (dy < 0)
        dy = -dy;

    int step_x = dx / 2;
    if (dx % 2 != 0)
        ++step_x;
    int step_y = dy / 2;
    if (dy % 2 != 0)
        ++step_y;

    return step_x + step_y;
}

int walk::get_value() {
    int max_value = 0;
    q.clear();

    struct element start;
    start.steps = steps;
    start.value = 0;
    start.x = 0;
    start.y = 0;
    start.get_gold.clear();
    q.push(start);

    std::vector<long long> state_key;
    std::vector<int> state_best_value;

    auto encode = [&](int s, int x, int y, unordered_set<int>& collected) -> long long {
        int mask = 0;
        for (int i = 0; i < gold_num; ++i) {
            if (collected.find(i)) {
                mask |= (1 << i);
            }
        }
        long long result = static_cast<long long>(s);
        result = result * 10000 + x + 2000;
        result = result * 10000 + y + 2000;
        result = result * 1048576 + mask;
        return result;
    };

    auto should_push = [&](long long key, int value) -> bool {
        for (size_t idx = 0; idx < state_key.size(); ++idx) {
            if (state_key[idx] == key) {
                if (value > state_best_value[idx]) {
                    state_best_value[idx] = value;
                    return true;
                }
                return false;
            }
        }
        state_key.push_back(key);
        state_best_value.push_back(value);
        return true;
    };

    should_push(encode(steps, 0, 0, start.get_gold), 0);

    const int dirs[4][2] = {{1, 0}, {-1, 0}, {0, 1}, {0, -1}};

    while (!q.empty()) {
        struct element cur = q.top();
        q.pop();

        if (cur.value > max_value)
            max_value = cur.value;
        if (cur.steps == 0)
            continue;

        for (int d = 0; d < 4; ++d) {
            for (int len = 1; len <= 2; ++len) {
                struct element nxt = cur;
                nxt.x = cur.x + dirs[d][0] * len;
                nxt.y = cur.y + dirs[d][1] * len;
                nxt.steps = cur.steps - 1;

                for (int i = 0; i < gold_num; ++i) {
                    if (nxt.get_gold.find(i))
                        continue;
                    int gx = *(gold + 2 * i);
                    int gy = *(gold + 2 * i + 1);
                    if (nxt.x == gx && nxt.y == gy) {
                        nxt.get_gold.insert(i);
                        nxt.value += *(gold_value + i);
                    }
                }

                if (nxt.value > max_value)
                    max_value = nxt.value;

                bool can_continue = false;
                for (int i = 0; i < gold_num; ++i) {
                    if (!nxt.get_gold.find(i)) {
                        int need = compute_distance(i, nxt.x, nxt.y);
                        if (need <= nxt.steps) {
                            can_continue = true;
                            break;
                        }
                    }
                }

                if (!can_continue && nxt.steps > 0)
                    continue;

                long long key = encode(nxt.steps, nxt.x, nxt.y, nxt.get_gold);
                if (should_push(key, nxt.value))
                    q.push(nxt);
            }
        }
    }

    return max_value;
}

}