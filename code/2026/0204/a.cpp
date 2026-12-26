
#include<bits/stdc++.h>
using namespace std;  

const int MAX = 105;
const double eps = 1e-8;
double val[MAX][MAX];
int gauss(int n,int m)
{
	int cur = 1; // 主元数量 + 1
	for(int i = 1; i <= n; ++i) {
		for(int j = cur; j <= m; ++j) // 找出主元系数不为 0 的方程
			if(fabs(val[j][i]) > eps) { swap(val[cur], val[j]); break; }
		if(fabs(val[cur][i]) < eps) return 0; // 全 0
		// 主元系数变为 1
		for(int j = n + 1; j >= i; --j) val[cur][j] /= val[cur][i]; 
		// 将其他方程主元系数变为 0
		for(int j = 1; j <= m; ++j)
			if(j != cur)
				for(int k = n + 1; k >= i; --k) val[j][k] -= val[j][i] * val[cur][k]; 
		++cur; 
	}

    for(int i = cur; i <= m; ++i)
        if(fabs(val[i][n + 1]) > eps) return 0; // 出现 x0=
    return (cur <= n ? 2 : 1); // 主元全确定(cur = n+1)：唯一解，否则无数解
}

int main()
{
	int n; cin >> n;
	for(int i = 1; i <= n; i++)
		for(int j = 1; j <= n + 1; j++)
			cin >> val[i][j];
	int flag = gauss(n, n);
	if(flag == 0) cout << -1;
	else if(flag == 2) cout << 0;
	else for(int i = 1; i <= n; i++) cout << "x" << i << "=" << fixed << setprecision(2) << val[i][n+1] << endl;
	return 0;
}