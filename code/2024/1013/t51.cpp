
#include<bits/stdc++.h>
using namespace std;
const int MAX = 1e5+5;

int fa[MAX], s[MAX];
struct Node{int x, y, w;} a[MAX];
bool cmp(Node a, Node b) {return a.w > b.w;};
int find(int x) {if(fa[x] == x) return x; return fa[x] = find(fa[x]);}
int merge(int a, int b) {int fda=find(a), fdb=find(b); fa[fda] = fa[fdb]; int times=s[fdb]*s[fda]; s[fdb] += s[fda]; return times;}
void init(int n) {for(int i=0;i<=n;i++) fa[i] = i, s[i]=1;}

int main()
{
    int n;
    cin >> n;
    init(n);
    for(int i=1; i<=n-1; i++) cin >> a[i].x >> a[i].y >> a[i].w;
    sort(a+1, a+n, cmp);

    int ans=0;
    for(int i=1; i<=n-1; i++)
        ans += a[i].w * merge(a[i].x, a[i].y);
    cout << ans;
    return 0;
}
