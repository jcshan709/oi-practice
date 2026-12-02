// https://www.luogu.com.cn/problem/P3374

#include <iostream>
#include <cassert>
using namespace std;

constexpr int N = 5e5 + 3;
int c[N<<1], n, m;

inline int lowbit(int x) { return x & -x; }

void add(int idx, int x) {
    while (idx <= n) {
        c[idx] += x;
        idx += lowbit(idx);
    }
}

int query(int x) {
    int ans = 0;
    while (x) {
        ans += c[x];
        x -= lowbit(x);
    }
    return ans;
}

int query(int l, int r) { return query(r) - query(l - 1); }

int main() {
    cin >> n >> m;
    for (int i = 1, x; i <= n; i++) {
        cin >> x;
        add(i, x);
    }
    while (m--) {
        int op, x, y;
        cin >> op >> x >> y;
        if (op == 1) add(x, y);
        else cout << query(x, y) << endl;
    }
    return 0;
}
