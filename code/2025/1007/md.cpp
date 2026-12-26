
#include<bits/stdc++.h>
using namespace std;

const int MAX = 2e5+5;
int n, q, val[MAX], ans[MAX], t[MAX], res, len; // res 为当前区间信息，ans[] 为每一个问题的答案
int maxx[MAX], minn[MAX];
struct Qry{int l, r, id, block;} qry[MAX]; // 询问
struct History{int x, maxW, minW, preRes;};
stack<History> history;

bool cmp(Qry a, Qry b)
{
    int ida = (a.l - 1) / len + 1; // 计算第一个区间的左边界块号
    int idb = (b.l - 1) / len + 1; // 计算第二个区间的左边界块号
    return ida < idb || (ida == idb && a.r < b.r);
}

// 加入对应元素并且重算区间信息。
// x 是当前位置(pos)的 val，pos是当前位置，op是是否回滚
void add(int x, int pos, bool op)
{
    if(op == true) history.push({x, maxx[x], minn[x], res});
    maxx[val[x]] = max(maxx[val[x]], pos);
    minn[val[x]] = min(minn[val[x]], pos);
    res = max(res, maxx[x] - minn[x]);
}

void clear()
{
    for(int i=1; i<=n; i++)
        maxx[i] = 0, minn[i] = 0;
    res = 0;
}

void roll_back()
{
    History u = history.top();
    history.pop();
    maxx[u.x] = u.maxW;
    minn[u.x] = u.minW;
    res = u.preRes;
}
void mo()
{
//    Discretize(val, n);

    len = sqrt(n); // 计算块长
    for(int i=1; i<=q; i++) qry[i].block = qry[i].l / len + 1;
    sort(qry + 1, qry + q + 1, cmp);

    for(int i = 1, l = 1, r = 0; i <= q; ++i)
    {
        if(i == 1 || qry[i].block != qry[i-1].block)
        {
            l = r = min(qry[i].block*len, n); clear();
            add(val[l], l, false);
        }
        while(r < qry[i].r) add(val[++r], r, false);
        while(l > qry[i].l) add(val[--l], l, true);
        ans[qry[i].id] = res;
        while(history.empty() == false) roll_back(), l++;
    }
}

int main()
{
    cin >> n;
    for(int i=1; i<=n; i++) cin >> val[i];
    cin >> q;
    for(int i=1; i<=q; i++) cin >> qry[i].l >> qry[i].r, qry[i].id = i;

    mo();
    for(int i=1; i<=q; i++) cout << ans[i] << ' ';

    return 0;
}
