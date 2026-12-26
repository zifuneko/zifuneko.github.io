
#include<bits/stdc++.h>
using namespace std;

const int MAX = 1e5+5;
int f[MAX];
struct Node{int num, id;} a[MAX], b[MAX];
bool cmp(Node a, Node b) {return a.num < b.num;}

int aa[MAX], bb[MAX];
long long ans=0;
void gb(int l, int r)
{

    if(l >= r) return;
    int mid = (l+r)/2;
    gb(l, mid);
    gb(mid+1, r);

    int z=l, y=mid+1;
    // z代表左半部分开始位置
    for(int i=l; i<=r; i++)
    {
        //选出合适的数组放在b[i]里
        if(y>r || z<=mid && aa[z] <= aa[y])
        {
            bb[i] = aa[z];
            z++;
        }
        else
        {
            ans += mid-z+1;
            ans %= (int)1e8-3;
            bb[i] = aa[y];
            y++;
        }
    }
    for(int i=l; i<=r; i++) aa[i] = bb[i];
}

int main()
{
    int n;
    cin >> n;
    for(int i=1; i<=n; i++) cin >> a[i].num, a[i].id = i;
    for(int i=1; i<=n; i++) cin >> b[i].num, b[i].id = i;
    sort(a+1, a+n+1, cmp);
    sort(b+1, b+n+1, cmp);
    for(int i=1; i<=n; i++) f[a[i].id] = b[i].id;
    for(int i=1; i<=n; i++) aa[i] = f[i];
    gb(1, n);
    cout << ans;
    return 0;
}
