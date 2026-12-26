#include<bits/stdc++.h>
using namespace std;

stack<char> stk;
int ans=0;
string a;
bool solve(int l, int r)
{
    while(!stk.empty()) stk.pop();
    stk.push(a[l]);
    for(int i=l+1; i<=r; i++)
    {
        if(!stk.empty())
        {
            if(stk.top() == a[i]) stk.pop();
            else stk.push(a[i]);
        }
        else
        {
            ans ++;
            stk.push(a[i]);
        }
    }
    if(stk.empty()) return 1;
    else return 0;
}

int main()
{
    int n;
    cin >> n >> a;
    for(int i=0; i<n; i++)
        ans += solve(i, n);
    cout << ans;
    return 0;
}
