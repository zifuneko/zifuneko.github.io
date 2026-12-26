#include <bits/stdc++.h>
using namespace std;

const int MAX = 6005;
const int INF = 1e9;

int mnpos[MAX][MAX];
int mxpos[MAX][MAX];

int main()
{
    ios::sync_with_stdio(false);
    cin.tie(nullptr);

    int T;
    cin >> T;

    while(T--)
    {
        int n;
        cin >> n;

        vector<int> a(n + 1);

        for(int i = 1; i <= n; i++)
            cin >> a[i];

        for(int len = 1; len <= n; len++)
            for(int mn = 1; mn <= n; mn++)
            {
                mnpos[len][mn] = INF;
                mxpos[len][mn] = -INF;
            }

        for(int l = 1; l <= n; l++)
        {
            vector<int> vis(n + 1, 0);

            int mn = n + 1;
            int mx = 0;

            for(int r = l; r <= n; r++)
            {
                if(vis[a[r]]) break;

                vis[a[r]] = 1;

                mn = min(mn, a[r]);
                mx = max(mx, a[r]);

                int len = r - l + 1;

                if(mx - mn + 1 == len)
                {
                    mnpos[len][mn] =
                        min(mnpos[len][mn], l);

                    mxpos[len][mn] =
                        max(mxpos[len][mn], l);
                }
            }
        }

        int ans = 0;

        for(int len = n / 2; len >= 1; len--)
        {
            bool ok = false;

            for(int mn = 1;
                mn + 2 * len - 1 <= n;
                mn++)
            {
                if(mxpos[len][mn] == -INF) continue;
                if(mxpos[len][mn + len] == -INF) continue;

                if(mxpos[len][mn]
                    - mnpos[len][mn + len] >= len)
                {
                    ok = true;
                    break;
                }

                if(mxpos[len][mn + len]
                    - mnpos[len][mn] >= len)
                {
                    ok = true;
                    break;
                }
            }

            if(ok)
            {
                ans = len;
                break;
            }
        }

        cout << ans << '\n';
    }

    return 0;
}