
#include<bits/stdc++.h>
#define int long long
using namespace std;

int s[1005][1005], ss[1005];
int __lcm(int a, int b) {return a*b / __gcd(a, b);}
signed main()
{
    freopen("pair.in", "r", stdin);
    freopen("pair.out", "w", stdout);
    int l, r;
    cin >> l >> r;

    for(int i=1; i<=1000; i++)
        for(int j=1; j<=1000; j++) {
            if(__gcd(i, j) == 1) s[i][j]++;
            s[i][j] += s[i][j-1];}

    for(int m=1; m<=1000; m++)
        for(int a=1; a<=m; a++)
            ss[m] += s[a][m/a];

    int ans=0;
    for(int m=1; m<=r/l; m++)
    {
        long long sl = r/m-r/(m+1);
        if(m == r/l) sl -= l-(r/(m+1)+1);
        ans += sl*ss[m];
    }
//    for(int g=l; g<=r; g++) ans += ss[r/g];
    cout << ans;
    return 0;
}
