// https://www.luogu.com.cn/problem/P5461

#include <iostream>
using namespace std;

constexpr int N = 13;
bool mp[1<<N][1<<N];

void judge(int n, int bx, int by) {
    if (!n) {
        mp[bx][by] = 1;
        return;
    }
    n--;
    judge(n, bx+(1<<n), by);
    judge(n, bx, by+(1<<n));
    judge(n, bx+(1<<n), by+(1<<n));
}

int main() {
    int n;
    cin >> n;
    judge(n, 1, 1);
    for (int i = 1; i <= 1<<n; i++) {
        for (int j = 1; j <= 1<<n; j++)
            cout << mp[i][j] << ' ';
        cout << endl;
    }
    return 0;
}
