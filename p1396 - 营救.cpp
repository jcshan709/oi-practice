#include <algorithm>
#include <cstring>
#include <iostream>
#include <queue>
#include <utility>
using namespace std;

constexpr int M = 2e4 + 3, N = 1e4 + 3;

struct Edge {
    int fr, to, w;
} e[M];
int rt[N], n, m, s, t;
int hd[N], nx[M<<1], to[M<<1], wt[M<<1], dis[N];

bool operator<(const Edge& x, const Edge& y) noexcept {
    return x.w < y.w;
}

inline void add_edge(int u, int v, int w) noexcept {
    static int cnt = 0;
    e[cnt++] = {u, v, w};
}

int find(int x) noexcept {
    while (x != rt[x]) x = rt[x] = rt[rt[x]];
    return x;
}

template<class Fn>
bool kruskal(Fn func) {
    for (int i = 1; i <= m; i++) rt[i] = i;
    sort(e, e + m);
    int c = 0;
    for (int i = 0; i < m && c < n-1; i++) {
        auto [u, v, w] = e[i];
        u = find(u), v = find(v);
        if (u == v) continue;
        rt[u] = v;
        func(func, e[i], 0);
        c++;
    }
    return c == n-1;
}

void dijkstra(int s) {
    memset(dis, 0x3F, sizeof(dis));
    using T = pair<int, int>;
    priority_queue<T, vector<T>, greater<T>> que;
    que.emplace(0, s);
    while (!que.empty()) {
        auto [d, u] = que.top();
        que.pop();
        if (d >= dis[u]) continue;
        dis[u] = d;
        for (auto ed = hd[u]; ed; ed = nx[ed])
            que.emplace(max(wt[ed], d), to[ed]);
    }
}

int main() {
    ios::sync_with_stdio(false);
    cin.tie(nullptr);
    cin >> n >> m >> s >> t;
    for (int i = 1; i <= m; i++) {
        int u, v, w;
        cin >> u >> v >> w;
        add_edge(u, v, w);
    }
    int cnt = 0;
    kruskal([&cnt](auto self, Edge& e, bool stat) -> void {
        auto [u, v, w] = e;
        if (stat) swap(u, v);
        nx[++cnt] = hd[u];
        hd[u] = cnt;
        wt[cnt] = w;
        to[cnt] = v;
        if (!stat) self(self, e, 1);
    });
    dijkstra(s);
    cout << dis[t] << endl;
    return 0;
}
