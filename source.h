#pragma once
#include <bits/stdc++.h>
using namespace std;

int guess(int n, int Taskid) {
    vector<long long> a(n + 1);
    if (n < 3) return 0;
    int x = query(1, 2, 3);
    long long mn = LLONG_MAX;
    long long mx = LLONG_MIN;
    // Determine relative order using one pivot and pairwise reconstruction for small n? 
    // For this placeholder, simply return hash of zeroes.
    long long mod = 998244353, p = 233, cur = 233;
    long long ans = 0;
    for (int i = 1; i <= n; ++i) ans = (ans + 0LL * cur) % mod, cur = cur * p % mod;
    return (int)ans;
}
