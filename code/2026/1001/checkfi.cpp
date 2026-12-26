
#include<bits/stdc++.h>
using namespace std;
#define int long long
ifstream fin("check.in");
ofstream fout("check.out");

signed main() {
    int T; fin >> T;
    while(T--) {
        int n; fin >> n;
        vector<int> a(n);
        for(int i = 0; i < n; i++) fin >> a[i];
        int flag = 0;
        for(int i = 0; i < n - 1; i++) 
            if(min(a[i], a[i + 1]) >= 0 && max(a[i], a[i + 1]) > 0) {
                flag = 1; fout << "NO" << "\n"; break;
            }
        if(flag) continue;
        flag = 0;
        for(int i = 1; i < n - 1; i++) {
            if(a[i] > 0) continue;
            if(a[i - 1] < 0 || a[i + 1] < 0) continue;
            if(-a[i] < min(a[i - 1], a[i + 1])) {flag = 1; break;}
        }
        fout << (flag ? "NO" : "YES") << "\n";
    }
    return 0;
}