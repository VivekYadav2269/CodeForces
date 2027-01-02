#include <bits/stdc++.h>
using i64 = long long;

void solve() {
    int n;
    std::cin >> n;
    
    std::vector <int> l(n), r(n);
    for (int i = 0; i < n; i++) {
        std::cin >> l[i] >> r[i];
    }
    
    std::vector adj(n, std::vector <int> ());
    for (int i = 0; i < n - 1; i++) {
        int u, v;
        std::cin >> u >> v;
        u--;
        v--;
        
        adj[u].push_back(v);
        adj[v].push_back(u);
    }
    
    std::vector <int> a(n);
    std::vector <i64> dp(n);
    auto dfs = [&](auto& self, int u, int p) -> void {
        int max = -1;
        for (const int& v : adj[u]) {
            if (v == p) {
                continue;
            }
            self(self, v, u);
            max = std::max(max, a[v]);
        }
        
        if (max < l[u]) {
            a[u] = l[u];
        } else if (max <= r[u]) {
            a[u] = max;
        } else {
            a[u] = r[u];
        }
        
        for (const int& v: adj[u]) {
            if (v == p) {
                continue;
            }
            dp[u] += dp[v] + std::max(0, a[v] - a[u]);
        }
    };
    dfs(dfs, 0, -1);
    
    std::cout << a[0] + dp[0] << '\n';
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