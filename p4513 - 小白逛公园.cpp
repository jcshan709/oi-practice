// https://www.luogu.com.cn/problem/P4513

#include <iostream>
#include <algorithm>
using namespace std;

constexpr int N = 5e5 + 3;
int n, m;
int tr[N<<2], sc[N], maxl[N<<2], maxr[N<<2], maxs[N<<2];

inline void push_up(int cr) {
    tr[cr] = tr[cr<<1] + tr[cr<<1|1];
    if (maxr[cr<<1] < 0 && maxl[cr<<1|1] < 0)
        maxs[cr] = max(maxr[cr<<1], maxl[cr<<1|1]);
    else {
        maxs[cr] = 0;
        maxs[cr] += max(maxr[cr<<1], 0);
        maxs[cr] += max(maxl[cr<<1|1], 0);
    }
    maxs[cr] = max(maxs[cr], max(maxs[cr<<1], maxs[cr<<1|1]));
    maxl[cr] = max(maxl[cr<<1], tr[cr<<1] + maxl[cr<<1|1]);
    maxr[cr] = max(maxr[cr<<1|1], tr[cr<<1|1] + maxr[cr<<1]);
}

void build(int cr, int l, int r) {
    if (l == r) return (void)(maxl[cr] = maxr[cr] = maxs[cr] = tr[cr] = sc[l]);
    int mid = l + (r-l>>1);
    build(cr<<1, l, mid);
    build(cr<<1|1, mid+1, r);
    push_up(cr);
}

void update(int cr, int l, int r, int idx, int x) {
    if (idx < l || idx > r) return;
    if (l == r) return (void)(maxl[cr] = maxr[cr] = maxs[cr] = tr[cr] = x);
    int mid = l + (r-l>>1);
    if (l <= idx && idx <= mid) update(cr<<1, l, mid, idx, x);
    else if (mid < idx && idx <= r) update(cr<<1|1, mid+1, r, idx, x);
    push_up(cr);
}

tuple<int, int, int, int> query(int cr, int l, int r, int ll, int rr) {
    if (ll <= l && r <= rr) return {tr[cr], maxs[cr], maxl[cr], maxr[cr]};
    int mid = l + (r-l>>1);
    if (ll <= mid && mid < rr) {
        auto [lt, ls, lls, lrs] = query(cr<<1, l, mid, ll, rr);
        auto [rt, rs, rls, rrs] = query(cr<<1|1, mid+1, r, ll, rr);
        int ct = lt + rt;
        int cs = 0;
        if (lrs < 0 && rls < 0)
            cs = max(lrs, rls);
        else {
            cs += max(lrs, 0);
            cs += max(rls, 0);
        } 
        cs = max(cs, max(ls, rs));
        int cls = max(lls, lt + rls);
        int crs = max(rrs, rt + lrs);
        return {ct, cs, cls, crs};
    }
    else if (ll <= mid) return query(cr<<1, l, mid, ll, rr);
    else return query(cr<<1|1, mid+1, r, ll, rr);
}

int main() {
    ios::sync_with_stdio(false);
    cin.tie(nullptr);
    cin >> n >> m;
    for (int i = 1; i <= n; i++)
        cin >> sc[i];
    build(1, 1, n);
    for (int i = 1; i <= m; i++) {
        int k, a, b;
        cin >> k >> a >> b;
        if (k == 1) {
            if (a > b) swap(a, b);
            cout << get<1>(query(1, 1, n, a, b)) << '\n';
        }
        else update(1, 1, n, a, b);
    }
    return 0;
}
