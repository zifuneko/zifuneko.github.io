#include<bits/stdc++.h>
#define int long long
using namespace std;

int k; string s;
signed main()
{
	int T; cin >> T;
	while(T--)
	{
		cin >> k >> s;
		stack<int> st;
		int ans = 0;
		for(auto t : s)
		{
			if(!st.empty() && st.top() >= t - '0')
				ans += st.top() * 10 + t - '0', st.pop();
			else st.push(t - '0');
		}
		cout << ans << endl;
	}
	return 0;
}
