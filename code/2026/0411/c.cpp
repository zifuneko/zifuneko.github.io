#include<bits/stdc++.h>
#define int long long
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

const int MAX = 4e4 + 5;  
class Node {
public:
	int a, b, h;
} s[MAX];
bool comp(Node a, Node b) { return a.h < b.h; }
signed main()
{
	int n; cin >> n; init(1e9);
	for(int i = 1; i <= n; i ++)
		cin >> s[i].a >> s[i].b >> s[i].h;

	sort(s + 1, s + n + 1, comp);
	for(int i = 1; i <= n; i++)
		assign(s[i].a, s[i].b - 1, s[i].h);

	int ans = 0;
	for(auto i = mp.begin(); i != prev(mp.end()); ++i) 
		ans += ((next(i) -> first) - (i -> first)) * (i -> second);
	cout << ans;
	return 0;

}