//// @url https://github.com/ei2332/Library_Cpp/blob/main/src/WeightedUnionFind.cpp
//// @name WeightedUnionFind
//// @expl 頂点間のポテンシャル差を管理する重み付きUnion-Find
//// @check https://judge.yosupo.jp/problem/unionfind_with_potential include check
//// ! include
#include <bits/stdc++.h>
using namespace std;
#define int long long

#ifndef DEBUG_OUT
#define debug(...) ((void)0)
#endif
//// end
//// text 基本操作はUnionFindと共通。root(x)の実行後、d[x]はpotential[x]-potential[root(x)]を表す。
//// text u,vが同じ連結成分にあるとき、両頂点のrootを求めてからd[v]-d[u]でポテンシャル差を得る。
struct WeightedUnionFind {
    vector<int> p, d;
    WeightedUnionFind(int n) : p(n + 1, -1), d(n + 1) {}
    //// expl 根を求め、d[x]を根からxへのポテンシャル差に更新する。
    //// comp 償却O(α(N))
    int root(int x) {
        if (p[x] < 0) return x;
        int y = root(p[x]);
        d[x] += d[p[x]];
        return p[x] = y;
    }
    //// expl potential[v]-potential[u]=wとして併合し、併合後の根・制約一致なら-1・矛盾なら-2を返す。
    //// comp 償却O(α(N))
    int unite(int u, int v, int w) {
        int ru = root(u), rv = root(v);
        if (ru == rv) return d[v] - d[u] == w ? -1 : -2;
        w += d[u] - d[v];
        if (p[ru] > p[rv]) {
            swap(ru, rv);
            w = -w;
        }
        p[ru] += p[rv];
        p[rv] = ru;
        d[rv] = w;
        return ru;
    }
};
//// ! check
signed main() {
    int n, q;
    cin >> n >> q;
    WeightedUnionFind uf(n);
    constexpr int MOD = 998244353;
    auto norm = [&](int x) -> int {
        x %= MOD;
        if (x < 0) x += MOD;
        return x;
    };
    while (q--) {
        int t, u, v;
        cin >> t >> u >> v;
        if (t == 0) {
            int w;
            cin >> w;
            if (uf.root(u) == uf.root(v)) {
                int diff = uf.d[u] - uf.d[v];
                w = diff + norm(w - diff);
            }
            cout << (uf.unite(v, u, w) != -2) << '\n';
        } else {
            if (uf.root(u) != uf.root(v)) cout << -1 << '\n';
            else cout << norm(uf.d[u] - uf.d[v]) << '\n';
        }
    }
}
//// end
