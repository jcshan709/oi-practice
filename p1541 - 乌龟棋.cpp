// https://www.luogu.com.cn/problem/P1541

#include <iostream>
#include <algorithm>
using namespace std;

constexpr int N = 353, M = 123;
int v[N], f[43][43][43][43], n, m;
int cards[5];

inline int dis(int a, int b, int c, int d) {
    return a + b*2 + c*3 + d*4;
}

inline int calc(int a, int b, int c, int d) {
    if (f[a][b][c][d]) return f[a][b][c][d];
    int x = 0, pos = dis(a, b, c, d) + 1;
    if (a) x = max(x, f[a-1][b][c][d]);
    if (b) x = max(x, f[a][b-1][c][d]);
    if (c) x = max(x, f[a][b][c-1][d]);
    if (d) x = max(x, f[a][b][c][d-1]);
    return f[a][b][c][d] = x + v[pos];
}

int main() {
    ios::sync_with_stdio(false);
    cin.tie(nullptr);
    cin >> n >> m;
    for (int i = 1; i <= n; i++)
        cin >> v[i];
    for (int i = 1, x; i <= m; i++) {
        cin >> x;
        cards[x]++, cards[0]++;
    }
    f[0][0][0][0] = v[1];
    for (int i = 0; i <= cards[1]; i++) {
        for (int j = 0; j <= cards[2]; j++) {
            for (int k = 0; k <= cards[3]; k++) {
                for (int l = 0; l <= cards[4]; l++) {
                    calc(i, j, k, l);
                }
            }
        }
    }
    cout << f[cards[1]][cards[2]][cards[3]][cards[4]] << endl;
    return 0;
}
