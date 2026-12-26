#include<bits/stdc++.h>
using namespace std;
#define int long long
const int MAX = 5e3+5;

struct Node { int t1, t2; } a[MAX];
struct Edge { int x, y, st; };
int dir[10][10] = {{-1, 0}, {1, 0}, {0, 1}};
int ans[MAX*2], visa[MAX], vis[MAX*2][MAX];
int ab(int x) { return x < 0 ? -x : x; }
signed main()
{
	int n, Q, x0;
	cin >> n >> Q >> x0;

	int c = 0;
	for(int i=1; i<=n; i++)
	{
		cin >> a[i].t1 >> a[i].t2;
		if(a[i].t1 != a[i].t2) c = 1;
	}
	if(c == 0)
	{
		while(Q--)
		{
			int x; cin >> x;
			cout << ab(x - x0) + n - 1 << endl;
		}
	}
	else
	{
		queue<Edge> q;
		q.push({x0, 1, 0});
		while(!q.empty())
		{
			Edge t = q.front(); q.pop();
			if(t.y == n) { ans[t.x + 5000] = t.st; continue; }
			if(visa[t.y] == 0)
				if(a[t.y].t1 == t.x) 
					q.push({a[t.y].t2, t.y, t.st}),
					vis[a[t.y].t2 + 5000][t.y] = 1,
					visa[t.y] = 1;
				else if(a[t.y].t2 == t.x)
					q.push({a[t.y].t1, t.y, t.st}),
					vis[a[t.y].t1 + 5000][t.y] = 1,
					visa[t.y] = 1;

			for(int i=0; i<3; i++)
			{
				int dx = t.x + dir[i][0];
				int dy = t.y + dir[i][1];
				if(dx >= -5000 && dx <= 5000 && dy <= n && vis[dx+5000][dy] == 0)
				{
					vis[dx + 5000][dy] = 1;
					q.push({dx, dy, t.st+1});
				}
			}
		}
		while(Q--)
		{
			int x; cin >> x;
			cout << ans[x + 5000] << endl;
		}
	}

	return 0;
}