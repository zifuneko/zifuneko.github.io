
#include<bits/stdc++.h>
using namespace std;

int main() {
    int n, q;
    cin >> n >> q;
    string s; cin >> s;
    vector<string> states;
    states.push_back(s);
    for(int i = 1; i <= q; i++) {
        string opt; cin >> opt;
        if(opt == "toggle") {
            int x; cin >> x;
            string tmp = states.back();
            tmp[x - 1] = (tmp[x - 1] == '1' ? '0' : '1');
            states.push_back(tmp);
        } else {
            int a, b; cin >> a >> b;
            int ans = 0;
            for(string v : states) {
                int flag = 0, book = 0;
                for(int i = a - 1; i < b - 1; i++) {
                    if(v[i] == '0') {flag = 1; break;}
                }
                if(flag == 0) ans++;
            }
            cout << ans << endl;
            states.push_back(states.back());
        }
    }
    return 0;
}