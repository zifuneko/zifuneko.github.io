
#include<bits/stdc++.h>
using namespace std;

int a[(int)1e6+5];
int ef(int l, int r, int f)
{
    if(l == r) { if(a[l] == f) return l; return -1;}
    int mid = (l+r) / 2;
    if(a[mid] >= f) ef(l, mid, f);
    else if(a[mid] < f) ef(mid+1, r, f);
}

int main()
{
    int n, m;
    cin >> n >> m;
    for(int i=1; i<=n; i++)
        cin >> a[i];
    while(m--) {int f; cin >> f; cout << ef(1, n, f) << ' ';}
    return 0;
}
