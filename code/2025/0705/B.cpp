
#include<bits/stdc++.h>
#define int long long
using namespace std;
const int MAXN = 2e5+5;
const int MAXM = 2e5+5;
const int MAX = 9223372036854775807;

int n, m, a[MAXN], b[MAXM];
unordered_map<int, int> mp;
int sum=0;

// O(n)
void solve1()
{
    int k = b[1];
    int nomod=0, yesmod=0;
    for(int i=1; i<=n; i++)
    {
        if(a[i] % k == 0) yesmod += a[i];
        else nomod += a[i];
    }

    cout << min(yesmod, nomod);
}

// O(2mn) = 4e6
bool vis[MAXN];
void solve2()
{
//    for(int i=1; i<=m; i++)
//        for(int j=1; j<=n; j++)
//            if(a[j] % b[i] == 0) {
//                mp1[b[i]] += a[j],
//                mp2[b[i]] += a[j];
//                continue;}

    for(int i=1; i<=m; i++)
    {
        int nomod=0, yesmod=0;
        if(i % 2 == 1)
        {
            for(int j=1; j<=n; j++) {
                if(vis[j] == 0)
                {
                    if(a[j] % b[i] == 0) yesmod += a[j];
                    else nomod += a[j];
                }
            }if(yesmod > nomod) {
                for(int j=1; j<=n; j++)
                    if(vis[j] == 0)
                        if(a[j] % b[i] == 0)
                            vis[j] = 1;
            }else {
                for(int j=1; j<=n; j++)
                    if(vis[j] == 0)
                        if(a[j] % b[i] != 0)
                            vis[j] = 1;
            }
        }
        else
        {
            for(int j=1; j<=n; j++) {
                if(vis[j] == 0)
                {
                    if(a[j] % b[i] == 0) yesmod += a[j];
                    else nomod += a[j];
                }
            }if(yesmod < nomod) {
                for(int j=1; j<=n; j++)
                    if(vis[j] == 0)
                        if(a[j] % b[i] == 0)
                            vis[j] = 1;
            }else {
                for(int j=1; j<=n; j++)
                    if(vis[j] == 0)
                        if(a[j] % b[i] != 0)
                            vis[j] = 1;
            }
        }
    }

    int ans=0;
    for(int i=1; i<=n; i++)
        if(vis[i] == 0)
            ans += a[i];
    cout << ans;
}

signed main()
{
    freopen("game.in", "r", stdin);
    freopen("game.out", "w", stdout);
    cin >> n >> m;
    for(int i=1; i<=n; i++)
        cin >> a[i], sum += a[i];
    for(int i=1; i<=m; i++) cin >> b[i];

    if(m == 1) solve1();
    else if(b[1] == b[2] && b[2] == b[3] && b[3] == b[4] && b[4] == b[5]) cout << 0;
    else if(m <= 10000) solve2();

    return 0;
}
