#include<bits/stdc++.h>
#define int long long
using namespace std;

struct Node {int w, p;};
bool comp(Node a, Node b) { return a.p + a.w > b.p + b.w; }
// 力量大、重量也大的往前放
void solve()
{
	int n, tW = 0, tP = 0; cin >> n;
	vector<Node> dear;
	for(int i=1; i<=n; i++)
	{
		int w, p; cin >> w >> p;
		dear.push_back({w, p});
		tW += w;
	}
	sort(dear.begin(), dear.end(), comp);
	// for(auto t : dear) cout << t.w << ' ' << t.p << "/ ";
	// cout << tW << endl;
	int i=0; for(auto t : dear)
	{
		++i;
		tP += t.p;
		tW -= t.w;
		if(tP >= tW) break;
	}
	cout << n - i << endl;
}

signed main()
{
	int T; cin >> T;
	while(T--) solve();
	return 0;
}