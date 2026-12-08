// https://www.luogu.com.cn/problem/P1004

#include <iostream>
using namespace std;

constexpr int N = 10;

int mp[N][N], f[N][N][N][N], n;
constexpr int dx[] = { 1, 0 }, dy[] = { 0, 1 };

int main() {
    ios::sync_with_stdio(false);
    cin.tie(nullptr);
    cin >> n;
    int x, y, v;
    do {
        cin >> x >> y >> v;
        mp[x][y] = v;
    } while (x || y || v);
    for (int i = 1; i <= n; i++) {
        for (int j = 1; j <= n; j++) {
            for (int k = 1; k <= n; k++) {
                for (int l = 1; l <= n; l++) {
                    for (int m = 0; m < 2; m++) {
                        for (int n = 0; n < 2; n++) {
                            int i2 = i - dx[m], j2 = j - dy[m];
                            int k2 = k - dx[n], l2 = l - dy[n];
                            f[i][j][k][l] = max(f[i][j][k][l], f[i2][j2][k2][l2] + mp[i][j] + (i != k || j != l) * mp[k][l]);
                        }
                    }
                }
            }
        }
    }
    return cout << f[n][n][n][n] << endl, 0;
}
