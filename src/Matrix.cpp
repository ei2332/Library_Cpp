//// @url https://github.com/ei2332/Library_Cpp/blob/main/src/Matrix.cpp
//// @name Matrix
//// @expl 正方行列の積と列ベクトルとの積
//// @check https://judge.yosupo.jp/problem/matrix_product include check_input check_matrix check_output
//// @check https://judge.yosupo.jp/problem/matrix_product include check_input check_vector check_output
//// ! include
#include <bits/stdc++.h>
using namespace std;
#define int long long
//// end

//// text Tは用途に応じて変更する。要素の積・累積和がTの範囲に収まること。
struct Matrix {
    using T = int;
    vector<vector<T>> d;
    int n;

    //// expl n×nの零行列を構築する
    //// comp O(N^2)
    Matrix(int n) : d(n, vector<T>(n)), n(n) {}

    //// expl 同じサイズの行列との積を返す
    //// comp O(N^3)
    Matrix mul(Matrix& o) {
        assert(n == o.n);
        Matrix res(n);
        for (int i = 0; i < n; i++) {
            for (int k = 0; k < n; k++)
                for (int j = 0; j < n; j++) res.d[i][j] += d[i][k] * o.d[k][j];
        }
        return res;
    }

    //// expl 長さnの列ベクトルとの積を返す
    //// comp O(N^2)
    vector<T> mul(vector<T>& o) {
        assert(o.size() == n);
        vector<T> res(n);
        for (int i = 0; i < n; i++) {
            for (int k = 0; k < n; k++) res[i] += d[i][k] * o[k];
        }
        return res;
    }
};

//// ! check_input
signed main() {
    ios::sync_with_stdio(false);
    cin.tie(nullptr);
    int h, k, w;
    cin >> h >> k >> w;
    // 長方形入力を零埋めする。本体のAPIは正方行列のみ。
    int n = max({h, k, w});
    Matrix lo(n), hi(n), b(n), c(n);
    constexpr int BASE = 1 << 15, MOD = 998244353;
    // n<=1024なので各積の和は1024*(BASE-1)*(MOD-1)<2^63。
    // Aを2桁に分割し、整数の積を使って公式のmod付き出力を求める。
    for (int i = 0; i < h; i++)
        for (int j = 0; j < k; j++) {
            int x;
            cin >> x;
            lo.d[i][j] = x % BASE;
            hi.d[i][j] = x / BASE;
        }
    for (int i = 0; i < k; i++)
        for (int j = 0; j < w; j++) cin >> b.d[i][j];
//// end
//// ! check_matrix
    Matrix low = lo.mul(b), high = hi.mul(b);
    for (int i = 0; i < h; i++)
        for (int j = 0; j < w; j++) c.d[i][j] = (low.d[i][j] % MOD + high.d[i][j] % MOD * BASE) % MOD;
//// end
//// ! check_vector
    // Bの各列に対しvector版を実行し、同じ公式出力に照合する。
    for (int j = 0; j < w; j++) {
        vector<Matrix::T> v(n);
        for (int i = 0; i < k; i++) v[i] = b.d[i][j];
        auto low = lo.mul(v), high = hi.mul(v);
        for (int i = 0; i < h; i++) c.d[i][j] = (low[i] % MOD + high[i] % MOD * BASE) % MOD;
    }
//// end
//// ! check_output
    for (int i = 0; i < h; i++) {
        for (int j = 0; j < w; j++) cout << (j ? " " : "") << c.d[i][j];
        cout << '\n';
    }
}
//// end
