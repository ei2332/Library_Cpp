//// @url https://github.com/ei2332/Library_Cpp/blob/main/src/Sset.cpp
//// @name Sset
//// @expl 整数の半開区間を管理するSectionSet。重なる区間と隣接する区間を結合する。
//// @check https://judge.yosupo.jp/problem/predecessor_problem include check_predecessor
//// @check https://judge.yosupo.jp/problem/predecessor_problem no_macro check_predecessor
//// ! include
#include <bits/stdc++.h>
using namespace std;
#define int long long
//// end
//// ! no_macro
#include <bits/stdc++.h>
using namespace std;
//// end

using T = set<pair<int, int>>;
//// text 区間の変更はinsert(l,r)とerase(l,r)を通して行う。
//// text 空集合からQ回の挿入・削除を行うと、総計算量はO(Q log(Q+1))。
struct Sset : T {
    //// expl 半開区間[l,r)の整数を追加する。l >= rなら何もしない。
    //// comp O(log(N+1)+K)。Nは区間数、Kは結合する区間数。
    void insert(int l, int r) {
        if (l >= r) return;
        auto it = lower_bound({l, l});
        if (it != begin() && prev(it)->second >= l) --it;
        while (it != end() && it->first <= r) {
            l = min(l, it->first);
            r = max(r, it->second);
            it = T::erase(it);
        }
        T::insert({l, r});
    }

    //// expl 半開区間[l,r)の整数を削除する。l >= rなら何もしない。
    //// comp O(log(N+1)+K)。Nは区間数、Kは重なる区間数。
    void erase(int l, int r) {
        if (l >= r) return;
        auto it = lower_bound({l, l});
        if (it != begin() && prev(it)->second > l) --it;
        while (it != end() && it->first < r) {
            auto [a, b] = *it;
            it = T::erase(it);
            if (a < l) T::insert({a, l});
            if (r < b) T::insert({r, b});
        }
    }

    //// expl x以上で集合に含まれない最小の整数を返す。省略時はx=0。
    //// comp O(log(N+1))
    int mex(int x = 0) const {
        if (x == numeric_limits<int>::max()) return x;
        auto it = lower_bound({x + 1, x});
        if (it == begin()) return x;
        return max(x, prev(it)->second);
    }
};

//// ! check_predecessor
signed main() {
    ios::sync_with_stdio(false);
    cin.tie(nullptr);

    // 区間更新、空区間、負の座標、型の両端を確認する。
    {
        Sset s;
        assert(s.mex() == 0);
        s.insert(3, 3);
        assert(s.empty());
        s.insert(-5, -2);
        s.insert(1, 4);
        s.insert(-2, 1);
        assert((static_cast<const T&>(s) == T{{-5, 4}}));
        s.erase(-1, 2);
        assert((static_cast<const T&>(s) == T{{-5, -1}, {2, 4}}));
        assert(s.mex(-3) == -1 && s.mex(0) == 0 && s.mex(2) == 4);
        s.erase(3, 3);
        s.erase(-1, 2);
        assert((static_cast<const T&>(s) == T{{-5, -1}, {2, 4}}));
        s.insert(-10, 10);
        assert((static_cast<const T&>(s) == T{{-10, 10}}));
        s.erase(-20, 20);
        assert(s.empty());
        int lo = numeric_limits<int>::lowest(), hi = numeric_limits<int>::max();
        s.insert(lo, hi);
        assert(s.mex(lo) == hi && s.mex(hi) == hi);
        s.erase(lo + 1, hi - 1);
        assert((static_cast<const T&>(s) == T{{lo, lo + 1}, {hi - 1, hi}}));
    }

    int n, q;
    string bits;
    cin >> n >> q >> bits;
    // 0の位置を区間で管理する。反転側はiを-i-1へ写す。
    Sset missing, reversed;
    for (int l = 0; l < n;) {
        if (bits[l] == '1') {
            ++l;
            continue;
        }
        int r = l + 1;
        while (r < n && bits[r] == '0') ++r;
        missing.insert(l, r);
        reversed.insert(-r, -l);
        l = r;
    }
    while (q--) {
        int type, k;
        cin >> type >> k;
        if (type == 0) {
            missing.erase(k, k + 1);
            reversed.erase(-k - 1, -k);
        } else if (type == 1) {
            missing.insert(k, k + 1);
            reversed.insert(-k - 1, -k);
        } else if (type == 2) {
            cout << (missing.mex(k) == k) << '\n';
        } else if (type == 3) {
            int x = missing.mex(k);
            cout << (x < n ? x : -1) << '\n';
        } else {
            int x = reversed.mex(-k - 1);
            cout << (x < 0 ? -x - 1 : -1) << '\n';
        }
    }
}
//// end
