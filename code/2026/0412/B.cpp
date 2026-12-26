#include<bits/stdc++.h>
#define int long long
using namespace std;

int cnt[15][15];
signed main()
{
	int T; cin >> T;
	while(T--)
	{
		int n, ans = 0; cin >> n;
		string s, t;
		cin >> s >> t;
		for(int i = 0; i < n; i++)
			cnt[s[i] - '0'][t[i] - '0']++;
		vector<int> A = {0, 1, 2, 3, 4, 5, 6, 7, 8, 9};
		do {
			int sum = 0;
			for(int i = 0; i <= 9; i++)
				sum += cnt[i][A[i]];
			ans = max(ans, sum);
		} while(next_permutation(A.begin(), A.end()));
		cout << ans << endl;
		memset(cnt, 0, sizeof(cnt));
	}
	return 0;
}
