#include<bits/stdc++.h>
#define p(x, y) ((x - 1) * m + y)
using namespace std;  

const int MAX = 2005;
int n, m;
bitset<MAX> val[MAX];
void cal(int id, int x, int y) { if(1 <= x && x <= n && 1 <= y && y <= m) val[id][p(x,y)] = val[p(x,y)][id] = true; }
int gauss(int n,int m)
{
	int cur = 1; // 主元数量 + 1
	for(int i = 1; i <= n; ++i) 
	{
		for(int j = cur; j <= m; ++j) // 找出主元系数不为 0 的方程
			if(val[j][i] == 1) { swap(val[cur], val[j]); break; }
		if(val[cur][i] == 0) // 可变元
			for(int j = 1; j <= m; ++j)
				val[j][i] = val[j][i] ^ 1,
				val[j][n + 1] = val[j][n + 1] ^ 1;

		// 将其他方程主元系数变为 0
		for(int j = 1; j <= m; ++j)
			if(j != cur && val[j][i] == 1) val[j] ^= val[cur];
		++cur; 
	}

    for(int i = cur; i <= m; ++i)
        if(val[i][n + 1] == 1) return 0;
    return (cur <= n ? 2 : 1);
}

void solve()
{
    for(int i = 1;i <= n;++i) 
        for(int j = 1;j <= m;++j) 
        {
            cal(p(i, j), i, j);
            cal(p(i, j), i + 1, j);
            cal(p(i, j), i - 1, j);
            cal(p(i, j), i, j + 1);
            cal(p(i, j), i, j - 1);
        }

    gauss(n * m, n * m);

    for(int i = 1, id = 1; i <= n; ++i) 
    {
        for(int j = 1; j <= m; ++j, ++id) 
            if(val[id][id] == true) cout << val[id][n * m + 1] << " ";
            else cout << 1 << " ";
        cout << endl;
    }
}

signed main()
{
	cin >> n >> m;
	solve();
	return 0;
}
