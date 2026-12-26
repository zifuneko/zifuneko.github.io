#include<bits/stdc++.h>
using namespace std;

const int MAX = 2e6+5;
const int LOGMAX = 25;
int st[MAX][LOGMAX];

int main()
{
    int n, m;
    scanf("%d%d", &n, &m);
    for(int i=1; i<=n; i++) scanf("%d", &st[i][0]);
    for(int j=1; (1<<j) <=n; j++)
        for(int i=1; i+(1<<j)-1 <= n; i++)
            st[i][j] = min(st[i][j-1], st[i+(1<<(j-1))][j-1]);

    for(int i=1; i<=n; i++)
    {
        if(i == 1) {cout << 0 << endl; continue;}
        int l, r;
        if(i <= m) l = 1, r = i-1;
        else l = i - m, r = i-1;
        int s = log2(r - l + 1);
        printf("%d\n", min(st[l][s], st[r-(1<<s)+1][s]));
    }
    return 0;
}
