#include<bits/stdc++.h>
using namespace std;

int t[105];
int main()
{
	int n, m; cin >> n >> m;
	for(int i = 1; i <= n; i++)
		int f, cin >> f, t[f] ++;

	int ans1 = 1, ans2 = 1;
	for(int i = 1; i <= m; i++) {
		if(t[i] > 1) ans1 = 0;
		if(t[i] == 0) ans2 = 0;
	}
	cout << (ans1 ? "Yes" : "No") << endl << (ans2 ? "Yes" : "No");
	return 0;
}