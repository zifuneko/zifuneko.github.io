
#include<bits/stdc++.h>
using namespace std;

map<string, bool> flag;
map<string, int> sum;
string s[(int)1e5+5];
int main()
{
    int n; cin >> n;
    for(int i=1; i<=n; i++)
    {
        string a; cin >> a;
        flag[a] = true;
    }

    int m, l=1; cin >> m;
    int ans1=0, ans2=0;
    for(int i=1; i<=m; i++)
    {
        cin >> s[i];
        if(flag[s[i]]) sum[s[i]]++;
        if(sum[s[i]] == 1) ans1++, ans2 = i-l+1;
        while(l <= i)
        {
            if(!flag[s[l]]) {l++; continue;}
            if(sum[s[l]] >= 2) {sum[s[l]]--, l++; continue;}
            break;
        }
    }
    cout << ans1 << endl << ans2;
    return 0;
}
