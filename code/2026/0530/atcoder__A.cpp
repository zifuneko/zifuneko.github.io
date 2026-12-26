
#include <bits/stdc++.h>
using namespace std;

int main()
{
    int N, M, ans = 0; 
    cin >> N >> M;
    while(M) M = N % M, ans++;
    cout << ans << endl;
    return 0;
}