#include<bits/stdc++.h>
using namespace std;

map<int, int> mp;
void init(int n) { mp[1] = 0; mp[n + 1] = 0; }
void split(int x) { mp[x] = prev(mp.upper_bound(x)) -> second; }
void assign(int l, int r, int val)
{
	split(l); split(r + 1);
	for(auto i = mp.find(l); (i -> first) <= r; i = mp.erase(i));
	mp[l] = val;
}

int main()
{
	int n, m, p, q; 
	cin >> n >> m >> p >> q;
	init(n);
	for(int i = m - n + 1; i <= m; i ++)
		assign(min((i * p + q) % n + 1, (i * q + p) % n + 1), max((i * p + q) % n + 1, (i * q + p) % n + 1), i);

	for(auto i = mp.begin(); i -> first <= n; ++i) 
		for(int x = i -> first; x < next(i) -> first; x++) 
			cout << i -> second << endl;

	return 0;

}