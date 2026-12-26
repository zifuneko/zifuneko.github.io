
#include<bits/stdc++.h>
using namespace std;

int main()
{
    int n, m, ans=0;
    cin >> n >> m;
    string a, b;
    cin >> a >> b;

    if(n == m)
        for(int i=0; i<m; i++)
            if(a[i] == b[i]) ans++;

    if(m == 1)
    {
        int t[1000];
        for(int i=0; i<n; i++) t[a[i]]++;
        
        ans = min({t['R'], t['P'], t['S']});
        if(t['R'] == ans && b[0] != 'R') ans ++;
        else if(t['P'] == ans && b[0] != 'P') ans ++;
        else if(t['S'] == ans && b[0] != 'P') ans ++;
    }

    cout << ans << endl;
    return 0;
}