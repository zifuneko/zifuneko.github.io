
#include<bits/stdc++.h>
using namespace std;

int t[(int)1e5+5];
map<int, int, greater<int>> mp ;

int main()
{
    freopen("gold.in", "r", stdin);
    freopen("gold.out", "w", stdout);
    int n, m;
    cin >> n >> m;
    for(int i=0; i<m; i++)
    {
        int a;
        cin >> a;
        t[a] ++;
    }
    for(int i=1; i<=n; i++) mp[t[i]]++;

    int x;
    cin >> x;
    int j=1, top=0;
    for(auto i=mp.begin(); i!=mp.end(); ++i, ++j)
    {
//        cout << i->first << ' ' << i->second << endl;
        if(i->first == t[x])
        {
            cout << top+1 << ' ' << top + (i->second);
            break;
        }
        top += i->second;
    }
    return 0;
}
