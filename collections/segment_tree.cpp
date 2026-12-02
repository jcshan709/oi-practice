/*
    线段树
    线段树是一种可以实现高效的 单点修改、单点查询、区间修改、区间查询 的数据结构。

    以区间加法、区间求和为例
*/

constexpr int N = 1e5 + 3;

// 堆式存储策略：节点 x 的左孩子为 2x == x<<1，右孩子为 2x+1 == x<<1|1
int tr[N<<2], len[N<<2];
int lazy[N<<2], data[N];

// 从子树更新自身
inline void push_up(int cr) {
    tr[cr] = tr[cr<<1] + tr[cr<<1|1];
}

// 懒更新
inline void lazy_update(int cr, int x) {
    tr[cr] += len[cr] * x;
    lazy[cr] += x;
}

// 懒标记下传
inline void push_down(int cr) {
    if (!lazy[cr]) return;
    lazy_update(cr<<1, lazy[cr]);
    lazy_update(cr<<1|1, lazy[cr]);
    lazy[cr] = 0;
}

// 建树
void build(int cr, int l, int r) {
    len[cr] = r - l + 1; // 维护区间长度
    if (l == r) tr[cr] = data[l]; // 叶子节点的值为原数据
    int mid = l + (r-l>>1); // (l + r) / 2
    build(cr<<1, l, mid); // 建立左子树
    build(cr<<1|1, mid+1, r); // 建立右子树
    push_up(cr); // 建完子树，更新自己的值
}

// 区间修改
// l 与 r 表示节点区间
// ll 与 rr 表示修改区间
void update(int cr, int l, int r, int ll, int rr, int x) {
    if (ll <= l && r <= rr) return lazy_update(cr, x); // 如果被完全覆盖，则懒更新
    push_down(cr); // 操作子树前一定要下传懒标记！
    int mid = l + (r-l>>1);
    if (ll <= mid)
        update(cr<<1, l, mid, ll, rr, x); // 如果左子树与修改区间重叠则更新
    if (mid < rr /* mid+1 <= rr */)
        update(cr<<1|1, mid+1, r, ll, rr, x); // 同理
    push_up(cr); // 更新完子树还要更新自身
}

// 单点修改，无需懒标记
void update_single(int cr, int l, int r, int idx, int x) {
    if (l == r) return (void)(tr[cr] += x); // 叶子节点，直接更新
    int mid = l + (r-l>>1);
    if (idx <= mid)
        update_single(cr<<1, l, mid, idx, x); // 位于左子树
    else
        update_single(cr<<1|1, mid+1, r, idx, x); // 位于右子树
    push_up(cr); // 更新完子树还要更新自身
}

// 区间查询
int query(int cr, int l, int r, int ll, int rr) {
    if (ll <= l && r <= rr) return tr[cr]; // 完全覆盖，直接返回
    push_down(cr); // 操作子树前别忘下传懒标记
    int mid = l + (r-l>>1), ans = 0;
    if (ll <= mid) ans += query(cr<<1, l, mid, ll, rr);
    if (mid < rr) ans += query(cr<<1|1, mid+1, r, ll, rr);
    return ans; // 查询就不需要 push_up 更新自身了
}

// 单点查询，本质就是查询长度为1的区间
int query_single(int cr, int l, int r, int idx) {
    return query(cr, l, r, idx, idx);
}

