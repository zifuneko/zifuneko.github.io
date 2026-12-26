#include<bits/stdc++.h>
using namespace std;

const int N = 1e6+5;
#define int long long
int n, q, val[N], len, res, ans[N], sum, num[N];
int tot, p[N], c[N], tmp[N], cnt;
char op;
struct Qry {int l, r, t, id;} qry[N];

bool cmp(Qry a,Qry b)
{
    int ida1 = (a.l - 1) / len + 1,idb1 = (b.l - 1) / len + 1;
    int ida2 = (a.r - 1) / len + 1,idb2 = (b.r - 1) / len + 1;

    if(ida1 != idb1) return ida1 < idb1;
    else if(ida2 != idb2) return ida2 < idb2;
    else return a.t < b.t;
}
void add(int pos) {sum += (++num[val[pos]] == 1);}
void del(int pos) {sum -= (--num[val[pos]] == 0);}

void addt(int l,int r,int id)
{
    if(p[id] < l || r < p[id]) tmp[id] = val[p[id]],val[p[id]] = c[id];
    //如果修改的位置在区间外：1.记录修改前的值；2.修改当前值。
    else del(p[id]),tmp[id] = val[p[id]],val[p[id]] = c[id],add(p[id]);
    //如果修改的位置在区间内：1.删除对应的项；2.记录修改前的值；3.修改当前值；4.加入修改后的项。
}

void delt(int l,int r,int id)
{
    if(p[id] < l || r < p[id]) val[p[id]] = tmp[id];
    //如果修改的位置在区间外：1.直接还原到上一次的取值。
    else del(p[id]),val[p[id]] = tmp[id],add(p[id]);
    //如果修改的位置在区间内：1.删除对应的项；2.直接还原到上一次的取值；3.加入还原后的项。
}

void mo()
{
    len = pow(n, 2.0 / 3);

    sort(qry + 1, qry + cnt + 1, cmp);

    for(int i = 1,l = 1,r = 0,t = 0;i <= q;++i) {
        while(l > qry[i].l) add(--l);
        while(r < qry[i].r) add(++r);
        while(r > qry[i].r) del(r--);
        while(l < qry[i].l) del(l++);
        while(t < qry[i].t) addt(l,r,++t);
        while(t > qry[i].t) delt(l,r,t--);
        ans[qry[i].id] = sum;
    }
}

signed main()
{
    ios::sync_with_stdio(false);

    cin >> n >> q;
    for(int i = 1; i <= n; ++i) cin >> val[i];
    for(int i = 1; i <= q; ++i) {
        cin >> op;
        if(op == 'R') cin >> p[++tot] >> c[tot];
        else cin >> qry[++cnt].l >> qry[cnt].r, qry[cnt].id = cnt, qry[cnt].t = tot;
    }

    mo();
    for(int i = 1; i <= cnt; ++i) cout << ans[i] << '\n';

    return 0;
}
