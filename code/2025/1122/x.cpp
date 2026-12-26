#include<bits/stdc++.h>
using namespace std;

int a[(int)1e5+5];
int main()
{
	int T; cin >> T;
	while(T--)
	{
		int n; cin >> n;
		for(int i=1; i<=n; i++) cin >> a[i];
		sort(a+1, a+n+1);
		int l = unique(a+1, a+n+1) - a - 1;
		cout << max(a[l] - a[1], a[l - 1]) << endl;
	}
	return 0;
}