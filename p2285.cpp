// https://www.luogu.com.cn/problem/P2285

#include <iostream>
#include <cstring>
#include <utility>
#include <queue>
using namespace std;
using T = pair<int, int>;

constexpr int N = 1e3 + 3, M = 1e4 + 3;
T pos[M];
int n, m, tim[M], f[M];

// man!哈顿 距离
inline int man(T x, T y) {
    auto [ax, ay] = x;
    auto [bx, by] = y;
    return abs(ax - bx) + abs(ay - by);
}

int dp(int p) {
    if (f[p]) return f[p];
    int ans = 0;
    for (int i = 1; i < p; i++) {
        if (man(pos[i], pos[p]) <= tim[p] - tim[i])
            ans = max(ans, dp(i));
    }
    return f[p] = ans + 1;
}

int main() {
    ios::sync_with_stdio(false);
    cin >> n >> m;
    for (int i = 1, t, x, y; i <= m ; i++) {
        cin >> t >> x >> y;
        pos[i] = make_pair(x, y);
        tim[i] = t;
    }
    f[1] = 1;
    int mx = 0;
    for (int i = 1; i <= m; i++)
        mx = max(mx, dp(i));
    return cout << mx << endl, 0;
}
