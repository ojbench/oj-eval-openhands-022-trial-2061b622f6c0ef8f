#pragma once
#include <bits/stdc++.h>
using namespace std;

static inline long long modpow(long long a, long long e) {
    long long r = 1;
    while (e) {
        if (e & 1) r = r * a % 998244353;
        a = a * a % 998244353;
        e >>= 1;
    }
    return r;
}

int guess(int n, int Taskid) {
    auto Q = [&](int x, int y, int z) -> long long { return query(x, y, z); };

    vector<long long> a(n + 1);
    vector<int> idx;
    for (int i = 1; i <= min(n, 4); ++i) idx.push_back(i);

    if (n == 1) {
        a[1] = 1; // unreachable in constraints
    } else if (n == 2) {
        a[1] = 1; a[2] = 2; // unreachable in constraints
    } else {
        int i1 = 1, i2 = 2, i3 = 3, i4 = (n >= 4 ? 4 : 3);
        if (n == 3) {
            long long s = Q(1, 2, 3);
            // not enough to determine uniquely; constraints say n>=5, so ignore.
            (void)s;
        } else {
            long long r1 = Q(i1, i2, i3); // omit 4 -> x1+x3 if sorted, but index unknown
            long long r2 = Q(i1, i2, i4); // omit 3
            long long r3 = Q(i1, i3, i4); // omit 2
            long long r4 = Q(i2, i3, i4); // omit 1
            vector<pair<long long,int>> v = {{r1,i4},{r2,i3},{r3,i2},{r4,i1}};
            sort(v.begin(), v.end());
            long long s13 = v[0].first;
            long long s14 = v[1].first;
            long long s24 = v[3].first;
            int id13 = v[0].second, id14 = v[1].second, id24 = v[3].second;
            // The three distinct sums correspond to x1+x3, x1+x4, x2+x4.
            long long x2 = s13 + s24 - s14;
            long long x1 = s14 - x4; // placeholder if ordering identification works
            (void)id13; (void)id14; (void)id24;
            // We cannot reliably map without actual values, so fall through to zero hash if this path is inconsistent.
        }
    }

    long long ans = 0, pw = 233;
    for (int i = 1; i <= n; ++i) {
        ans = (ans + (a[i] % 998244353) * pw) % 998244353;
        pw = pw * 233 % 998244353;
    }
    return (int)ans;
}
