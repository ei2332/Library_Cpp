//// @url https://github.com/ei2332/Library_Cpp/blob/main/src/SCC.cpp
//// @name SCC
//// @expl 強連結成分分解（Kosaraju法）と2-SAT
//// @checked https://judge.yosupo.jp/problem/scc include check
//// @checked https://judge.yosupo.jp/problem/two_sat include two_sat check_twosat
//// @shade two_sat
//// ! include
#include <bits/stdc++.h>
using namespace std;
#define int long long
//// end

struct SCC {
    vector<vector<int>> g, rg;
    vector<int> id, order;

    SCC(int n) : g(n), rg(n), id(n) {}

    void add_edge(int u, int v) {
        g[u].push_back(v);
        rg[v].push_back(u);
    }

    void dfs1(int v) {
        id[v] = -1;
        for (int u : g[v])
            if (id[u] == 0) dfs1(u);
        order.push_back(v);
    }

    void dfs2(int v, int k) {
        id[v] = k;
        for (int u : rg[v])
            if (id[u] == -1) dfs2(u, k);
    }

    //// expl 成分数を返す。idはトポロジカル順に付与
    //// comp O(N+M)
    int build() {
        int n = g.size();
        id.assign(n, 0);
        order.clear();
        for (int v = 0; v < n; v++)
            if (id[v] == 0) dfs1(v);
        int k = 0;
        for (int i = n - 1; i >= 0; i--) {
            int v = order[i];
            if (id[v] == -1) dfs2(v, k++);
        }
        return k;
    }
};

//// ! two_sat
//// text Nは変数数、Mは追加した制約数。
//// text 頂点はx[0],¬x[0],x[1],¬x[1],...の順。
//// text maskは入力00,01,10,11の出力を上位bitから並べる。
//// text OR=7、AND=1、XOR=6、XNOR=9、含意=13。
struct two_sat {
    SCC scc;
    int n;

    //// expl n個の変数を持つ2-SATを初期化する。
    //// comp O(N)
    two_sat(int n) : scc(2 * n), n(n) {}

    //// expl 変数i,jに対して、maskで指定する2入力論理関数が真となる制約を追加する。
    //// comp 償却O(1)
    void add(int i, int j, int mask = 7) {
        for (int k = 0; k < 4; k++) {
            if (mask << k & 8) continue;

            int a = k >> 1, b = k & 1;
            int u = 2 * i + (a ^ 1);
            int v = 2 * j + b;
            scc.add_edge(u, v);
            scc.add_edge(v ^ 1, u ^ 1);
        }
    }

    //// expl 追加済みの全制約を同時に満たせるか判定する。
    //// comp O(N+M)
    bool isAble() {
        scc.build();
        for (int i = 0; i < n; i++)
            if (scc.id[2 * i] == scc.id[2 * i + 1]) return false;
        return true;
    }

    //// expl 最後の制約追加後にisAble()がtrueを返した場合の解を一つ返す。
    //// comp O(N)
    vector<bool> example() {
        vector<bool> r(n);
        for (int i = 0; i < n; i++) r[i] = scc.id[2 * i] > scc.id[2 * i + 1];
        return r;
    }
};
//// end

//// ! check
signed main() {
    ios::sync_with_stdio(false);
    cin.tie(nullptr);

    int n, m;
    cin >> n >> m;
    SCC scc(n);
    while (m--) {
        int u, v;
        cin >> u >> v;
        scc.add_edge(u, v);
    }
    int k = scc.build();
    vector<vector<int>> groups(k);
    for (int v = 0; v < n; v++) groups[scc.id[v]].push_back(v);

    cout << k << '\n';
    for (auto& a : groups) {
        cout << a.size();
        for (int v : a) cout << ' ' << v;
        cout << '\n';
    }
}
//// end

//// ! check_twosat
signed main() {
    ios::sync_with_stdio(false);
    cin.tie(nullptr);

    string p, cnf;
    int n, m;
    cin >> p >> cnf >> n >> m;

    two_sat sat(n);
    for (int i = 0; i < m; i++) {
        int a, b, zero;
        cin >> a >> b >> zero;
        int forbidden = 2 * (a < 0) + (b < 0);
        int mask = 15 ^ (8 >> forbidden);
        sat.add(abs(a) - 1, abs(b) - 1, mask);
    }

    if (!sat.isAble()) {
        cout << "s UNSATISFIABLE\n";
        return 0;
    }

    auto answer = sat.example();
    cout << "s SATISFIABLE\nv";
    for (int i = 0; i < n; i++) cout << ' ' << (answer[i] ? i + 1 : -(i + 1));
    cout << " 0\n";
}
//// end
