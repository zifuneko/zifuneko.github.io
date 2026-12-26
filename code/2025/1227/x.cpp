#include<bits/stdc++.h>
using namespace std;
#define int long long
const int MOD = 1e10;
int n, ka, kb;
struct pwp { int a, b; } dc[(int)1e3+5];

void out(__int128 x)
{
	string s;
	while(x) { s = (char)((x % 10) + '0') + s, x /= 10; }
	cout << s;
}

signed main()
{
	cin >> n >> ka >> kb; 
	for(int i=1; i<=n; i++) cin >> dc[i].a >> dc[i].b;
	sort(dc, dc+n+1, [](pwp x, pwp y) {return x.a * x.b < y.a * y.b;});
	__int128 ans = 0, hand = ka;
	for(int i=1; i<=n; i++) ans = max(ans, hand / dc[i].b), hand = hand * dc[i].a % MOD;
	out(ans);
	return 0;
}