#include <bits/stdc++.h>
using i64 = long long;

const int mod = 998244353;
const int N = 1E6 + 7;

int Add(int x, int y) {
    x += y;
    if (x >= mod) {
        x -= mod;
    }
    return x;
}

int Sub(int x, int y) {
    x -= y;
    if (x < 0) {
        x += mod;
    }
    return x;
}

int Mul(int x, int y) {
    return 1LL * x * y % mod;
}

int Power(int x, int y) {
    int ans = 1;
    for (; y != 0; x = Mul(x, x), y >>= 1) {
        if (y & 1) {
            ans = Mul(ans, x);
        }
    }
    return ans;
}

std::vector <int> Fact(N), Inv(N), invFact(N);

void comb() {
    Fact[0] = 1, Inv[0] = 1, invFact[0] = 1;
    Fact[1] = 1, Inv[1] = 1, invFact[1] = 1;
    for (int i = 2; i < N; i++) {
        Inv[i] = Sub(0, Mul(Inv[mod % i], mod / i));
        Fact[i] = Mul(Fact[i - 1], i);
        invFact[i] = Mul(invFact[i - 1], Inv[i]);
    }
}

int C(int n, int r) {
    if (n < 0 || r < 0 || n < r) {
        return 0;
    }
    return Mul(Fact[n], Mul(invFact[n - r], invFact[r]));
}

void solve() {
    int n;
    std::cin >> n;
    
    std::map <int, int> mp;
    for (int i = 0; i < n; i++) {
        int x;
        std::cin >> x;
        mp[x]++;
    }
    
    int ans = Fact[n], tot = Mul(n - 1, n);
    for (const auto& [_, cnt] : mp) {
        tot = Sub(tot, Mul(cnt, cnt - 1));        
    }
    ans = Add(ans, Mul(Fact[n - 1], tot));
    
    std::cout << ans << '\n';
}
    
int main() {
    std::ios::sync_with_stdio(false);
    std::cin.tie(nullptr);

    comb();

    int t;
    std::cin >> t;
 
    while (t--) {
        solve();
    }
    
    return 0;
}