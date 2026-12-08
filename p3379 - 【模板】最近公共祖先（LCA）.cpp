// https://www.luogu.com.cn/problem/P3379

#include <cmath>
#include <iostream>
using namespace std;

constexpr int N = 5e5 + 3;
int fa[N][31], hd[N], nx[N<<1], to[N<<1], &tot = hd[0], dep[N], n, m, s;

inline void add_edge(int u, int v) {
    nx[++tot] = hd[u];
    hd[u] = tot;
    to[tot] = v;
}

void dfs(int cr) {
    const int& pa = fa[cr][0];
    dep[cr] = dep[pa] + 1;
    for (int i = 1; (1<<i) <= dep[cr]; i++)
        fa[cr][i] = fa[fa[cr][i-1]][i-1];
    for (int e = hd[cr]; e; e = nx[e]) {
        int ch = to[e];
        if (ch == pa) continue;
        fa[ch][0] = cr;
        dfs(ch);
    }
}

int lca(int u, int v) {
    if (dep[u] < dep[v]) swap(u, v);
    int gap = dep[u] - dep[v];
    for (int i = 0; gap; i++, gap>>=1)
        if (gap & 1) u = fa[u][i];
    if (u == v) return u;
    for (int i = (int)log2(dep[u]); i >= 0; i--) {
        if (fa[u][i] != fa[v][i])
            u = fa[u][i], v = fa[v][i];
    }
    return fa[u][0];
}

int main() {
    ios::sync_with_stdio(false);
    cin.tie(nullptr);
    cin >> n >> m >> s;
    for (int i = 1; i < n; i++) {
        int x, y;
        cin >> x >> y;
        add_edge(x, y);
        add_edge(y, x);
    }
    dfs(s);
    while (m--) {
        int a, b;
        cin >> a >> b;
        cout << lca(a, b) << '\n';
    }
    return 0;
}
