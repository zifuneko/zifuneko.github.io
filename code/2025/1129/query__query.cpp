#include<bits/stdc++.h>
using namespace std;
int n,q;
int a[10010];
int main()
{
    freopen("query.in","r",stdin);
    freopen("query.out","w",stdout);
    cin>>n;
    for(int i=1;i<=n;i++)
    {
        cin>>a[i];
    }
    cin>>q;
    int m,b;
    for(int i=1;i<=q;i++)
    {

        cin>>m>>b;

    }
    for(int i=1;i<=q;i++)
    {

        cout<<(m+b)*3<<endl;
    }
    return 0;
}
