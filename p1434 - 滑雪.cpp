// https://www.luogu.com.cn/problem/P1434

#include <iostream>
#include <cstring>
using namespace std;

constexpr int N = 23, M = N * (N - 1) + 3;
int f[N], bomb[N], n, nx[M], hd[N], to[N], s[N];
int& cnt = hd[0];

inline void add_edge(int u, int v) {
    nx[++cnt] = hd[u];
    hd[u] = cnt;
    to[cnt] = v;
}

int dp(int pos);

int main() {
    cin >> n;
    for (int i = 1; i <= n; i++)
        cin >> bomb[i];
    for (int i = 1; i < n; i++)
        for (int j = i+1, x; j <= n; j++) {
            cin >> x;
            if (x) add_edge(i, j);
        }
    int mx = -1, mxi;
    for (int i = 1; i <= n; i++) {
        int&& x = dp(i);
        if (x > mx)
            mx = x, mxi = i;
    }
    while (mxi) {
        cout << mxi << ' ';
        mxi = s[mxi];
    }
    return cout << endl << mx << endl, 0;
}

int dp(int p) {
    if (f[p]) return f[p];
    int ans = 0;
    for (int edge = hd[p]; edge; edge = nx[edge]) {
        int q = to[edge];
        int res = dp(q);
        if (res > ans)
            ans = res, s[p] = q;
    }
    return f[p] = ans + bomb[p];
}
