
#include<bits/stdc++.h>
using namespace std;
const int P = 131;
#define int unsigned long long

stack<char> stk; stack<int> hah;
int n; string s; long long ans;
map <int, int>t;
void solve()
{
    stk.push(' ');
    hah.push(' ');
    t[' ']++;
    for(int i=0; i<n; i++)
    {
        if(stk.top() == s[i]) stk.pop(), hah.pop();
        else stk.push(s[i]), hah.push(hah.top()*P+s[i]);
        t[hah.top()]++;
    }
}
int cm2(int m) {return m*(m-1)/2;}
signed main()
{
    cin >> n >> s;
    solve();
    for(auto i=t.begin(); i!=t.end(); ++i)
        ans += cm2(i->second);
    cout << ans;
    return 0;
}
