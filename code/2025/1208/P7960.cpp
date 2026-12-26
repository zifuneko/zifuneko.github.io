#include<bits/stdc++.h>
using namespace std;

const int MAX = 1e7+1;
bool is[MAX + 5];
bool check(int n) { while(n) {if(n % 10 == 7) return 1; n /= 10;} return 0; }
void init()
{
    for(int i=1; i<=MAX; i++)
        if(!is[i] && check(i))
            for(int t=1; t*i <= MAX; t++)
                is[t*i] = 1;
}

signed main()
{
    init();
    int T; cin >> T;
    while(T--)
    {
        int n; cin >> n;
        if(is[n]) cout << -1 << endl;
        else
            for(int i=n+1; i<=MAX; i++)
                if(is[i] == 0) {cout << i << endl; break;} 
    }
    return 0;
}