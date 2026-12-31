#include <bits/stdc++.h>
using i64 = long long;

struct HLD {
    int n = 0;
    int root = -1;
    int cur = 0;

    std::vector <int> siz, heavy;
    std::vector <int> top, dep, par;
    std::vector <int> in, out, ord;

    std::vector <std::vector <int>> adj;

    HLD() = default;

    explicit HLD(int n_) {
        init(n_);
    }

    void init(int n_) {
        n = n_;
        root = -1;
        cur = 0;

        siz.assign(n, 0);
        heavy.assign(n, -1);

        top.assign(n, 0);
        dep.assign(n, 0);
        par.assign(n, -1);

        in.assign(n, 0);
        out.assign(n, 0);
        ord.assign(n, 0);

        adj.assign(n, {});
    }

    void addEdge(int u, int v) {
        adj[u].push_back(v);
        adj[v].push_back(u);
    }

    void build(int root_ = 0) {
        root = root_;
        cur = 0;
        
        par[root] = -1;
        dep[root] = 0;
        
        dfs1(root);
        dfs2(root, root);
    }
    
    void dfs1(int u) {
        siz[u] = 1;
        heavy[u] = -1;
        
        int maxSize = 0;
        for (const int& v: adj[u]) {
            if (v == par[u]) {
                continue;
            }
            
            par[v] = u;
            dep[v] = dep[u] + 1;
            dfs1(v);
            siz[u] += siz[v];
            if (maxSize < siz[v]) {
                maxSize = siz[v];
                heavy[u] = v;
            }
        }
    }
    
    void dfs2(int u, int chainHead) {
        top[u] = chainHead;
        in[u] = cur;
        ord[cur] = u;
        cur++;
        
        if (heavy[u] != -1) {
            dfs2(heavy[u], chainHead);
        }
        
        for (const int& v : adj[u]) {
            if (v == par[u] || v == heavy[u]) {
                continue;
            }
            
            dfs2(v, v);
        }
        
        out[u] = cur;
    }
    
    bool isAncestor(int u, int v) const {
        return in[u] <= in[v] && in[v] < out[u];
    }

    int lca(int u, int v) const {
        while (top[u] != top[v]) {
            if (dep[top[u]] < dep[top[v]]) {
                std::swap(u, v);
            }
            u = par[top[u]];
        }
        return dep[u] < dep[v] ? u : v;
    }

    int dist(int u, int v) const {
        return dep[u] + dep[v] - 2 * dep[lca(u, v)];
    }

    int distVertices(int u, int v) const {
        return dist(u, v) + 1;
    }

    int jump(int u, int k) const {
        if (k < 0 || dep[u] < k) {
            return -1;
        }

        int targetDepth = dep[u] - k;
        while (dep[top[u]] > targetDepth) {
            u = par[top[u]];
        }
        return ord[in[u] - dep[u] + targetDepth];
    }

    int kthOnPath(int u, int v, int k) const {
        int w = lca(u, v);
        int l = dep[u] - dep[w], r = dep[v] - dep[w];
        int tot = l + r;
        if (k < 0 || k > tot) {
            return -1;
        }

        if (k <= l) {
            return jump(u, k);
        }

        return jump(v, tot - k);
    }

    int rootedParent(int r, int u) const {
        if (u == r) {
            return u;
        }

        if (!isAncestor(u, r)) {
            return par[u];
        }

        return jump(r, dep[r] - dep[u] - 1);
    }

    int rootedSize(int r, int u) const {
        if (u == r) {
            return n;
        }

        if (!isAncestor(u, r)) {
            return siz[u];
        }

        int c = rootedParent(r, u);

        return n - siz[c];
    }

    int rootedLca(int u, int v, int r) const {
        return lca(u, v) ^ lca(v, r) ^ lca(r, u);
    }
};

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
    
    std::vector a(n, std::vector <int> ());
    for (int i = 0; i < n; i++) {
        int x;
        std::cin >> x;
        x--;
        
        a[x].push_back(i);
    }
    
    HLD hld(n);
    for (int i = 0; i < n - 1; i++) {
        int u, v;
        std::cin >> u >> v;
        u--;
        v--;
        
        hld.addEdge(u, v);
    }
    hld.build();
    
    fenwick <int> fen(n);
    for (int i = n - 1; i >= 0; i--) {
        for (const int& v : a[i]) {
            int l = hld.in[v] - 1, r = hld.out[v];
            int x = 0;
            if (l != -1) {
                x += fen.query(0, l);
            }
            if (r != n) {
                x += fen.query(r, n - 1);
            }
            
            if (x) {
                std::cout << v + 1 << '\n';
                return;
            }
        }
        
        for (const int& v : a[i]) {
            fen.add(hld.in[v], 1);    
        }
    }
    std::cout << "0\n";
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