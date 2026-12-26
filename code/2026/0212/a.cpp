
#include<bits/stdc++.h>
using namespace std;

const int MAX = 1e6;
int mid = 1, maxr = 1, d[MAX], l[MAX], r[MAX], ans = 0;
int main()
{
	string s = "#", t; cin >> t; 
	for(auto v : t) s += v, s += "#"; 
	int n = s.size();
	for(int i = 0; i < s.size(); i++)
	{
		if(i < maxr) d[i] = min(d[mid * 2 - i], maxr - i);
		else d[i] = 1;
		while(i - d[i] >= 0 && i + d[i] < s.size() && s[i - d[i]] == s[i + d[i]]) d[i]++;
		if(i + d[i] > maxr) mid = i, maxr = i + d[i];
		r[i + d[i] - 1] = max(r[i + d[i] - 1], d[i] - 1);
		l[i - d[i] + 1] = max(l[i - d[i] + 1], d[i] - 1);
	}

	for(int i = 1; i <= n; i += 2) r[i] = max(r[i], r[i - 2] - 2);
	for(int i = n; i >= 1; i -= 2) l[i] = max(l[i], l[i + 2] - 2);
	for(int i = 1; i <= n; i += 2)
		if(r[i] && l[i])
			ans = max(ans, l[i] + r[i]);
	cout << ans;
	return 0;
}