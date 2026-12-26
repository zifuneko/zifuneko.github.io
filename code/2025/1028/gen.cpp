#include <bits/stdc++.h>
using namespace std;
int main()
{
    mt19937 rnd(time(0));
    int n = 10;
    int q = 10;
    cout<<n<<' '<<q<<'\n';
    for(int i=1;i<=n;i++) cout<<rnd()%20+1<<' ';
    cout<<'\n';
    while(q--)
    {
        int l = rnd()%n+1;
        int r = rnd()%n+1;
        if(l>r) swap(l, r);
        cout<<l<<' '<<r<<'\n';
    }
}

