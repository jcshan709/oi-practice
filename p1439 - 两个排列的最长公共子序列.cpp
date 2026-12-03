// https://www.luogu.com.cn/problem/P1439

#include <iostream>
#include <algorithm>

using namespace std;

constexpr int N = 1e5 + 3;
int n, f[N], mp[N];

// 把一个排列映射到 1 2 3 4 5 ，另一个排列做相同映射，即可转化为 LIS 问题

int main() {
    cin >> n;
    for (int i = 1, x; i <= n; i++) {
        cin >> x;
        mp[x] = i;
    }
    for (int i = 1, x; i <= n; i++) {
        cin >> x;
        x = mp[x];
        if (f[f[0]] < x) f[++f[0]] = x;
        else *lower_bound(f+1, f+f[0]+1, x) = x;
    }
    return cout << f[0] << endl, 0;
}
