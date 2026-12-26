#include<bits/stdc++.h>
using namespace std;
#define int long long

const int MAX = 2e5+5;
const int INF = -1e18;
struct Segment_Tree{
    int l, r;
    int val;
}
tree1[MAX << 2],
tree2[MAX << 2],
tree3[MAX << 2],
tree4[MAX << 2];
int n, Q, val1[MAX], val2[MAX], val3[MAX], val4[MAX];

inline int ls(int x) {return x << 1;}
inline int rs(int x) {return x << 1 | 1;}

// -1-
inline bool in1(int u, int l, int r) {if(tree1[u].l >= l && tree1[u].r <= r) return 1; return 0;}
inline bool out1(int u, int l, int r) {if(tree1[u].l > r || tree1[u].r < l) return 1; return 0;}
inline void pushup1(int u) {if(tree1[u].l != tree1[u].r) tree1[u].val = max(tree1[ls(u)].val, tree1[rs(u)].val);} // *

int query1(int u, int l, int r)
{
    if(in1(u, l, r)) return tree1[u].val;
    if(out1(u, l, r)) return INF;
    return max(query1(ls(u), l, r), query1(rs(u), l, r));
}

void modify1(int u, int l, int r, int x)
{
    if(out1(u, l, r)) return;
    if(in1(u, l, r)) { tree1[u].val = x; return; }
    modify1(ls(u), l, r, x);
    modify1(rs(u), l, r, x);
    pushup1(u);
}

void build1(int u, int l, int r)
{
    tree1[u].l = l;
    tree1[u].r = r;
    if(l == r) {tree1[u].val = val1[l]; return;}
    int mid = (l + r) >> 1;
    build1(ls(u), l, mid);
    build1(rs(u), mid+1, r);
    pushup1(u);
}

// -2-
inline bool in2(int u, int l, int r) {if(tree2[u].l >= l && tree2[u].r <= r) return 1; return 0;}
inline bool out2(int u, int l, int r) {if(tree2[u].l > r || tree2[u].r < l) return 1; return 0;}
inline void pushup2(int u) {if(tree2[u].l != tree2[u].r) tree2[u].val = max(tree2[ls(u)].val, tree2[rs(u)].val);} // *

int query2(int u, int l, int r)
{
    if(in2(u, l, r)) return tree2[u].val;
    if(out2(u, l, r)) return INF;
    return max(query2(ls(u), l, r), query2(rs(u), l, r));
}

void modify2(int u, int l, int r, int x)
{
    if(out2(u, l, r)) return;
    if(in2(u, l, r)) { tree2[u].val = x;  return; }
    modify2(ls(u), l, r, x);
    modify2(rs(u), l, r, x);
    pushup2(u);
}

void build2(int u, int l, int r)
{
    tree2[u].l = l;
    tree2[u].r = r;
    if(l == r) {tree2[u].val = val2[l]; return;}
    int mid = (l + r) >> 1;
    build2(ls(u), l, mid);
    build2(rs(u), mid+1, r);
    pushup2(u);
}

// -3-
inline bool in3(int u, int l, int r) {if(tree3[u].l >= l && tree3[u].r <= r) return 1; return 0;}
inline bool out3(int u, int l, int r) {if(tree3[u].l > r || tree3[u].r < l) return 1; return 0;}
inline void pushup3(int u) {if(tree3[u].l != tree3[u].r) tree3[u].val = max(tree3[ls(u)].val, tree3[rs(u)].val);} // *

int query3(int u, int l, int r)
{
    if(in3(u, l, r)) return tree3[u].val;
    if(out3(u, l, r)) return INF;
    return max(query3(ls(u), l, r), query3(rs(u), l, r));
}

void modify3(int u, int l, int r, int x)
{
    if(out3(u, l, r)) return;
    if(in3(u, l, r)) { tree3[u].val = x; return; } 
    modify3(ls(u), l, r, x);
    modify3(rs(u), l, r, x);
    pushup3(u);
}

void build3(int u, int l, int r)
{
    tree3[u].l = l;
    tree3[u].r = r;
    if(l == r) {tree3[u].val = val3[l]; return;}
    int mid = (l + r) >> 1;
    build3(ls(u), l, mid);
    build3(rs(u), mid+1, r);
    pushup3(u);
}

// -4-
inline bool in4(int u, int l, int r) {if(tree4[u].l >= l && tree4[u].r <= r) return 1; return 0;}
inline bool out4(int u, int l, int r) {if(tree4[u].l > r || tree4[u].r < l) return 1; return 0;}
inline void pushup4(int u) {if(tree4[u].l != tree4[u].r) tree4[u].val = max(tree4[ls(u)].val, tree4[rs(u)].val);} // *

int query4(int u, int l, int r)
{
    if(in4(u, l, r)) return tree4[u].val;
    if(out4(u, l, r)) return INF;
    return max(query4(ls(u), l, r), query4(rs(u), l, r));
}

void modify4(int u, int l, int r, int x)
{
    if(out4(u, l, r)) return;
    if(in4(u, l, r)) { tree4[u].val = x; return; }; 
    modify4(ls(u), l, r, x);
    modify4(rs(u), l, r, x);
    pushup4(u);
}

void build4(int u, int l, int r)
{
    tree4[u].l = l;
    tree4[u].r = r;
    if(l == r) {tree4[u].val = val4[l]; return;}
    int mid = (l + r) >> 1;
    build4(ls(u), l, mid);
    build4(rs(u), mid+1, r);
    pushup4(u);
}


signed main()
{
    cin >> n >> Q;
    for(int i=1; i<=n; i++)
    {
        int x, y; cin >> x >> y;
        val1[i] = x + y;
        val2[i] = x - y;
        val3[i] = -x + y;
        val4[i] = -x - y;
    }
    build1(1, 1, n);
    build2(1, 1, n);
    build3(1, 1, n);
    build4(1, 1, n);

    while(Q--)
    {
        int i, x, y, op, k;
        cin >> op;
        if(op == 1) 
        {
            cin >> i >> x >> y; 
            val1[i] = x + y;
            val2[i] = x - y;
            val3[i] = -x + y;
            val4[i] = -x - y;
            modify1(1, i, i, val1[i]);
            modify2(1, i, i, val2[i]);
            modify3(1, i, i, val3[i]);
            modify4(1, i, i, val4[i]);
        }
        else
        {
            int l, r, x, y;
            cin >> l >> r >> x >> y;
            int d1 = query1(1, l, r) - x - y;
            int d2 = query2(1, l, r) - x + y;
            int d3 = query3(1, l, r) + x - y;
            int d4 = query4(1, l, r) + x + y;
            cout << max({d1, d2, d3, d4}) << endl;
        }
    }

    return 0;
}