
#include <bits/stdc++.h>
#define int long long
using namespace std;

const int MAX = 2e5 + 5;
int val[MAX], n;
int cal(int x)
{
    int ans = 0, n0 = 1, n1 = 0, w = 0;
    for(int i = 1; i <= n; ++i)
    {
        w += ((val[i] & x) > 0);
        if(w % 2 == 0) ans += n1, n0++;
        else ans += n0, n1++;
    }
    return ans * x;
}

int work()
{
    int ans = 0;
    for(int i = 0; i < 30; ++i) ans += cal(1 << i);
    return ans;
}

signed main() {
    cin >> n;
    for(int i = 1; i <= n; i++) cin >> val[i];

    cout << work() << endl;
    return 0;
}