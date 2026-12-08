// https://www.luogu.com.cn/problem/P1064

#include <iostream>
#include <algorithm>
using namespace std;

constexpr int N = 3.2e4 + 3, M = 63;
int f[2][N][5], n, m, w[M], v[M], p[M];
int ap[M][3];

inline int mx(int i, int j) {
    return *max_element(f[i&1][j], f[i&1][j] + 5);
}

int main() {
    ios::sync_with_stdio(false);
    cin.tie(nullptr);
    cin >> n >> m;
    for (int i = 1; i <= m; i++) {
        cin >> v[i] >> w[i] >> p[i];
        w[i] *= v[i];
        if (p[i])
            ap[p[i]][++ap[p[i]][0]] = i;
    }
    for (int i = 1; i <= m; i++) {
        for (int j = n; ~j; j--) {
            f[i&1][j][0] = mx(i-1, j);
            if (p[i]) continue;
            if (j >= v[i]) {
                f[i&1][j][1] = mx(i-1, j-v[i]) + w[i];
                for (int k = 1; k <= ap[i][0]; k++) {
                    int id = ap[i][k];
                    if (j >= v[i] + v[id])
                        f[i&1][j][k+1] = mx(i-1, j-v[i]-v[id]) + w[i] + w[id];
                }
                if (ap[i][0] == 2) {
                    int&& weight = v[i] + v[ap[i][1]] + v[ap[i][2]];
                    if (j >= weight)
                        f[i&1][j][4] = mx(i-1, j-weight) + w[i] + w[ap[i][1]] + w[ap[i][2]];
                }
            }
        }
    }
    return cout << mx(m, n) << endl, 0;   
}
