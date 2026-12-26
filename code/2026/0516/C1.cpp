
#include <bits/stdc++.h>
using namespace std;

long long a, n, d1, d2, minid, minnum, lena;
void dfs(long long b, int dep)
{
    if(llabs(a - b) < minnum)
    {
        if(b != 0 || d1 == 0)
            minnum = llabs(a - b),
            minid = b;
    }

    if(b < 0 || b > a || dep >= lena + 1) return;
    if(dep == 0) {
        if(d1 != 0) dfs(d1, dep + 1);
        if(d2 != 0) dfs(d2, dep + 1);
    } else {
        if (b <= (LLONG_MAX - d1) / 10) dfs(b * 10 + d1, dep + 1);
        if (b <= (LLONG_MAX - d2) / 10) dfs(b * 10 + d2, dep + 1);
    }
}

int main()
{
    int T; scanf("%d", &T);
    while(T--)
    {
        scanf("%lld%lld%lld%lld", &a, &n, &d1, &d2);
        minid = 0, minnum = LLONG_MAX, lena = to_string(a).size();
        dfs(0, 0);
        printf("%lld\n", minnum);
    }

    return 0;
}