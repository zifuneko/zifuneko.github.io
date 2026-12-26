
#include <bits/stdc++.h>
using namespace std;
#define int long long

vector<int> p(11, 0);
bool judge(int a, int b) {
    int x = b, len = 0; while(x) len++, x /= 10;
    a = a * p[len] + b;
    int y = a, c = 0;
    while(y) c = c * 10 + y % 10, y /= 10;
    if(a == c) return 1;
    return 0;
}

signed main()
{
    ios::sync_with_stdio(false);
    int T, c; cin >> T >> c;
    
    p[0] = 1; for(int i = 1; i <= 10; i++) p[i] = p[i - 1] * 10;
    for(int i = 0; i <= 8; i++)
        for(int v = )
    return 0;
}
