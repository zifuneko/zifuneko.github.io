#include<bits/stdc++.h>
using namespace std;

struct Edge {int x, y, st;};
const int MAX = 1e3+5;
char s[MAX][MAX];
int vis[MAX][MAX];
int r[10][10] = {{1, 0}, {0, 1}, {-1, 0}, {0, -1}};
bool vt[30];
vector<Edge> siu[30];
int main()
{
	cin.tie(nullptr)->sync_with_stdio(false);
	int h, w; cin >> h >> w;
	for(int i=1; i<=h; i++)
		for(int j=1; j<=w; j++)
		{
			cin >> s[i][j];
			if(s[i][j] != '#' && s[i][j] != '.') 
				siu[s[i][j] - 'a'].push_back({i, j, 0});
		}

	// for(auto v : siu['b']) cout << v.x << ' ' << v.y << ' ' << endl;
	queue<Edge> q; int ans = 0;
	q.push({1, 1, 0}); vis[1][1] = 1;
	while(!q.empty())
	{
		Edge t = q.front(); q.pop();
		// cout << t.x << ' ' << t.y << ' ' << t.st << endl;
 		if(t.x == h && t.y == w) {ans = t.st; break;}
		if(s[t.x][t.y] != '.' && vt[s[t.x][t.y] - 'a'] == 0)
		{
			vt[s[t.x][t.y] - 'a'] = true;
			for(auto v : siu[s[t.x][t.y] - 'a'])
				if(vis[v.x][v.y] == 0)
					q.push({v.x, v.y, t.st + 1}), vis[v.x][v.y] = 1;
		}
		for(int i=0; i<4; i++)
		{
			int dx = t.x + r[i][0];
			int dy = t.y + r[i][1];
			if(vis[dx][dy] == 0 && dx >= 1 && dx <= h && dy >= 1 && dy <= w && s[dx][dy] != '#')
				q.push({dx, dy, t.st + 1}), vis[dx][dy] = 1;
		}	
	}
	cout << (ans ? ans : -1) << endl;
	return 0;
}