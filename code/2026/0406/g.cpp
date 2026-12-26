#include<bits/stdc++.h>
using namespace std;

const int MAX = 1e3 + 5;
int d[MAX][MAX];
int l[MAX][MAX], r[MAX][MAX], h[MAX][MAX];
int n, m;
void out(int x[MAX][MAX])
{
	for(int i = 1; i <= n; i++)
		for(int j = 1; j <= m; j++)
			cout << x[i][j] << " \n"[j == m];
}

int main()
{
	
	cin >> n >> m;
	for(int i = 1; i <= n; i++)
		for(int j = 1; j <= m; j++)
		{
			char a; 
			cin >> a;
			d[i][j] = (a == 'F');
		}
	// h[i][j]：从 (i, j) 向上连续全 true 的长度（悬线高度）。
	// l[i][j]：在保持 h[i][j] 高度不变的前提下，(i, j) 向左能扩展到的最左列索引。
	// r[i][j]：在保持 h[i][j] 高度不变的前提下，(i, j) 向右能扩展到的最右列索引。
	for(int i = 0; i <= n; i++)
		for(int j = 1; j <= m; j++)
			l[i][j] = 1, r[i][j] = m;
	// for(int i = 0; i <= n; i++) 
	int ans = 0;
	for(int i = 1; i <= n; i++)
	{
		for(int j = 1; j <= m; j++)
			if(d[i][j]) h[i][j] = h[i - 1][j] + 1;

		int curl = 1;
		for(int j = 1; j <= m; j++)
			if(d[i][j]) l[i][j] = max(l[i - 1][j], curl);
			else curl = j, l[i][j] = 0;

		int curr = m;
		for(int j = m; j >= 1; j--)
			if(d[i][j]) r[i][j] = min(r[i - 1][j], curr);
			else curr = j, r[i][j] = m;

		for(int j = 1; j <= m; j++)
			if(d[i][j]) ans = max(ans, h[i][j] * (r[i][j] - l[i][j] + 1));
	}
	
	// out(h); cout << endl;
	// out(l); cout << endl;
	// out(r); cout << endl;


	cout << ans * 3;

}