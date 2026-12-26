#include<bits/stdc++.h>
#define int long long
using namespace std;

vector<int> mul(const vector<int>& a, const vector<int>& b)
{
	vector<int> c(a.size() + b.size());
	for(int i = 0; i < a.size(); i++)
		for(int j = 0; j < b.size(); j++)
			c[i + j] += a[i] * b[j];

	for(int i = 0; i + 1 < c.size(); i++)
		c[i + 1] += c[i] / 10, c[i] %= 10;

	while(c.size() > 1 && c.back() == 0) c.pop_back();
	return c;
}

bool cmp(const vector<int>& a, const vector<int>& b)
{
	if(a.size() != b.size()) return a.size() > b.size();
	for(int i = a.size() - 1; i >= 0; i--)
		if(a[i] != b[i]) return a[i] > b[i];
	return false;
}

vector<int> getnum(const string& s, int l, int r)
{
	vector<int> a;
	for(int i = r; i >= l; i--) a.push_back(s[i] - '0');
	return a;
}

void print(const vector<int>& a)
{
	for(int i = a.size() - 1; i >= 0; i--) putchar(a[i] + '0');
}

signed main()
{
	signed n, k;
	cin >> n >> k;
	string s; cin >> s;

	vector<int> dp[50][15];

	vector<int> x;
	for(signed i = 0; i < n; i++)
	{
		x.insert(x.begin(), s[i] - '0'); // *=10 + digit
		dp[i][0] = x;
	}

	for(signed i = 0; i < n; i++)
		for(signed j = 1; j <= k; j++)
		{
			if(j >= i + 1) continue;
			for(signed l = i; l >= j; l--)
			{
				vector<int> num = getnum(s, l, i);
				vector<int> tmp = mul(dp[l - 1][j - 1], num);
				if(dp[i][j].empty() || cmp(tmp, dp[i][j]))
					dp[i][j] = tmp;
			}
		}

	print(dp[n - 1][k]);

	return 0;
}