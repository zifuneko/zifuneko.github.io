#include <bits/stdc++.h>
using namespace std;
struct cd
{
    int x;
    int y;
    int k=0;
}a[100001];
int main()
{
    freopen("candy.in","r",stdin);
    freopen("candy.out","w",stdout);
    int n,m,s=0;
    cin>>n>>m;
    for(int i=1;i<=n;i++)
    {
        cin>>a[i].x>>a[i].y;
    }
    for(int i=1;m>=0;i++)
    {
        if(a[n].k==0)
        {
            m-=a[n].x;
            if(m==0)
            {
                s=i;
                break;
            }
            else if(m<0)
            {
                s=i-1;
                break;
            }
            a[n].k=1;
        }
        else if(a[n].k==1)
        {
            m-=a[n].y;
            if(m==0)
            {
                s=i;
                break;
            }
            else if(m<0)
            {
                s=i-1;
                break;
            }
            a[n].k=0;
        }
    }
    cout<<s;
    return 0;
}
