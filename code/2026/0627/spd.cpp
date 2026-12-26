struct Seg_tree
{
    int node[N], lazy[N], ls[N], rs[N], cnt = 1;
    void pushup(int now)
    {
        node[now] = node[ls[now]] ? node[rs[now]];
    }
    void pushdown(int now)
    {
        if (ls[now] == 0)
            ls[now] = ++cnt;
        if (rs[now] == 0)
            rs[now] = ++cnt;

        if(lazy[now] != ???)
        {
            lazy[ls[now]] ? = lazy[now];
            lazy[rs[now]] ? = lazy[now];
            node[ls[now]] ? = lazy[now];
            node[rs[now]] ? = lazy[now];
            lazy[now] =   ? ;
        }
    }
    int query(int now, int l, int r, int ql, int qr)
    {
        if (ql <= l && r <= qr)
            return node[now];
        pushdown(now);

        int res = ? ;
        if (ql <= mid)
            res ? query(ls[now], l, mid, ql, qr);
        if (mid < qr)
            res ? query(rs[now], mid + 1, r, ql, qr);
        return res;
    }
    void modify(int now, int l, int r, int ql, int qr, int val)
    {
        if (ql <= l && r <= qr)
        {
            node[now] ? = val, lazy[now] ? = val;
            return;
        }
        pushdown(now);

        if (ql <= mid)
            modify(ls[now], l, mid, ql, qr, val);
        if (mid < qr)
            modify(rs[now], mid + 1, r, ql, qr, val);
        pushup(now);
    }
} sk;
