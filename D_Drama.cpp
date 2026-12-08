#include <bits/stdc++.h>
using i64 = long long;

constexpr int inf = 1E5 + 1;

void solve() {
    int n;
    std::cin >> n;
    
    std::vector <int> a(n);
    int OR = 0;
    for (int i = 0; i < n; i++) {
        std::cin >> a[i];
        OR |= a[i];
    }
    
    std::vector <int> dp(128, inf);
    dp[0] = 0;
    for (const int v : a) {
        for (int i = 0; i < 128; i++) {
            dp[i | v] = std::min(dp[i | v], dp[i] + 1);
        }
    }
    
    int ans = 0;
    for (int i = 0; i < 7; i++) {
        int x = 0, cnt = 0;
        for (const int v : a) {
            if (v >> i & 1) {
                cnt++;
                x |= v;
            }
        }
        
        if (cnt) {
            for (int j = 0; j < 128; j++) {
                if (dp[j] != inf && (j | x) >> (i + 1) == OR >> (i + 1) && !(j >> i & 1)) {
                    ans = std::max(ans, n - dp[j] - cnt);
                }
            }
        }
    }
    std::cout << ans << '\n';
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