// https://www.luogu.com.cn/problem/P1434

#include <iostream>
#include <cstring>
using namespace std;

constexpr int dx[] = {1, -1, 0, 0};
constexpr int dy[] = {0, 0, 1, -1};

constexpr int N = 107;
int h[N][N], f[N][N], r, c;

int dp(int x, int y) {
    if (h[x][y] == 0x7F7F7F7F) return 0;
    if (f[x][y]) return f[x][y];
    f[x][y] = 1;
    for (int i = 0; i < 4; i++) {
        int px = x + dx[i], py = y + dy[i];
        if (h[x][y] > h[px][py])
            f[x][y] = max(f[x][y], dp(px, py) + 1);
    }
    return f[x][y];
}

int main() {
    memset(h, 0x7F, sizeof(h));
    cin >> r >> c;
    for (int i = 1; i <= r; i++)
        for (int j = 1; j <= c; j++)
            cin >> h[i][j];
    dp(1, 1);
    int mx = -1;
    for (int i = 1; i <= r; i++)
        for (int j = 1; j <= c; j++)
            mx = max(mx, dp(i, j));
    return cout << mx << endl, 0;
}
