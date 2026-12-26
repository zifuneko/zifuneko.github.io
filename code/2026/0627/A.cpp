
#include<bits/stdc++.h>
using namespace std;
#define int long long

signed main() {
    cin.tie(0)->ios::sync_with_stdio(false);
    string s; cin >> s;
    int e = 0, w = 0;
    for(auto c : s) 
        if(c == 'E') e++;
        else w++;
    if(e > w) cout << "East";
    else cout << "West";
    return 0;
}

