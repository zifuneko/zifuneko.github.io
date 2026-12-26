#include<bits/stdc++.h>
using namespace std;

int main()
{
	int n, m; cin >> n >> m;
	vector<long long> a(n), b(m);
	for(int i=0; i<n; i++) cin >> a[i];
	for(int i=0; i<m; i++) cin >> b[i];
	sort(a.begin(), a.end());
	sort(b.begin(), b.end());

	long long ans = a[0] * (m-1) + b[0] * (n-1);
    int p = 1, q = 1, r = n-1, c = m-1;
    while(p < n && q < m)
        if(a[p] <= b[q]) {ans += a[p]*c; r--; p++;}
        else {ans += b[q]*r; c--; q++;}
  	cout << ans;
	return 0;
}