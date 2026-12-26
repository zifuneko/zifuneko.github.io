
#include<bits/stdc++.h>
using namespace std;

// f[k][x][y]，表示只允许经过结点 1 到 k，结点 x 到结点 y 的最短路长度。

int n, m, t[205], f[205][205];
const int INF = 0x3f3f3f3f;

void update(int p)
{
	for(int i=0; i<n; i++)
		for(int j=0; j<n; j++)
			f[i][j] = min(f[i][j], f[i][p] + f[p][j]);
}

signed main()
{
    cin >> n >> m;
    for(int i=0; i<n; i++) cin >> t[i];

	memset(f, 0x3f, sizeof(f));
	for(int i=0; i<n; i++) f[i][i] = 0;

    for(int i=1; i<=m; i++)
    {
    	int x, y, w;
    	cin >> x >> y >> w;
    	f[x][y] = w;
    	f[y][x] = w;
    }
    int Q, cur=0; cin >> Q;
    while(Q--)
    {
    	int x, y, q;
    	cin >> x >> y >> q;
    	while(t[cur] <= q && cur < n)
    		update(cur), cur++;
    	if(t[x] > q || t[y] > q || f[x][y] == INF) cout << -1 << endl;
    	else cout << (f[x][y] == INF ? -1 : f[x][y]) << endl;
    }


    return 0;
}