/*
    图的存储

    图基本可以分为两种：有向图和无向图，后者可看作每条边都存在对应反向边的有向图
    一个图结构涉及到的内容有：点和边
    常用的存图方式有三种，这里会一一对比
    依照惯例，往往使用 n 表示点数量，m 表示边数量
*/

#include <vector>
#include <utility>
/*
    邻接矩阵
    通过二维数组直接存储每两个点间的连通情况
    实现简单，但是会造成极大量的空间浪费，极其容易爆空间，大多情况下不使用
    仅适用于小规模数据
    复杂度：
        查边     O(1)
        遍历     O(n)
        全图遍历 O(n^2)
        空间     O(n^2) ⚠️
*/
namespace matrix {
    constexpr int N = 1e4 + 3;
    int g[N][N], n;

    // u --> v，成本（如距离/价格等）为 w
    // 只看连通性不考虑成本可以将 w 记为 1
    inline void add_edge(int u, int v, int w) {
        g[u][v] = w;
    }

    // 遍历点 u 连通的点并执行某些操作
    void traverse(int u) {
        for (int v = 1; v <= n; v++) {
            int w = g[u][v];
            if (w) {
                /* ... */
            }
        }
    }
}

/*
    邻接表
    与邻接矩阵不同，第二维采用动态数组（如 vector）实现，用一点时间成本大幅降低空间复杂度
    只存储连通的点
    适用于大部分情况
    复杂度：
        查边/遍历 O(m)
        遍历全图  O(n+m)
        空间      O(m)
*/
namespace table {
    constexpr int N = 1e5 + 3;
    // pair 两个数据分别存点和边长
    std::vector<std::pair<int, int>> g[N];
    int n;

    void add_edge(int u, int v, int w) {
        g[u].emplace_back(v, w);
    }

    void traverse(int u) {
        // 这种写法称为「结构化绑定」，是 C++17 特性
        // https://www.cnblogs.com/fireinstone/articles/17378447.html
        // https://cppreference.cn/cpp/language/structured_binding
        for (auto [v, w] : g[u]) {
            /* ... */
        }
    }
}

/*
    链式前向星
    使用链表存储边信息，为每条边分配编号
    适用于绝大多数情况，尤其适合于网络流
    无动态内存分配开销，大规模数据下优于邻接表
    本人最常用的存图方式
    复杂度：
        查边     O(m)
        遍历     O(m)
        遍历全图 O(n+m)
        空间     O(m)
*/
namespace linked_forward_star {
    constexpr int N = 1e5 + 3, M = 1e4 + 3;
    /*
        hd[i]: head 数组，编号为 i 的点的第一条边
        nx[i]: next 数组，与编号为 i 的边相同起点的下一条边
        to[i]: to 数组，编号为 i 的边的终点
        wt[i]: weight 数组，编号为 i 的边的成本
          cnt: count，当前边的总数
    */
    int hd[N], to[M], nx[M], wt[M], cnt = 1;

    inline void add_edge(int u, int v, int w) {
        nx[++cnt] = hd[u]; // cnt+1，记为下一条边的编号
        hd[u] = cnt;       // 将下一条边记为 u 的第一条边
                           // 同时更新 nx 让该边的下一条指向原本的第一条
        wt[cnt] = w;
        to[cnt] = v;
    }

    void traverse(int u) {
        // 遍历 u 的所有边，edge = 0 时即遍历完毕
        for (int edge = hd[u]; edge; edge = nx[edge]) {
            int v = to[edge], w = wt[edge];
            /* ... */
        }
    }
}
