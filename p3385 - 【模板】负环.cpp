// https://www.luogu.com.cn/problem/P3385

#include <iostream>
#include <cstring>
#include <queue>
using namespace std;
constexpr int N = 2003, M = 6003;

int hd[N], to[M], nx[M], wt[M], &tot = hd[0], n, m, t, dis[N], cnt[N];
bool vis[N];

inline void add_edge(int u, int v, int w) {
    nx[++tot] = hd[u];
    hd[u] = tot;
    to[tot] = v;
    wt[tot] = w;
}

bool spfa(int src) {
    memset(vis, 0, sizeof(vis));
    memset(dis, 0x3F, sizeof(dis));
    memset(cnt, 0, sizeof(cnt));
    queue<int> que;
    dis[src] = 0, vis[src] = 1;
    que.push(src);
    while (!que.empty()) {
        int u = que.front(); que.pop();
        vis[u] = 0;
        for (int e = hd[u]; e; e = nx[e]) {
            int v = to[e], d = wt[e];
            if (dis[u] + d < dis[v]) {
                if ((cnt[v] = cnt[u]+1) >= n) return true;
                dis[v] = dis[u] + d;
                if (!vis[v]) que.push(v), vis[v] = 1;
            }
        }
    }
    return false;
}

int main() {
    ios::sync_with_stdio(false);
    cin >> t;
    while (t--) {
        tot = 0;
        memset(hd, 0, sizeof(hd));
        cin >> n >> m;
        for (int i = 1; i <= m; i++) {
            int u, v, w;
            cin >> u >> v >> w;
            add_edge(u, v, w);
            if (w >= 0) add_edge(v, u, w);
        }
        cout << (spfa(1) ? "YES" : "NO") << endl;
    }
    return 0;
}
