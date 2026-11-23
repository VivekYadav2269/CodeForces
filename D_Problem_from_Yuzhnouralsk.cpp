#include <bits/stdc++.h>
using i64 = long long;

template <class T>
struct fenwick {
    int n;
    std::vector <T> f;
    
    fenwick() : n(0) {}
    fenwick(int N) : n(N), f(n + 1, T{}) {}
    fenwick(std::vector <T> const &F) : n(F.size()), f(n + 1, T{}) {
        for (int i = 0; i < n; i++) {
            add(i, F[i]);
        }
    }
    
    void add(int x, const T &F) {
        for (int i = x + 1; i <= n; i += i & -i) {
            f[i] = f[i] + F;
        }
    }
    
    T sum(int x) {
        T res{};
        for (int i = x + 1; i > 0; i -= i & -i) {
            res = res + f[i];
        }
        return res;
    }
    
    T query(int l, int r) {
        return sum(r) - sum(l - 1);
    }
};

void solve() {
    int n;
    std::cin >> n;
    
    std::vector <i64> pre(n);
    for (int i = 0; i < n; i++) {
        int x;
        std::cin >> x;
        
        if (i) {
            pre[i] = pre[i - 1];
        }
        pre[i] += x;
    }
    
    std::vector <int> ord(n);
    std::iota(ord.begin(), ord.end(), 0);
    std::ranges::sort(ord, [&](int i, int j) {
        return std::tie(pre[i], i) < std::tie(pre[j], j);
    });
    
    if (pre[ord[0]] < 0) {
        std::cout << "-1\n";
        return;
    }
    
    fenwick <int> fen(n);
    i64 ans = 0;
    for (int i = 0; i < n; i++) {
        ans += fen.query(ord[i], n - 1);
        fen.add(ord[i], 1);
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