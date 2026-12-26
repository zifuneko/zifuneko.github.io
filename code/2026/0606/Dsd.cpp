#include <bits/stdc++.h>
using namespace std;
#define int long long

signed main()
{
    ios::sync_with_stdio(false);
    cin.tie(nullptr);

    int H, W, K;
    cin >> H >> W >> K;

    vector<string> S(H);

    for(int i = 0; i < H; i++)
        cin >> S[i];

    vector<vector<int>> a(H + 1, vector<int>(W + 1));

    for(int i = 1; i <= H; i++)
        for(int j = 1; j <= W; j++)
            a[i][j] = S[i - 1][j - 1] - '0';

    long long ans = 0;

    for(int top = 1; top <= H; top++)
    {
        vector<int> col(W + 1, 0);

        for(int bottom = top; bottom <= H; bottom++)
        {
            for(int j = 1; j <= W; j++)
                col[j] += a[bottom][j];

            unordered_map<long long,long long> cnt;
            cnt.reserve(W * 2);

            cnt[0] = 1;

            long long pre = 0;

            for(int j = 1; j <= W; j++)
            {
                pre += col[j];

                auto it = cnt.find(pre - K);
                if(it != cnt.end())
                    ans += it->second;

                cnt[pre]++;
            }
        }
    }

    cout << ans << '\n';
    return 0;
}