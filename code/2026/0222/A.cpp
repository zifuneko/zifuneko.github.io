#include<bits/stdc++.h>
using namespace std;

int main()
{
	int T; cin >> T;
	while(T--)
	{
		long long n, k, ans = 1, flag = 0;
		cin >> n >> k;
		for(long long i = 1; i <= n; i++)
		{
			int a; cin >> a;
			if(k % a == 0)
			{
				ans = lcm(ans, a);
				if(ans == k) { flag = 1; }
			}
		}
		if(!flag) cout << "No" << endl;
		else cout << "Yes" << endl;
	}
	return 0;
}