// https://www.luogu.com.cn/problem/P4933

#include <iostream>
using namespace std;

constexpr int N = 1007, M = 20007 << 1, P = 998244353;
int n, h[N], f[N][M];

int main() {
    ios::sync_with_stdio(false);
    cin >> n;
    for (int i = 1; i <= n; i++)
        cin >> h[i];
    unsigned ans = 0;
    for (int i = 1; i <= n; i++) {
        ans++;
        for (int j = 1; j < i; j++) {
            int d = h[i] - h[j] + 2e4;
            f[i][d] += f[j][d] + 1;
            f[i][d] %= P;
            ans += f[j][d] + 1;
            ans %= P;
        }
    }
    cout << ans << endl;
    return 0;
}
