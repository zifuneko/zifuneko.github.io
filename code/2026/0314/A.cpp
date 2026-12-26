
#include<bits/stdc++.h>
#define int long long
using namespace std;

signed main()
{
	int n, l, r, ansr = 0, ansl = 0, ar[200] = {0};
	cin >> n >> l >> r;
	string s; cin >> s;
	ar[s[0]]++;
	for(int i = 1; i <= r; i++) { if(ar[s[i]]) ansr += ar[s[i]]; ar[s[i]]++; }
	for(int i = r + 1, j = 0; i < n; i++, j++)
	{
		ar[s[j]]--;
		if(ar[s[i]]) ansr += ar[s[i]];
		ar[s[i]]++; 
	}
	memset(ar, 0, sizeof(ar));
	ar[s[0]]++;
	for(int i = 1; i < l; i++) { if(ar[s[i]]) ansl += ar[s[i]]; ar[s[i]]++; }
	for(int i = l, j = 0; i < n; i++, j++)
	{
		ar[s[j]]--;
		if(ar[s[i]]) ansl += ar[s[i]];
		ar[s[i]]++; 
	}
	cout << ansr - ansl << endl;

	return 0;
}