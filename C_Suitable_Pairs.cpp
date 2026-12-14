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
    
    std::vector <int> a(n);
    for (int i = 0; i < n; i++) {
        std::cin >> a[i];
    }
    
    std::map <int, std::array <int, 2>> mp;
    fenwick <int> fen(n);
    int ans = 0;
    for (int i = 0; i < n; i++) {
        auto& [l, r] = mp[a[i]];
        
        if (l) {
            if (fen.query(l + 1, i) == i - l) {
                ans++;
            }
        }
        if (r) {
            if (fen.query(r + 1, i) == i - r) {
                ans++;
            }
        }
        
        if (r) {
            fen.add(r, -1);
        }
        
        fen.add(i + 1, 1);
        l = r;
        r = i + 1;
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