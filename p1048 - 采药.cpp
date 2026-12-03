// https://www.luogu.com.cn/problem/P1048

#include <iostream>

using namespace std;

constexpr int T = 1007;
int dp[T], t, m;

int main() {
    cin >> t >> m;
    for (int i = 1, w, x; i <= m; i++) {
        cin >> w >> x;
        for (int j = t; j >= w; j--)
            dp[j] = max(dp[j], dp[j-w] + x);
    }
    return cout << dp[t] << endl, 0;
}
