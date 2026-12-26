
#include<bits/stdc++.h>
using namespace std;

void solve()
{
    string s;
    cin >> s;

    int ans = 0;
    if(s[1] < s[0] && s[1] < s[2]) ans = 1;
    else if(s[1] > s[0] && s[1] > s[2]) ans = 2;
    else {cout << "B" << endl; return;}
    for(int i=3; i<s.size(); i+=2)
    {
        if(i == s.size()-1)
        {
            if(ans == 1)
            {
                if(s[i] < s[i-1]) continue;
                else {cout << "B" << endl; return;}
            }
            else if(ans == 2)
            {
                if(s[i] > s[i-1]) continue;
                else {cout << "B" << endl; return;}
            }
        }
        else
        {
            if(ans == 1)
            {
                if(s[i] < s[i-1] && s[i] < s[i+1]) continue;
                else {cout << "B" << endl; return;}
            }
            else if(ans == 2)
            {
                if(s[i] > s[i-1] && s[i] > s[i+1]) continue;
                else {cout << "B" << endl; return;}
            }
        }
    }

    if(ans == 1) cout << "W" << endl;
    else cout << "M" << endl;
    return;
}

int main()
{
    freopen("wmb.in", "r", stdin);
    freopen("wmb.out", "w", stdout);
    int t;
    cin >> t;
    while(t--) solve();
    return 0;
}
