#include <iostream>
#include <set>

struct Interval {
    int l, r;
    bool operator<(const Interval& other) const {
        if (l != other.l) return l < other.l;
        return r < other.r;
    }
};

int main() {
    std::ios::sync_with_stdio(false);
    std::cin.tie(nullptr);

    int n;
    if (!(std::cin >> n)) return 0;

    std::set<Interval> intervals;
    while (n--) {
        char op;
        std::cin >> op;
        if (op == 'A') {
            int l, r;
            std::cin >> l >> r;
            
            auto it = intervals.lower_bound({l, -1});
            if (it != intervals.begin()) {
                auto it_prev = std::prev(it);
                if (it_prev->r >= l) {
                    it = it_prev;
                }
            }

            int count = 0;
            while (it != intervals.end() && it->l <= r) {
                if (it->r >= l) {
                    it = intervals.erase(it);
                    count++;
                } else {
                    ++it;
                }
            }
            intervals.insert({l, r});
            std::cout << count << "\n";
        } else if (op == 'B') {
            std::cout << (int)intervals.size() << "\n";
        }
    }

    return 0;
}
