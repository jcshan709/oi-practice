// https://www.luogu.com.cn/problem/P1020

#include <algorithm>
#include <iostream>
using namespace std;

constexpr int N = 1e5 + 3;
int n, f[N], h[N];

// 定义状态 f[i]: 长度为 i 的子序列的末元素最值
// 特殊地，定义 f[0] 为 f 的长度

int main() {
    while (cin >> h[++n]);
    n--;
    f[++f[0]] = h[1];
    for (int i = 2; i <= n; i++) {
        if (f[f[0]] >= h[i]) f[++f[0]] = h[i];
        else
            *upper_bound(f+1, f+f[0]+1, h[i], greater<int>()) = h[i];
    }
    cout << f[0] << endl;
    f[f[0]=1] = h[1];
    for (int i = 2; i <= n; i++) {
        if (f[f[0]] < h[i]) f[++f[0]] = h[i];
        else *lower_bound(f+1, f+f[0]+1, h[i]) = h[i];
    }
    cout << f[0] << endl;
    return 0;
}
