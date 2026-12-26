#include<bits/stdc++.h>
using namespace std;
#define int long long

struct qwq{int lx, ly, rx, ry, len;}; // 左下角坐标
vector<qwq> e;
vector<int> f(100);

signed main()
{
    // freopen("pwp.in", "r", stdin);
    f[1] = 1; f[2] = 1;
    for(int i=3; i<=91; i++)
        f[i] = f[i-1] + f[i-2];

    e.push_back({-1, 0, 0, 1, 1}); 
    e.push_back({-1, -1, 0, 0, 1});  

    for(int i=3; i<=91; i++)
    {
        int d = (i-2) % 4;
        int bx = 0, by = 0;
        int px = e[i-1-1].lx;
        int py = e[i-1-1].ly;
        if(d == 0) bx = px, by = py - f[i];
        if(d == 1) bx = px + f[i-1], by = py;
        if(d == 2) bx = px - (f[i] - f[i-1]), by = py + f[i-1];
        if(d == 3) bx = px - f[i], by = py - (f[i] - f[i-1]);
        e.push_back({bx, by, bx+f[i], by+f[i], f[i]});
    }

    int T; cin >> T;
    while(T--)
    {
        int a, b; cin >> a >> b;
        for(auto t : e)
            if(a >= t.lx && b >= t.ly && a <= t.lx+t.len && b <= t.ly+t.len) 
            {
            	cout << t.len << endl; 
            	break;
           	}
    }
    
    return 0;
}