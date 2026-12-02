//// @url https://github.com/ei2332/Library_Cpp/blob/main/src/Matrix.cpp
//// @name Matrix
//// @expl 正方行列の積と列ベクトルとの積
//// @check https://onlinejudge.u-aizu.ac.jp/courses/lesson/1/ITP1/7/ITP1_7_D include check_matrix
//// @check https://onlinejudge.u-aizu.ac.jp/courses/lesson/1/ITP1/6/ITP1_6_D include check_vector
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

//// ! check_matrix
signed main() {
    int h, k, w;
    cin >> h >> k >> w;
    // 検証問題の長方形行列を零埋めし、正方行列の積として計算する。
    int n = max({h, k, w});
    Matrix a(n), b(n);
    for (int i = 0; i < h; i++)
        for (int j = 0; j < k; j++) cin >> a.d[i][j];
    for (int i = 0; i < k; i++)
        for (int j = 0; j < w; j++) cin >> b.d[i][j];
    Matrix c = a.mul(b);
    for (int i = 0; i < h; i++) {
        for (int j = 0; j < w; j++) cout << (j ? " " : "") << c.d[i][j];
        cout << '\n';
    }
}
//// end

//// ! check_vector
signed main() {
    int h, w;
    cin >> h >> w;
    int n = max(h, w);
    Matrix a(n);
    vector<Matrix::T> b(n);
    for (int i = 0; i < h; i++)
        for (int j = 0; j < w; j++) cin >> a.d[i][j];
    for (int i = 0; i < w; i++) cin >> b[i];
    auto c = a.mul(b);
    for (int i = 0; i < h; i++) cout << c[i] << '\n';
}
//// end
