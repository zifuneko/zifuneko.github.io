#include<bits/stdc++.h>
using namespace std;

const int MAX = 205;
int a[MAX];
int main()
{
	int T; cin >> T;
	while(T--)
	{
		int n; cin >> n;
		for(int i = 1; i <= n; i++) cin >> a[i];

		int ans = 0;
		for(int i = 1; i < n; i++)
			for(int j = i + 1; j <= n; j++) {
				int flag = 1;
				for(int k = 1; k <= n; k++)
					for(int x = 1; x <= n; x++)
						if(!(i != k && j != k && (a[k] ^ a[x] <= a[i] ^ a[x] || a[k] ^ a[x] >= a[j] ^ a[x])))
							{ flag = 0; break; }
				ans += flag;
			}
		cout << ans << endl;
		memset(a, 0, sizeof(a));
	}




	return 0;
}