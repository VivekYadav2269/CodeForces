#include <bits/stdc++.h>
using i64 = long long;

void solve() {
    int a, x, k;
    std::cin >> a >> x >> k;
    
    auto check = [&](i64 m) -> bool {
        i64 d = m / (k + 1);
        int r = m % (k + 1);
        
        i64 res = ((1LL << (d + 1)) - 1) * r + ((1LL << d) - 1) * (k + 1 - r);
        
        return res < m * x + a;
    };
    
    i64 l = 0, h = 30LL * (k + 1) + 1;
    while (l < h) {
        i64 m = (l + h + 1) / 2;
        
        if (check(m)) {
            l = m;
        } else {
            h = m - 1;
        }
    }
    std::cout << l * x + a << '\n';
}
    
int main() {
    std::ios::sync_with_stdio(false);
    std::cin.tie(nullptr);

    int t;
    std::cin >> t;
 
    while (t--) {
        solve();
    }
    
    return 0;
}