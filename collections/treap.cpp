/*
    Treap，树堆
    此处实现的是 无旋+大根堆 版本

    通过结合 二叉搜索树 与 堆 的性质来实现平衡树
    可以参考 FHQ-Treap 在此基础上实现区间操作
*/


#include <tuple>
#include <utility>
#include <random>
using namespace std;

template<class Engine = std::mt19937_64>
class RawNode {
private:
    static Engine& default_engine() {
        static Engine engine{};
        return engine;
    }
public:
    using key_type = typename Engine::result_type;
    int val; // 权重（要排序的值）
    int cnt; // 出现次数
    key_type key; // 优先级（用于堆维护）
    int sz; // 大小
    RawNode* ch[2]; // 子节点
    RawNode(int v, Engine& engine = RawNode::default_engine()):
        val{v},
        cnt{1},
        key{engine()},
        sz{1},
        ch{nullptr, nullptr} {}

    // 更新大小
    // 调用时机：更新子节点/更新cnt
    inline int update() {
        sz = cnt;
        sz += ch[0] ? ch[0]->sz : 0;
        sz += ch[1] ? ch[1]->sz : 0;
        return sz;
    }

    // 计算排名
    // 最小排名和最大排名由参数决定
    // 注意此处的 upper_bound 和 std::upper_bound 含义不同 ⚠️
    inline int rank(bool upper_bound = 0) const {
        return (ch[0] ? ch[0]->sz : 0) + (upper_bound ? cnt : 1);
    }
    
    // 删除子节点并释放动态内存
    void rm_child() {
        if (ch[0]) ch[0]->rm_child(), delete ch[0], ch[0] = nullptr;
        if (ch[1]) ch[1]->rm_child(), delete ch[1], ch[1] = nullptr;
        sz = cnt;
    }
};

using Node = RawNode<>;
using pNode = Node*;

// 根据值分割树
// 左子树<=threshold，右子树>threshold
pair<pNode, pNode> split(pNode cr, int threshold) {
    if (!cr) return {nullptr, nullptr};
    bool dir = cr->val <= threshold; // 要切哪个子树
    pNode ch[2];
    std::tie(ch[0], ch[1]) = split(cr->ch[dir], threshold);
    cr->ch[dir] = ch[dir^1], ch[dir^1] = cr;
    cr->update();
    return {ch[0], ch[1]};
}

// 根据排名分割树
// 左子树<threshold，右子树>threshold
// 中子树=threshold（仅包含1节点，但cnt数不保证为1）
tuple<pNode, pNode, pNode> split_by_rank(pNode cr, Node::key_type threshold) {
    if (!cr) return {nullptr, nullptr, nullptr};
    if (threshold < cr->rank()) {
        auto [l, m, r] = split_by_rank(cr->ch[0], threshold);
        cr->ch[0] = r;
        cr->update();
        return {l, m, cr};
    }
    if (threshold > cr->rank(1)) {
        auto [l, m, r] = split_by_rank(cr->ch[1], threshold - cr->rank(1));
        cr->ch[1] = l;
        cr->update();
        return {cr, m, r};
    }
    auto [l, r] = cr->ch;
    cr->ch[0] = cr->ch[1] = nullptr;
    cr->update();
    return {l, cr, r};
}

// 合并 xr 和 yr
pNode merge(pNode xr, pNode yr) {
    if (!xr || !yr) return xr ? xr : yr;
    if (yr->key > xr->key) return merge(yr, xr);
    bool dir = yr->val > xr->val;
    xr->ch[dir] = merge(xr->ch[dir], yr);
    xr->update();
    return xr;
}

// 查找某点（BST 做法）
pNode search(pNode cr, int val) {
    if (!cr) return nullptr;
    return val == cr->val ? cr : search(cr->ch[cr->val < val], val);
}

// 插入一个点
pNode insert(pNode cr, int val) {
    auto [l, r] = split(cr, val);
    auto [ll, lr] = split(l, val - 1);
    if (!lr) lr = new RawNode(val);
    else lr->cnt++, lr->update();
    return merge(merge(ll, lr), r);
}

// 删除一个点
// cnt = -1 时会删除该节点
// cnt 不应取除 -1 外的其他非正值
pNode remove(pNode cr, int val, int cnt = 1) {
    auto [l, r] = split(cr, val);
    auto [ll, lr] = split(cr, val - 1);
    if (!lr) return merge(ll, r);
    if (lr->cnt > cnt && cnt != -1) return lr->cnt -= cnt, lr->update(), merge(merge(ll, lr), r);
    delete lr;
    return merge(ll, r);
}

// 查询排名（BST 做法）
// 不存在时返回模拟插入后的排名
Node::key_type query_rank(pNode cr, int val, bool upper_bound = 0) {
    if (!cr) return 1;
    if (val == cr->val) return cr->rank(upper_bound);
    return val < cr->val ? query_rank(cr->ch[0], val) : query_rank(cr->ch[1], val) + cr->rank(1);
}

// 从排名查询值（BST 做法）
// 若 rk 不处于 [1, cr->sz] 内会产生未定义行为
int nth_value(pNode cr, Node::key_type rk) {
    if (rk < cr->rank()) return nth_value(cr->ch[0], rk);
    if (rk > cr->rank(1)) return nth_value(cr->ch[1], rk - cr->rank(1));
    return cr->val;
}
