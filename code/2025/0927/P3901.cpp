
#include<bits/stdc++.h>
using namespace std;

const int MAX = 1e5+5;
int n, q, val[MAX], ans[MAX], t[MAX], res, len; // res 为当前区间信息，ans[] 为每一个问题的答案
struct Qry{int l, r, id;} qry[MAX]; // 询问
bool cmp(Qry a,Qry b)
{
    int ida = (a.l - 1) / len + 1; // 计算第一个区间的左边界块号
    int idb = (b.l - 1) / len + 1; // 计算第二个区间的左边界块号
    return ida < idb || (ida == idb && a.r < b.r);
}
void add(int pos)
{
    t[val[pos]] += 1;
    if(t[val[pos]] > 1) res += 1;
}// 加入对应元素并且重算区间信息。

void del(int pos)
{
    t[val[pos]] -= 1;
    if(t[val[pos]] >= 1) res -= 1;
}// 去除对应元素并且重算区间信息。

void mo()
{
    len = sqrt(n); // 计算块长
    sort(qry + 1, qry + q + 1, cmp);

    for(int i = 1, l = 1, r = 0; i <= q; ++i)
    {
        // 先扩后缩，保证中间区间合法
        while(l > qry[i].l) add(--l);
        while(r < qry[i].r) add(++r);
        while(r > qry[i].r) del(r--);
        while(l < qry[i].l) del(l++);

        ans[qry[i].id] = res;
    }
}

int main()
{
    cin >> n >> q;
    for(int i=1; i<=n; i++) cin >> val[i];
    for(int i=1; i<=q; i++) cin >> qry[i].l >> qry[i].r, qry[i].id = i;

    mo();
    for(int i=1; i<=q; i++)
    {
        if(ans[i]) cout << "No" << endl;
        else cout << "Yes" << endl;
    }

    return 0;
}
