
#include<bits/stdc++.h>
#define int long long
using namespace std;

int a[(int)5e5+5];
int change(string s, int ox)
{
	int ot = 1, ans = 0;
	for(int i = s.size() - 2; i >= 0; i--)
	{
		if(s[i] == 'a' || s[i] == 'A') ans += ot * 10;
		else if(s[i] == 'b' || s[i] == 'B') ans += ot * 11;
		else if(s[i] == 'c' || s[i] == 'C') ans += ot * 12;
		else if(s[i] == 'd' || s[i] == 'D') ans += ot * 13;
		else if(s[i] == 'e' || s[i] == 'E') ans += ot * 14;
		else if(s[i] == 'f' || s[i] == 'F') ans += ot * 15;
		else ans += (s[i] - '0') * ot;
		ot *= ox;
		// cout << s[i] << ' ' << ot << ' ' << ans << endl;
	}
	return ans;
}

signed main()
{
	// string t; cin >> t;
	// cout << change(t, 16);
	int n; cin >> n;
	for(int i = 1; i <= n; i++)
	{
		string s; cin >> s;
		if(s[s.size() - 1] == 'H' || s[s.size() - 1] == 'h') a[i] = change(s, 16);
		else if(s[s.size() - 1] == 'O' || s[s.size() - 1] == 'o') a[i] = change(s, 8);
		else if(s[s.size() - 1] == 'D' || s[s.size() - 1] == 'd') a[i] = change(s, 10);
		else a[i] = change(s + 'D', 10);
	}
	// for(int i = 1; i <= n; i++) cout << a[i] << " \n"[i == n];
	int ans = 0;
	if((a[n] > a[1] && a[2] > a[1]) || (a[n] < a[1] && a[2] < a[1])) ans ++;
	if((a[n] > a[1] && a[n] > a[n - 1]) || (a[n] < a[1] && a[n] < a[n - 1])) ans ++;
	for(int i = 2; i < n; i++)
		if((a[i] > a[i - 1] && a[i] > a[i + 1]) || (a[i] < a[i - 1] && a[i] < a[i + 1]))
			ans ++;
	cout << ans;
	return 0;
}