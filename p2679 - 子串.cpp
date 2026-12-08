// https://www.luogu.com.cn/problem/P2679

#include <iostream>
#include <cstring>
using namespace std;

constexpr int N = 1003, M = 203, P = 1e9 + 7;
int n, m, k;
char s1[N], s2[M];
long long f[2][M][M][2];

int main() {
    ios::sync_with_stdio(false);
    cin.tie(nullptr);
    cin >> n >> m >> k >> ws;
    (cin.getline(s1, N) >> ws).getline(s2, N);
    s1[strcspn(s1, "\r\n")] = 0;
    s2[strcspn(s2, "\r\n")] = 0;
    f[0][0][0][0] = 1;
    for (int i = 1; i <= n; i++) {
        f[i&1][0][0][0] = 1;
        for (int j = 1; j <= i && j <= m; j++) {
            for (int l = 1; l <= k && l <= j; l++) {
                if (s1[i-1] == s2[j-1]) {
                    f[i&1][j][l][1] = f[(i-1)&1][j-1][l][1] + f[(i-1)&1][j-1][l-1][0];
                    f[i&1][j][l][1] %= P;
                    f[i&1][j][l][1] += f[(i-1)&1][j-1][l-1][1];
                    f[i&1][j][l][1] %= P;
                } else f[i&1][j][l][1] = 0;
                f[i&1][j][l][0] = (f[(i-1)&1][j][l][0] + f[(i-1)&1][j][l][1]) % P;
            }
        }
    }
    return cout << (f[n&1][m][k][1] + f[n&1][m][k][0]) % P << endl, 0;
}
