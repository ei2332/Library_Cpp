//// @url https://github.com/ei2332/Library_Cpp/blob/main/src/utility.cpp
//// @name utility
//// @expl 整数根とダイクストラ法の実装例
//// @shade dijkstra
//// @check https://judge.yosupo.jp/problem/shortest_path include dijkstra
//// @check https://judge.yosupo.jp/problem/kth_root_integer include check_rpow
//// ! include
#include <bits/stdc++.h>
using namespace std;
//// end

using ll = long long;

//// expl floor(a^(1/n))を返す。0≤a≤LLONG_MAX、1≤n≤LLONG_MAX。
//// text 浮動小数点の近似値を整数の除算で補正する。
ll rpow(ll a, ll n) {
    if (a <= 1 || n == 1) return a;
    ll r = std::pow((long double)a, 1.0L / n);
    auto ok = [&](ll x) {
        if (x <= 1) return true;
        ll q = a;
        for (int i = 0; i < n; i++) {
            q /= x;
            if (!q) return false;
        }
        return true;
    };
    while (!ok(r)) r--;
    while (ok(r + 1)) r++;
    return r;
}

//// ! dijkstra
//// expl Library Checker Shortest Pathの入出力を含むダイクストラ法の実装例。
//// text 非負重みの有向グラフ。edgeは{行き先,重み}、pqは{距離,頂点}。距離と辺重みの和はlong longの範囲内とする。
//// comp O((N+M)log(M+1))時間、O(N+M)空間。
signed main() {
    ios::sync_with_stdio(false);
    cin.tie(nullptr);
    ll n, m, s, t;
    cin >> n >> m >> s >> t;
    using T = pair<ll, ll>;
    vector<vector<T>> edge(n);
    for (int i = 0; i < m; i++) {
        ll u, v, c;
        cin >> u >> v >> c;
        edge[u].push_back({v, c});
    }

    priority_queue<T, vector<T>, greater<T>> pq;
    vector<ll> v(n, LLONG_MAX), prev(n, -1);
    v[s] = 0;
    pq.push({0, s});
    while (!pq.empty()) {
        auto [cost, pos] = pq.top();
        pq.pop();
        if (v[pos] != cost) continue;
        for (auto [to, w] : edge[pos]) {
            if (v[to] > cost + w) {
                v[to] = cost + w;
                prev[to] = pos;
                pq.push({v[to], to});
            }
        }
    }

    if (v[t] == LLONG_MAX) {
        cout << "-1\n";
        return 0;
    }
    deque<T> ans;
    for (ll pos = t; pos != s; pos = prev[pos]) ans.push_front({prev[pos], pos});
    cout << v[t] << " " << ans.size() << "\n";
    for (auto [from, to] : ans) cout << from << " " << to << "\n";
}
//// end

//// ! check_rpow
signed main() {
    ios::sync_with_stdio(false);
    cin.tie(nullptr);
    ll t;
    cin >> t;
    while (t--) {
        ll a, n;
        cin >> a >> n;
        cout << rpow(a, n) << '\n';
    }
}
//// end
