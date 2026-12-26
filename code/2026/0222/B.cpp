
#include <bits/stdc++.h>
using namespace std;

int main()
{
	int T; cin >> T;
	while(T--)
	{
		int n, m;
		cin >> n >> m;
		vector<vector<int>> a(n + 5, vector<int>(m + 5));
		vector<vector<int>> b(n + 5, vector<int>(m + 5));		
		for(int i = 1; i <= n; i++)
			for(int j = 1; j <= m; j++)
				cin >> a[i][j];
		for(int i = 1; i <= n; i++)
			for(int j = 1; j <= m; j++)
				cin >> b[i][j];
		int flag = 0;
		for(int i = 1; i <= n; i++)
		{
			for(int j = 1; j <= m; j++)
				if((a[1][1] ^ a[i][1] ^ a[1][j] ^ a[i][j]) != (b[1][1] ^ b[i][1] ^ b[1][j] ^ b[i][j]))
					{ flag = 1; break; }
			if(flag) break;
		}
		if(flag) cout << "No" << endl;
		else cout << "Yes" << endl;
	}
	return 0;
}