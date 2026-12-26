
#include<bits/stdc++.h>
using namespace std;

int main()
{
    int T; cin >> T;
    while(T--)
    {
        int n; cin >> n;
        string s; cin >> s;
        int t=0, flag=0;
        for(int i=0; i<n; i++)
        {
            if(s[i] == '(') t++;
            if(s[i] == ')') t--;
            if(t < 0)
            {
                // if(i == n-1) {flag=1; break;}
                if(s[i+1] == ')') {flag=1; break;}
                if(s[i+1] == '(') {t=0; i++;}
            }
        }
        if(t != 0) flag = 1;
        if(flag == 0) cout << "Yes" << endl;
        else cout << "No" << endl;
    }
    return 0;
}