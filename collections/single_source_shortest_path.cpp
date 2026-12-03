/*
    单源最短路算法
    从一个点出发，求到任意点的最短路
*/

#include <cstring>
#include <functional>
#include <queue>
#include <vector>

constexpr int N = 1003, M = 6003;

/*
    Shortest Path Faster Algorithm
    正式名：使用队列优化的 Bellman-Ford 算法
    复杂度 O(mn) ⚠️
    适合有负边的情况
*/
namespace SPFA {
    // 链式前向星存图
    int hd[N], nx[M], to[M], wt[M], tot, n;

    int dis[N]; // 距离
    int cnt[N]; // 每个点的最短路经过的边数
    bool vis[N]; // 标记，防止同一个点多次入队
    // 返回值：是否存在最短路（是否无可达的负环）
    bool spfa(int src) {
        memset(dis, 0x3F, sizeof(dis)); // 初始状态，到每点最短距离为无穷
        std::queue<int> que; // 存储即将更新的点
        dis[src] = 0, vis[src] = 1; // 原点的距离为 0
        que.push(src);
        while (!que.empty()) {
            int u = que.front(); que.pop();
            vis[u] = 0; // 出队之后去掉标记
            int du = dis[u];
            for (int e = hd[u]; e; e = nx[e]) {
                int v = to[e], dv = wt[e];
                if (du + dv < dis[v]) { // 如果当前遍历到的路径小于已经记录的最短距离
                    dis[v] = du + dv; // 那就更新当前最短距离
                    cnt[v] = cnt[u] + 1; // 同时更新最短路经过的边数
                    if (cnt[v] >= n) return false; // 如果经过的边数超过了 n-1，说明必有负环存在
                    if (!vis[v]) que.push(v), vis[v] = 1; // 如果 v 不在队中则入队
                }
            }
        }
        return true; // 迭代完华，最短路存在
    }
}

/*
    Dijkstra
    唯一真神
    适合任何无负边的情况 ⚠️
    朴素实现的复杂度为   O(m + n^2)，适合稠密图
    使用优先队列（堆）优化后为 O(m log m)，适合稀疏图
*/
namespace Dijkstra {
    // 链式前向星存图
    int hd[N], nx[M], to[M], wt[M], tot, n;
    int dis[N]; // 距离

    // 堆优化的 dijkstra
    void dijkstra(int src) {
        memset(dis, 0x3F, sizeof(dis));
        // 维护一个小根堆，元素为 (距离, 编号) 的元组
        // 每次取当前距离最短的点进行更新
        // 可证明 每次更新得到的 距离最短的点 的距离 就是实际上的最短距离 ⭐
        using T = std::pair<int, int>;
        std::priority_queue<T, std::vector<T>, std::greater<T>> que;
        dis[src] = 0;
        que.emplace(0, src);
        while (!que.empty()) {
            auto [du, u] = que.top();
            que.pop();
            if (du != dis[u]) continue; // 如果入队时的距离和最短距离不同
                                        // 则该点必不是第一次入队
                                        // 直接跳过重复的点
            for (int e = hd[u]; e; e = nx[e]) {
                int v = to[e], dv = wt[e];
                if (du + dv < dis[v]) {
                    dis[v] = du + dv;
                    que.emplace(dis[v], v);
                }
            }
        }
    }
}
