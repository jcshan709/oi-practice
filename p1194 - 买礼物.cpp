#include <algorithm>
#include <iostream>
using namespace std;

constexpr int B = 503;

struct Edge {
    int fr, to, w;
} e[B*B];
int rt[B], a, b;

bool operator<(const Edge& x, const Edge& y) {
    return x.w < y.w;
}

inline void add_edge(int u, int v, int w) {
    static int cnt = 0;
    e[cnt++] = {u, v, w};
}

int find(int x) {
    while (x != rt[x]) x = rt[x] = rt[rt[x]];
    return x;
}

int kruskal() {
    for (int i = 0; i < b; i++) rt[i] = i;
    sort(e, e + b * b);
    int ans = 0;
    for (int i = 0, c = 0; i < b*b && c < b-1; i++) {
        auto [u, v, w] = e[i];
        u = find(u), v = find(v);
        if (u == v) continue;
        rt[u] = v;
        ans += w;
        c++;
    }
    return ans;
}

int main() {
    ios::sync_with_stdio(false);
    cin.tie(nullptr);
    cin >> a >> b;
    for (int i = 1; i <= b; i++) {
        for (int j = 1; j <= b; j++) {
            int x;
            cin >> x;
            if (i == j || !x) continue;
            add_edge(i, j, x);
        }
        add_edge(b+1, i, a);
    }
    b++;
    return cout << kruskal() << endl, 0;
}
