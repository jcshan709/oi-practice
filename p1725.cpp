// https://www.luogu.com.cn/problem/P1725

#include <iostream>
#include <utility>
#include <queue>
using namespace std;
constexpr int N = 2e5 + 7;

// f[i]: 走到第i格能获得的最大值
// 状态转移：f[i] = max{f[i-r..i-l]} + a[i]
// 初始值：f[0..l-1] = 0, f[l..?] = a[l..?] (a[?-l] == 0)

int n, a[N], f[N], l, r, mx[N];
deque<pair<int, int>> que;

void update(int idx, int x) {
    while (!que.empty() && !(idx - r <= que.front().first && que.front().first <= idx - l))
        que.pop_front();
    while (!que.empty() && que.back().second < x)
        que.pop_back();
    que.emplace_back(idx - l, x);
}

int main() {
    ios::sync_with_stdio(false);
    cin >> n >> l >> r;
    for (int i = 0; i <= n; cin >> a[i++]);
    for (int i = 1; i < l; i++) f[i] = 0x80000000;
    for (int i = l; i <= n; i++) {
        update(i, f[i-l]);
        f[i] = que.front().second + a[i];
    }
    int mx = 0x80000000;
    for (int i = n - r + 1; i <= n; i++)
        mx = max(mx, f[i]);
    return cout << mx << endl, 0;
}
