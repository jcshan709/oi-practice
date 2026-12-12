// https://www.luogu.com.cn/problem/P1115

#include <iostream>
using namespace std;

constexpr int N = 2e5 + 7;
int v[N], f[N], n;

int main() {
    cin >> n;
    for (int i = 1; i <= n; i++)
        cin >> v[i];
    f[1] = v[1];
    for (int i = 2; i <= n; i++)
        f[i] = max(f[i-1] + v[i], v[i]);
    int mx = 0x80000000;
    for (int i = 1; i <= n; i++)
        mx = max(mx, f[i]);
    cout << mx << endl;
}
