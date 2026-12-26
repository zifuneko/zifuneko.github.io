
#include <bits/stdc++.h>
using namespace std;
#define int long long

const int MAX = 3e5 + 5;
struct Node { int x, y; } a[MAX];
bool cmp(Node i, Node j) {
    if(i.x != j.x) return i.x < j.x;
    else return i.y < j.y;
}
signed main()
{
    ios::sync_with_stdio(false);
    int N; cin >> N;
    for(int i = 1; i <= N; i++) cin >> a[i].x >> a[i].y;
    sort(a + 1, a + N + 1, cmp);
    // for(int i = 1; i <= N; i++) cout << a[i].x << ' ' << a[i].y << endl;
    int lowest = INT_MAX, ans = 0;
    for(int i = 1; i <= N; i++) 
        if(a[i].y < lowest) 
            lowest = a[i].y, ans++;
    cout << ans;
    return 0;
}
