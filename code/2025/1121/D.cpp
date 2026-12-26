#include<bits/stdc++.h>
using namespace std;

signed main()
{
    int n, m; cin >> n >> m;
    for(int i=1; i<=n; i++)
    {
        if(i == 1)
            for(int j=1; j<=m; j++)
                if(j % 4 == 2) cout << '.';
                else cout << 'x';
        else if(i == n)
            for(int j=1; j<=m; j++)
                if(j % 4 == 0) cout << '.';
                else cout << 'x';
        else
            for(int j=1; j<=m; j++)
                if(j % 2 == 0) cout << '.';
                else cout << 'x';
        cout << endl;
    }
    return 0;
}