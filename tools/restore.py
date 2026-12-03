# @name Rational Reconstruction
# @expl mod値から小さい分子・分母の既約分数を復元する。見つからなければNone。
from math import gcd, isqrt


# m >= 3。分子の絶対値・正の分母がともにsqrt((m-1)/2)以下の候補を探す。
def restore(x, m=998244353):
    b = isqrt((m - 1) // 2)
    a, r, c, d = m, x % m, 0, 1
    while r > b:
        q = a // r
        a, r, c, d = r, a - q * r, d, c - q * d
    if d < 0:
        r, d = -r, -d
    if 0 < d <= b and gcd(r, d) == 1:
        return r, d


if __name__ == "__main__":
    # 入力: mod値 [法]。法を省略すると998244353。
    x, *m = map(int, input().split())
    ans = restore(x, *m)
    print("None" if ans is None else f"{ans[0]}/{ans[1]}")
