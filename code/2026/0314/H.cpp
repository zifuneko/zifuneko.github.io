
#include<bits/stdc++.h>
using namespace std;

const int MAX = 2e5+5;
int a[MAX], b[MAX], c[MAX];
int main()
{
	int T; cin >> T;
	while(T--)
	{
		int n, zx = INT_MAX, cx = INT_MAX, zxn = INT_MAX, cxn = INT_MAX; cin >> n;
		for(int i = 1; i <= n; i++) cin >> a[i];
		for(int i = 1; i <= n; i++) cin >> b[i];
		for(int i = 1; i <= n; i++) cin >> c[i];
			
		cout << ans << endl;
	}
}