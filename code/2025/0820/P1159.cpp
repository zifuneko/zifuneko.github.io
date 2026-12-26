
#include<bits/stdc++.h>
using namespace std;

int main()
{
    int len1=0, len2=0, len3=0;
    string up[105], same[105], down[105], ans[305];

    int n;
    cin >> n;
    for(int i=1; i<=n; i++)
    {
        string flag, name;
        cin >> name >> flag;
        if(flag == "UP") up[++len1] = name;
        if(flag == "SAME") ans[i] = name;
        if(flag == "DOWN") down[++len3] = name;
    }

    int j=0; for(int i=1; i<=n; i++)
    {
        if(len3 <= j) break;
        if(ans[i].empty()) ans[i] = down[++j];
    }
    int k=0; for(int i=1; i<=n; i++)
    {
        if(len1 <= k) break;
        if(ans[i].empty()) ans[i] = up[++k];
    }
    for(int i=1; i<=n; i++) cout << ans[i] << endl;
    return 0;
}
