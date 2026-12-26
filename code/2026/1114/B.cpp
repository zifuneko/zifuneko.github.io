#include<bits/stdc++.h>
using namespace std;
#define int long long

int K, A[15];
signed main() {
    cin.tie(nullptr)->ios::sync_with_stdio(false);
    cin >> K;
    for(int i = 1; i <= K; i++) cin >> A[i];
    if(*max_element(A + 1, A + K + 1) != 9) cout << -1;
    else cout << *min_element(A + 1, A + K + 1);
    return 0;
}