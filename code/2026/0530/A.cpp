#include <bits/stdc++.h>
using namespace std;

struct Node { int x, y, r; };
vector<Node> a;
int main()
{
    int n; cin >> n;
    for(int i = 1; i <= n; i++)
    {
        int x, y, r; cin >> x >> y >> r;
        a.push_back({x, y, r});
    }
    int q; cin >> q;
    while(q--)
    {
        int i, j; cin >> i >> j;
        for(auto [x, y, r] : a)
        {
            if((a[i].x - x) * (a[i].x - x) + (a[i].y - y) * (a[i].y - y) <= r * r &&
               (a[j].x - x) * (a[j].x - x) + (a[j].y - y) * (a[j].y - y) <= r * r)
            {
                cout << "Yes\n";
                break;
            }
        }
        cout << "No\n";
    }
}