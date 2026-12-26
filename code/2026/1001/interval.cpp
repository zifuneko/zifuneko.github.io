
#include<bits/stdc++.h>
using namespace std;
#define int long long
ifstream fin("interval.in");
ofstream fout("interval.out");
const int N = 2e5 + 5;
int a[N];
signed main() {
    int n, not0 = 0, sum = 0; fin >> n;
    for(int i = 1; i <= n; i++) {
        fin >> a[i];
        if(a[i]) not0++; 
        sum += a[i];
    }
    fout << min(not0, sum - n + 1);
    return 0;
}