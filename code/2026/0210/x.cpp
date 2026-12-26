#include<bits/stdc++.h>
using namespace std;

const int MAX = 1.1e7 + 5;
int p = 1, maxr = 1, d[2 * MAX], ans = 0;
string s = " #", t;
int main()
{
	cin.tie(0)->sync_with_stdio(false);
	cin >> t;
	for(int i = 0; i < t.size(); i++) s += t[i], s += "#";
	for(int i = 1; i < s.size(); i++)
	{
		if(i < maxr) d[i] = min(d[2 * p - i], maxr - i);
		else d[i] = 1;
		while(i - d[i] >= 0 && i + d[i] < s.size() && s[i - d[i]] == s[i + d[i]]) ++d[i];
		if(i + d[i] > maxr) p = i, maxr = i + d[i];
		ans = max(ans, d[i]);
	}
	cout << ans - 1;
	return 0;
}