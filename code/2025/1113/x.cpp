#include<bits/stdc++.h>
using namespace std;
#define int long long

const int MAX = 1e6+5;
const int INF = -1e18;
#define lson(x) (x << 1)
#define rson(x) (x << 1 | 1)
#define mid ((l + r) >> 1)

int n, m, val[MAX];
struct Segment_Tree
{
    int l, r;
    long long val, tag, f;
}
tree[MAX << 2];



void debug_node(int u, string msg) {
    cout << msg << " Node " << u << " [" << tree[u].l << "," << tree[u].r << "] val=" << tree[u].val;
    if(tree[u].f) cout << " f=" << tree[u].f;
    if(tree[u].tag) cout << " tag=" << tree[u].tag;
    cout << endl;
}

inline bool out(int u, int l, int r) {return tree[u].l > r || tree[u].r < l;}
inline bool in(int u, int l, int r) {return tree[u].l >= l && tree[u].r <= r;}
inline void pushup(int u) {if(tree[u].l != tree[u].r) tree[u].val = max(tree[lson(u)].val, tree[rson(u)].val);}

inline void pushdown(int u)
{
    if(tree[u].f)
    {
        tree[lson(u)].f = tree[u].f;
        tree[lson(u)].val = tree[u].f;
        tree[lson(u)].tag = 0;
        tree[rson(u)].f = tree[u].f;
        tree[rson(u)].val = tree[u].f;
        tree[rson(u)].tag = 0;
        tree[u].f = 0;
    }
    if(tree[u].tag)
    {
        tree[lson(u)].tag += tree[u].tag;
        tree[lson(u)].val += tree[u].tag;
        tree[rson(u)].tag += tree[u].tag;
        tree[rson(u)].val += tree[u].tag;
        tree[u].tag = 0;
    }
}

long long query(int u, int l, int r)
{
    if(out(u, l, r)) return INF;
    if(in(u, l, r)) return tree[u].val;
    pushdown(u);
    return max(query(lson(u), l, r), query(rson(u), l, r));
}

void modify(int u, int l, int r, int x, int op)
{
    debug_node(u, "Enter modify");
    cout << "  Target: [" << l << "," << r << "] op=" << op << " x=" << x << endl;
    
    if(out(u, l, r)) {
        cout << "  OUT - return" << endl;
        return;
    }
    if(in(u, l, r)) {
        cout << "  IN - applying operation" << endl;
        if(op == 2) 
        {
            tree[u].tag += x;
            tree[u].val += x;
        }
        else 
        {
            tree[u].f = x;
            tree[u].val = x;
            tree[u].tag = 0;
        }
        debug_node(u, "  After operation");
        return;
    }
    else
    {
        cout << "  PARTIAL - pushdown and recurse" << endl;
        pushdown(u);
        modify(lson(u), l, r, x, op);
        modify(rson(u), l, r, x, op);
        pushup(u);
        debug_node(u, "  After pushup");
    }
}

void build(int u, int l, int r)
{
    tree[u].l = l;
    tree[u].r = r;
    tree[u].tag = 0;
    tree[u].f = 0;
    if(l == r) 
    {
        tree[u].val = val[l]; 
        cout << "Build leaf node " << u << " [" << l << "," << r << "] = " << val[l] << endl;
        return;
    }
    cout << "Build node " << u << " [" << l << "," << r << "]" << endl;
    build(lson(u), l, mid);
    build(rson(u), mid+1, r);
    pushup(u);
}

void debug_tree() {
    cout << "Tree state: ";
    for(int i = 1; i <= n; i++) {
        cout << query(1, i, i) << " ";
    }
    cout << endl;
}

signed main()
{
    ios::sync_with_stdio(false);
    cin.tie(0);
    
    n = 4; m = 4;
    val[1] = 10; val[2] = 4; val[3] = -3; val[4] = -7;
    
    cout << "=== BUILDING ===" << endl;
    build(1, 1, n);
    debug_tree();

    cout << "\n=== OPERATION 1: 1 1 3 0 ===" << endl;
    modify(1, 1, 3, 0, 1);
    debug_tree();

    cout << "\n=== OPERATION 2: 2 3 4 -4 ===" << endl;
    modify(1, 3, 4, -4, 2);
    debug_tree();

    cout << "\n=== OPERATION 3: 1 2 4 -9 ===" << endl;
    modify(1, 2, 4, -9, 1);
    debug_tree();

    cout << "\n=== QUERY: 3 1 4 ===" << endl;
    cout << "Result: " << query(1, 1, 4) << endl;

    return 0;
}