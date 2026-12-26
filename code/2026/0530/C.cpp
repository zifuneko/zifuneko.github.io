
#include <bits/stdc++.h>
using namespace std;
#define int long long

const int MAX = 2e5 + 10;
int N, M, a[MAX], b[MAX];
signed main()
{
    cin >> N >> M;
    for(int i = 1; i <= N; i++) cin >> a[i];
    for(int i = 1; i <= M; i++) cin >> b[i];
    sort(a + 1, a + N + 1);
    sort(b + 1, b + M + 1);
    int ans = 0, i = 1, j = 1;
    while(i <= N && j <= M)
        if(b[j] <= 2 * a[i]) ans++, i++, j++;
        else i++;
    cout << ans << endl;
    return 0;
}