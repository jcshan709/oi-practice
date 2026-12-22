#include <algorithm>
#include <iostream>
using namespace std;

constexpr int N = 5003, M = 2e5 + 3;

struct Edge {
    int fr, to, w;
} e[M];
int rt[N], n, m, cnt, ans, c;

bool operator<(const Edge& x, const Edge& y) {
    return x.w < y.w;
}

inline void add_edge(int u, int v, int w) {
    e[cnt++] = {u, v, w};
}

int get_root(int cr) {
    return rt[cr] == cr ? cr : rt[cr] = get_root(rt[cr]);
}

void merge(int x, int y) {
    y = get_root(y), x = get_root(x);
    rt[y] = x;
}

int main() {
    ios::sync_with_stdio(false);
    cin >> n >> m;
    for (int i = 1; i <= m; i++) {
        int u, v, w;
        cin >> u >> v >> w;
        add_edge(u, v, w);
    }
    for (int i = 1; i <= n; i++) rt[i] = i;
    sort(e, e + cnt);
    for (int i = 0; i < cnt && c < n-1; i++) {
        auto [u, v, w] = e[i];
        if (get_root(u) == get_root(v))
            continue;
        merge(u, v);
        ans += w;
        c++;
    }
    if (c != n-1) return cout << "orz\n", 0;
    cout << ans << '\n';
    return 0;
}