
#include <bits/stdc++.h>
using namespace std;

const int MAX = 1e5+5;
auto& operator<<(ostream& os, __int128 x)
{
    string s;
    while(x != 0) {s.push_back('0' + (x%10)); x/=10;}
    reverse(s.begin(), s.end());
    return os << s;
}
__int128 gcd(__int128 x, __int128 y) {return y == 0 ? x : gcd(y, x%y);}

struct fraction
{
    __int128 x, y;
    auto operator+(const fraction& oth) const
    {
        fraction res = {x*oth.y + y*oth.x, y*oth.y};
        auto g = gcd(res.x, res.y);
        res.x /= g; res.y /= g;
        return res;
    }
    auto operator/(__int128 z) const
    {
        fraction res = {x, y*z};
        auto g = gcd(res.x, res.y);
        res.x /= g; res.y /= g;
        return res;
    }
};

int d[MAX];
vector<int> g[MAX];
fraction a[MAX];
int main()
{
    int n, m;
    cin >> n >> m;
    for(int i=1; i<=n; i++)
    {
        int k; cin >> k;
        for(int j=0; j<k; j++)
            {int v; cin >> v; g[i].push_back(v); d[v]++;}
    }
    queue<int> q;
    for(int i=1; i<=m; i++) a[i] = {1, 1}, q.push(i);
    for(int i=m+1; i<=n; i++) a[i] = {0, 1};    vector<int> ans;
    while(!q.empty())
    {
        int u = q.front();
        q.pop();
        if(g[u].empty()) ans.push_back(u);
        for(auto v : g[u])
        {
            d[v]--;
            a[v] = a[v] + a[u]/g[u].size();
            if(d[v] == 0) q.push(v);
        }
    }
    sort(ans.begin(), ans.end());
    for(auto u : ans) cout << a[u].x << ' '<< a[u].y << endl;

    return 0;
}
