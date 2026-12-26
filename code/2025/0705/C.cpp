
#include<bits/stdc++.h>
using namespace std;
const int MAX = 1e5+5;
int a[MAX], fa[MAX], cnt[MAX];

bool he(int n)
{
    if(n <= 3) return false;
    if(n % 2 == 0) return true;
    for(int i=3; i*i<=n; i++)
        if(n%i == 0) return true;
    return false;
}

int find(int x)
{
    if(fa[x] == x) return x;
    cnt[x] = cnt[fa[x]];
    return find(fa[x]);
}

void merge(int a, int b)
{
    int da=find(a), db=find(b);
    fa[da] = db;
    cnt[da] += cnt[db];
    cnt[db] = cnt[da];
}

void init(int n)
{
    for(int i=0;i<=n;i++)
        fa[i] = i;
}

void solve()
{
    int n;
    cin >> n;
    for(int i=1; i<=n; i++) cin >> a[i];

    init(n);
    for(int i=1; i<=n; i++)
        for(int j=i+1; j<=n; j++)
            if(he(__gcd(a[i], a[j])))
                merge(i, j);

    int maxn=0, num=0;
    for(int i=1; i<=n; i++)
        if(cnt[i] > maxn) maxn = cnt[i], num = i;
    int father = find(num);

    int mins=0, total=0;
    for(int i=1; i<=n; i++)
        if(find(i) == father)
            for(int j=1; j<=n; j++)
                if(fa[j] == i) total++, mins = max(total, mins);

    cout << maxn - total << endl;
    memset(a, 0, sizeof(a));
    memset(fa, 0, sizeof(fa));
    memset(cnt, 0, sizeof(cnt));
}

int main()
{
    freopen("game.in", "r", stdin);
//    freopen("game.out", "w", stdout);
    int T;
    cin >> T;
    while(T--) solve();

    return 0;
}
