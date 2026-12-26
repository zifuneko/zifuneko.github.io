#include<bits/stdc++.h>
using namespace std;

string s[105];
signed main()
{
    int n, ans=0; cin >> n;
    for(int i=0; i<n; i++) cin >> s[i];
    for(int i=0; i<n; i++)
        for(int j=0; j<s[i].size(); j++)
        {
            int qflag = 0, bflag = 0;
            for(int k=0; k<n; k++)
            {
                if(i == k) continue;
                if(j > s[k].size()-1) continue;
                int flag = 0;
                for(int l=0; l<=j; l++)
                    if(s[i][l] != s[k][l]) {flag = 1; break;}
                if(flag != 1) {qflag = 1; break;}
            }
            // if(j == 0) continue;
            for(int k=0; k<n; k++)
            {
                if(i == k) continue;
                if(s[k].size() < s[i].size() - j - 1) continue;
                int flag = 0, sl = s[i].size() - j - 1;
                for(int l = s[i].size()-sl, r = s[k].size()-sl; l < s[i].size(); l++, r++)
                    if(s[i][l] != s[k][r]) {flag = 1; break;}
                if(flag != 1) {bflag = 1; break;}
            }
            if(qflag == 1 && bflag == 1) {ans ++; break;}
        }
    cout << ans;
    return 0;
}