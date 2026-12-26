
#include<bits/stdc++.h>
using namespace std;

struct Node{int a1, a2, flag;} a[405];
int main()
{
    int n; cin >> n;
    int bx, by;
    for(int i=1; i<=n; i++)
    {
        int x, y; cin >> x >> y;
        if(i == 1) {bx = x, by = y; continue;}
        if(by == y)
        {
            for(int j=min(x, bx); j<=max(x, bx); j++)
            {
                if(a[j+200].flag == 0) a[j+200].a1 = y, a[j+200].flag = 1;
                else a[j+200].a2 = y;
            }
        }
        bx = x, by = y;
    }

    long long ans=0;
    for(int i=200; i<=205; i++) cout << a[i].a1 << ' ' << a[i].a2 << endl;
//    for(int i=0; i<=400; i++) ans += abs(a[i].a1 - a[i].a2);
//    cout << ans;

    return 0;
}
