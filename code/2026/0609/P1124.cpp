#include<bits/stdc++.h>
using namespace std;

const int MAX = 1e4 + 5;
int n, kind[30], t[MAX], p, to[30];
string s;
vector<int> btb[30];

signed main()
{
    cin >> n >> s >> p;
    for(auto v : s) kind[v - 'a' + 1]++;
    for(int i = 1, tsiz = 0; i <= 26; i++)
        for(int j = 1; j <= kind[i]; j++)
            t[tsiz++] = i;
    for(int i = 0; i < s.size(); i++) {
        if(i == p - 1) continue;
        btb[s[i] - 'a' + 1].push_back(t[i]);
    }
    string ans;
    ans += s[p - 1];
    ans += (char)(t[p - 1] + 'a' - 1);
    int now = t[p - 1];
    for(int i = 0; i < s.size() - 2; i++)
        now = btb[now][to[now]++],
        ans += (char)(now + 'a' - 1);
        
    cout << ans;
    return 0;
}