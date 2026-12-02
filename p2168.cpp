// https://www.luogu.com.cn/problem/P2168

#include <algorithm>
#include <functional>
#include <iostream>
#include <queue>
#include <utility>
#include <vector>
using namespace std;

int main() {
    ios::sync_with_stdio(false);

    int n, k;
    cin >> n >> k;

    using Node = pair<long long, int>;  // 权重、子树高度
    priority_queue<Node, vector<Node>, greater<Node>> que;

    for (int i = 0; i < n; ++i) {
        long long w;
        cin >> w;
        que.emplace(w, 0);
    }

    int pad = (k - 1 - (n - 1) % (k - 1)) % (k - 1);
    for (int i = 0; i < pad; ++i) {
        que.emplace(0, 0);
    }

    long long cost = 0;
    while (que.size() > 1) {
        long long sum = 0;
        int mx_h = 0;

        for (int i = 0; i < k; ++i) {
            auto [w, h] = que.top();
            que.pop();
            sum += w;
            mx_h = max(mx_h, h);
        }

        cost += sum;
        que.emplace(sum, mx_h + 1);
    }

    cout << cost << endl << que.top().second << endl;
    return 0;
}