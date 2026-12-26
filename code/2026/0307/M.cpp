#include<bits/stdc++.h>
using namespace std;

const int MAX = 1e6+5;
set<pair<int, int>> mp;
int fa[MAX], t[MAX], h[MAX];
int find(int x) {return fa[x] == x ? x : fa[x] = find(fa[x]);}
// void merge(int x, int y) { fa[find(x)] = fa[find(y)]; }
void merge(int x, int y) {
    int rootx = find(x);
    int rooty = find(y);
    if(rootx != rooty){
        if(h[rootx] < h[rooty]){
            fa[rootx] = rooty;
        } else if(h[rootx] > h[rooty]){
            fa[rooty] = rootx;
        } else {
            fa[rootx] = rooty;
            h[rooty]++;
        }
    }
}
void init(int n) { for(int i = 0; i <= n; i++) fa[i] = i, h[i] = 1; }

void 

signed main()
{
	cin.tie(nullptr)->sync_with_stdio(false);
	int n, m, ans = 0; cin >> n >> m;
	init(n);
	for(int i = 1; i <= m; i++)
	{
		int u, v; cin >> u >> v;
		// if(mp.find({u, v}) != mp.end() || mp.find({v, u}) != mp.end()) ans ++;
		if(find(u) == find(v)) ans++;
		else merge(u, v);
	}
	for(int i = 1; i <= n; i++) t[find(i)]++;
	// for(int i = 1; i <= n; i++) cout << fa[i] << ' ';
	// cout << endl;
	// for(int i = 1; i <= n; i++) cout << t[i] << ' ';
	// cout << endl;
	for(int i = 1; i <= n; i++) if(t[i]) ans ++;
	cout << ans - 1 << endl;
	return 0;
}