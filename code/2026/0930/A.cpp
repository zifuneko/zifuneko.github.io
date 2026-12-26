#include<bits/stdc++.h>
using namespace std;

int main() {
    ios::sync_with_stdio(false);
    int T; cin >> T;
    while(T--) {
        int n; cin >> n;
        for(int i = 1; i <= n; i++) {
            for(int j = 1; j <= n; j++)
                if(i % j == 0) cout << j << ' ';
                else if(j % i == 0) cout << i << ' ';
                else cout << 1 << ' ';
            cout << '\n';
        }
    } 
}