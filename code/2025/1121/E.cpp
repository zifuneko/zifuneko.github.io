#include<bits/stdc++.h>
using namespace std;

struct Node{int num, many;};
signed main()
{
    int n, bef=0; cin >> n;
    vector<Node> ve;
    ve.push_back({0, 0});
    for(int i=1; i<=n; i++)
    {
        int v, l;
        cin >> v >> l;
        ve.push_back({v, bef + l});
        bef = ve.back().many;
    }
    // for(auto t : ve) cout << t.num << ' ' << t.many << endl;
    int T; cin >> T;
    while(T--)
    {
        int x; cin >> x;
        for(int i=0; i<ve.size()-1; i++)
            if(ve[i].many < x && ve[i+1].many >= x)
                {cout << ve[i+1].num << endl; break;}
    }
    return 0;
}