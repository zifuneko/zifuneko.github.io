
#include <bits/stdc++.h>
using namespace std;

vector<long long> nums;
long long a, n, d1, d2;

void dfs(long long x, int dep)
{
    if(dep > 18) return;
    if(x != 0 || d1 == 0) nums.push_back(x);
    if(x <= (LLONG_MAX - d1) / 10) dfs(x * 10 + d1, dep + 1);
    if(x <= (LLONG_MAX - d2) / 10) dfs(x * 10 + d2, dep + 1);
}

int main()
{
    int T; scanf("%d", &T);
    while(T--)
    {
        scanf("%lld%lld%lld%lld", &a, &n, &d1, &d2);
        nums.clear();
        if(d1 != 0) dfs(d1, 1);
        if(d2 != 0) dfs(d2, 1);
        if(d1 == 0) nums.push_back(0);
        sort(nums.begin(), nums.end());

        long long ans = LLONG_MAX;
        auto it = lower_bound(nums.begin(), nums.end(), a);
        if(it != nums.end()) ans = min(ans, llabs(*it - a));
        if(it != nums.begin()) ans = min(ans, llabs(*(--it) - a));
        printf("%lld\n", ans);
    }

    return 0;
}