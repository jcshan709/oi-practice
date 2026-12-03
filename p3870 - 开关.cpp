// https://www.luogu.com.cn/problem/P3870

#include <iostream>
using namespace std;

constexpr int N = 1e5 + 3;
int tr[N<<2];
bool lazy[N<<2];
int n, m;

inline void lazy_update(int rt, int ll, int rr) {
    tr[rt] = (rr-ll+1-tr[rt]);
    lazy[rt] ^= 1;
}

inline void push_down(int rt, int ll, int rr) {
    if (!lazy[rt]) return;
    lazy[rt] = 0;
    int mid = ll + (rr-ll>>1);
    lazy_update(rt<<1, ll, mid);
    lazy_update(rt<<1|1, mid+1, rr);
}

inline void push_up(int rt) {
    tr[rt] = tr[rt<<1] + tr[rt<<1|1];
}

int query(int rt, int l, int r, int ll, int rr) {
    if (l <= ll && rr <= r) return tr[rt];
    push_down(rt, ll, rr);
    int mid = ll + (rr-ll >> 1);
    int ans = 0;
    if (l <= mid) ans += query(rt<<1, l, r, ll, mid);
    if (mid < r) ans += query(rt << 1 | 1, l, r, mid+1, rr);
    return ans;
}

int query(int l, int r) {
    return query(1, l, r, 1, n);
}

void update(int rt, int l, int r, int ll, int rr) {
    if (l <= ll && rr <= r) return lazy_update(rt, ll, rr);
    push_down(rt, ll, rr);
    int mid = ll + (rr-ll >> 1);
    if (l <= mid) update(rt<<1, l, r, ll, mid);
    if (mid < r) update(rt<<1|1, l, r, mid+1, rr);
    push_up(rt);
}

void update(int l, int r) {
    update(1, l, r, 1, n);
}

int main() {
    cin >> n >> m;
    while (m--) {
        int c, a, b;
        cin >> c >> a >> b;
        if (c) cout << query(a, b) << endl;
        else update(a, b);
    }
    return 0;
}
