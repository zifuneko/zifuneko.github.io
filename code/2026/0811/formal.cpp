#include<bits/stdc++.h>
using namespace std;

int Omega(int n) {
    int ans = 0;
    for(int i = 2; i * i <= n; i++)
        while(n % i == 0) ans++, n /= i;
    if(n > 1) ans++;
    return ans;
} 

int main() {
    int T; cin >> T;
    while(T--) {
        int a, b; cin >> a >> b;
        cout << ((Omega(a) ^ Omega(b)) == 0 ? "No" : "Yes") << endl;
    }
    return 0;
}