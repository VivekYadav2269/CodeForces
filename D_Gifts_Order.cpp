#include <bits/stdc++.h>
using i64 = long long;

constexpr int inf = 2E9;

template <class Node> 
struct SegmentTree { 
    int n; 
    Node identity; 
    std::vector <Node> tree; 

    SegmentTree() : n(0), identity(Node()) {}

    explicit SegmentTree(
        int n_, const Node& x = Node(), const Node& id = Node()) : identity(id) {
        init(n_, x);
    }

    template <class T>
    explicit SegmentTree(const std::vector<T>& a, const Node& id = Node()) : identity(id) {
        init(a);
    }

    template <class T> 
    void init(const std::vector<T>& a) { 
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
    
    template <class Pred>
    int max_right(int p, int l, int r, int ql, Node& acc, Pred& pred) const {
        if (r <= ql) {
            return -1;
        }
    
        if (ql <= l) {
            Node nxt = acc + tree[p];
    
            if (pred(nxt)) {
                acc = nxt;
                return -1;
            }
    
            if (r - l == 1) {
                return l;
            }
        }
    
        int m = (l + r) >> 1;
    
        int res = max_right(p << 1, l, m, ql, acc, pred);
    
        if (res != -1) {
            return res;
        }
    
        return max_right(p << 1 | 1, m, r, ql, acc, pred);
    }
    
    template <class Pred>
    int max_right(int l, Pred&& pred) const {
        assert(0 <= l && l <= n);
        assert(pred(identity));
    
        if (l == n) {
            return n;
        }
    
        Node acc = identity;
    
        int res = max_right(1, 0, n, l, acc, pred);
    
        return res == -1 ? n : res;
    }
    
    template <class Pred>
    int min_left(int p, int l, int r, int qr, Node& acc, Pred& pred) const {
        if (qr <= l) {
            return -1;
        }
    
        if (r <= qr) {
            Node nxt = tree[p] + acc;
    
            if (pred(nxt)) {
                acc = nxt;
                return -1;
            }
    
            if (r - l == 1) {
                return l + 1;
            }
        }
    
        int m = (l + r) >> 1;
    
        int res = min_left(p << 1 | 1, m, r, qr, acc, pred);
    
        if (res != -1) {
            return res;
        }
    
        return min_left(p << 1, l, m, qr, acc, pred);
    }
    
    template <class Pred>
    int min_left(int r, Pred&& pred) const {
        assert(0 <= r && r <= n);
        assert(pred(identity));
    
        if (r == 0) {
            return 0;
        }
    
        Node acc = identity;
    
        int res = min_left(1, 0, n, r, acc, pred);
    
        return res == -1 ? 0 : res;
    }
    
    template <class Pred>
    int find_first(int p, int l, int r, int ql, int qr, Pred& pred) const {
        if (qr <= l || r <= ql || !pred(tree[p])) {
            return -1;
        }
    
        if (r - l == 1) {
            return l;
        }
    
        int m = (l + r) >> 1;
    
        int res = find_first(p << 1, l, m, ql, qr, pred);
    
        if (res != -1) {
            return res;
        }
    
        return find_first(p << 1 | 1, m, r, ql, qr, pred);
    }
    
    template <class Pred>
    int find_first(int l, int r, Pred&& pred) const {
        assert(0 <= l && l <= r && r <= n);
    
        if (l == r) {
            return -1;
        }
    
        return find_first(1, 0, n, l, r, pred);
    }
    
    template <class Pred>
    int find_last(int p, int l, int r, int ql, int qr, Pred& pred) const {
        if (qr <= l || r <= ql || !pred(tree[p])) {
            return -1;
        }
    
        if (r - l == 1) {
            return l;
        }
    
        int m = (l + r) >> 1;
    
        int res = find_last(p << 1 | 1, m, r, ql, qr, pred);
        
        if (res != -1) {
            return res;
        }
    
        return find_last(p << 1, l, m, ql, qr, pred);
    }
    
    template <class Pred>
    int find_last(int l, int r, Pred&& pred) const {
        assert(0 <= l && l <= r && r <= n);
    
        if (l == r) {
            return -1;
        }
    
        return find_last(1, 0, n, l, r, pred);
    }
}; 

struct Info {
    int Max;
    int maxL;
    int minR;
    int maxR;
    int minL;
    
    Info() : Max(0), maxL(-inf), minR(inf), maxR(-inf), minL(inf) {}
    Info(int x, int i) : Max(0), maxL(x + i), minR(x + i), maxR(x - i), minL(x - i) {}
}; 
 
Info operator+(const Info& a, const Info& b) { 
    Info c;
    c.maxL = std::max(a.maxL, b.maxL);
    c.minR = std::min(a.minR, b.minR);
    c.maxR = std::max(a.maxR, b.maxR);
    c.minL = std::min(a.minL, b.minL);
    c.Max = std::max({a.Max, b.Max, a.maxL - b.minR, b.maxR - a.minL});
    
    return c;
};

void solve() {
    int n, q;
    std::cin >> n >> q;
    
    SegmentTree <Info> seg(n);
    for (int i = 0; i < n; i++) {
        int x;
        std::cin >> x;
        seg.modify(i, Info(x, i));
    }
    
    std::cout << seg.query(0, n).Max << '\n';
    for (int i = 0; i < q; i++) {
        int p, x;
        std::cin >> p >> x;
        p--;
        
        seg.modify(p, Info(x, p));
        std::cout << seg.query(0, n).Max << '\n';
    }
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