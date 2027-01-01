#include <bits/stdc++.h>
using i64 = long long;

constexpr int inf = 1E9;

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
        int a = lca(u, v);
        int b = lca(u, r);
        int c = lca(v, r);

        int ans = a;

        if (dep[b] > dep[ans]) {
            ans = b;
        }
        if (dep[c] > dep[ans]) {
            ans = c;
        }

        return ans;
    }
};

template <class Node> 
struct SegmentTree { 
    int n; 
    Node identity; 
    std::vector <Node> tree; 

    SegmentTree() : n(0), identity(Node()) {}

    explicit SegmentTree(int n_, const Node& x = Node(), const Node& id = Node()) : identity(id) {
        init(n_, x);
    }

    template <class T>
    explicit SegmentTree(const std::vector <T>& a, const Node& id = Node()) : identity(id) {
        init(a);
    }

    template <class T> 
    void init(const std::vector <T>& a) { 
        n = a.size(); 
        tree.assign(4 << std::__lg(n), identity); 
        build(1, 0, n, a); 
    } 

    void init(int n_, const Node& value = Node()) { 
        n = n_; 
        tree.assign(4 << std::__lg(n), identity); 
        std::vector <Node> a(n, value); 
        build(1, 0, n, a); 
    } 

    template <class T> 
    void build(int p, int l, int r, const std::vector <T>& a) { 
        if (r - l == 1) { 
            tree[p] = a[l]; 
            return; 
        } 

        int m = (l + r) >> 1; 

        build(p << 1, l, m, a); 
        build(p << 1 | 1, m, r, a); 

        merge(p); 
    } 

    void merge(int p) { 
        tree[p] = tree[p << 1] + tree[p << 1 | 1]; 
    } 

    void modify(int p, int l, int r, int x, const Node& value) { 
        if (r - l == 1) { 
            tree[p] = value; 
            return; 
        } 

        int m = (l + r) >> 1; 

        if (x < m) { 
            modify(p << 1, l, m, x, value); 
        } else { 
            modify(p << 1 | 1, m, r, x, value); 
        } 

        merge(p); 
    } 

    void modify(int x, const Node& value) { 
        modify(1, 0, n, x, value); 
    } 

    Node query(int p, int l, int r, int ql, int qr) const { 
        if (qr <= l || r <= ql) { 
            return identity; 
        } 

        if (ql <= l && r <= qr) { 
            return tree[p]; 
        } 

        int m = (l + r) >> 1; 

        return query(p << 1, l, m, ql, qr) + query(p << 1 | 1, m, r, ql, qr); 
    } 

    Node query(int l, int r) const { 
        return query(1, 0, n, l, r); 
    } 
}; 

struct Info {
    int min = inf;
    int max = -1;
    
    Info() = default;
    Info(int min_, int max_) : min(min_), max(max_) {}
}; 
 
Info operator+(const Info& a, const Info& b) { 
    Info c;
    c.min = std::min(a.min, b.min);
    c.max = std::max(a.max, b.max);
    
    return c;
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
    
    SegmentTree <Info> seg(n, Info(), Info());
    std::set <int> st;
    std::vector <bool> ans(n);
    for (int i = n - 1; i >= 0; i--) {
        for (const int& v : a[i]) {
            int L = hld.in[v], R = hld.out[v];

            auto l = st.lower_bound(L);
            auto r = st.lower_bound(R);

            if (l == st.begin() && r == st.end()) {
                continue;
            }

            Info bad = seg.query(0, L) + seg.query(R, n);
            if (L <= bad.min && bad.max < R) {
                ans[v] = true;
            }
        }
        
        for (int v : a[i]) {
            int L = hld.in[v], R = hld.out[v];

            auto l = st.lower_bound(L);
            auto r = st.lower_bound(R);

            int Min = n, Max = -1;
            if (l != st.begin()) {
                Min = std::min(Min, *st.begin());
                Max = std::max(Max, *std::prev(l));
            }
            if (r != st.end()) {
                Min = std::min(Min, *r);
                Max = std::max(Max, *st.rbegin());
            }

            if (Max != -1) {
                seg.modify(L, Info(Min, Max));
            }
        }
        
        for (const int& v : a[i]) {
            st.insert(hld.in[v]);
        }
    }
    
    std::cout << std::ranges::count(ans, true) << ' ';
    for (int i = 0; i < n; i++) {
        if (ans[i]) {
            std::cout << i + 1 << ' ';
        }
    }
    std::cout << '\n';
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