// https://www.luogu.com.cn/problem/P4568

#include <iostream>
#include <queue>
#include <utility>
#include <cstring>
using namespace std;

constexpr int N = 10007, M = 50007, K = 17, NK = N * K, MK = 2100007;
int n, m, k, s, t, nx[MK], hd[NK], to[MK], w[MK], cnt, dis[NK];

inline void add_edge(int u, int v, int w) {
    nx[++cnt] = hd[u];
    hd[u] = cnt;
    ::w[cnt] = w;
    to[cnt] = v;
}

void dijkstra(int src) {
    using T = pair<int, int>;
    priority_queue<T, vector<T>, greater<T>> que;
    memset(dis, 0x7F, N*K << 2);
    dis[src] = 0;
    que.emplace(0, src);
    while (!que.empty()) {
        auto [d, u] = que.top();
        que.pop();
        if (d != dis[u]) continue;
        for (int edge = hd[u]; edge; edge = nx[edge]) {
            int v = to[edge];
            if (d + w[edge] < dis[v]) {
                dis[v] = d + w[edge];
                que.emplace(dis[v], v);
            }
        }
    }
}

int main() {
    cin >> n >> m >> k >> s >> t;
    for (int i = 1, a, b, c; i <= m; i++) {
        cin >> a >> b >> c;
        for (int j = 0; j <= k; j++) {
            add_edge(a + j * n, b + j * n, c);
            add_edge(b + j * n, a + j * n, c);
        }
        for (int j = 0; j < k; j++) {
            add_edge(a + j * n, b + (j + 1) * n, 0);
            add_edge(b + j * n, a + (j + 1) * n, 0);
        }
    }
    dijkstra(s);
    for (int i = 1; i <= k; i++)
        dis[t] = min(dis[t], dis[t + n * i]);
    return cout << dis[t] << endl, 0;
}