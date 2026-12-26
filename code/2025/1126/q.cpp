#include<bits/stdc++.h>
using namespace std;

int a[45], q[45], dp[45][45][45];

bool check(int a, int b, int c) {return (a + b < c && a + c < b && b + c < a) ? 1 : 0;}	
int S(int a, int b, int c)
{
	double p = (a + b + c) * 1.0 / 3;
	return (sqrt(p * (p - a) * (p - b) * (p - c)) * 100);
}
int main()
{
	int n; cin >> n;
	for(int i=1; i<=n; i++) cin >> a[i], q[i] = q[i-1] + a[i];
	// dp[i][j][k] 表示只使用前 i 块木板，分别断在 j 和 k 上的最大面积

	int ans = 0;
	for(int j=1; j<=n-2; j++)	
		for(int k=j+1; k<=n-1; k++)
			ans = max(ans, S(q[j] - q[0], q[k] - q[j], q[n] - q[k]));

	cout << ans << endl;

	return 0;
}