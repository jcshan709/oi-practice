// https://www.luogu.com.cn/problem/P2842

#include <iostream>
#include <cstring>
using namespace std;

constexpr int N = 1003, W = 1e4 + 3;
int n, w, a[N], f[W];

int main() {
    ios::sync_with_stdio(false);
    memset(f, 0x7F, sizeof(f));
    cin >> n >> w;
    f[0] = 0;
    for (int i = 1, x; i <= n; i++) {
        cin >> x;
        for (int j = x; j <= w; j++)
            f[j] = min(f[j], f[j-x] + 1);
    }
    return cout << f[w] << endl, 0;
}
