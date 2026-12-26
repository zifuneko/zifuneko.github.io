#include<bits/stdc++.h>
using namespace std;
const int MAX = 3e5+5;

// fa父节点 high距离根的距离 cnt树中节点的总个数
int fa[MAX], high[MAX], cnt[MAX];
int find(int x)
{
    if(fa[x] == x) return x;
    int k = fa[x];
    fa[x] = find(fa[x]);
    high[x] += high[k];
    cnt[x] = cnt[fa[x]];
    return fa[x];
}
void merge(int a, int b)
{
    int da=find(a), db=find(b);
    fa[da] = db;
    high[da] += cnt[db];
    cnt[da] += cnt[db];
    cnt[db] = cnt[da];
}
void init() {for(int i=1; i<=30000; i++) fa[i] = i, high[i] = 0, cnt[i] = 1;}

void solve()
{
    char c; int i, j;
    cin >> c >> i >> j;
    if(c == 'M') merge(i, j);
    else
    {
        if(find(i) == find(j)) cout << abs(high[i] - high[j])-1 << endl;
        else cout << -1 << endl;
    }
}

int main()
{
    int T;
    cin >> T;
    init();
    while(T--) solve();

    return 0;
}
