
#include<bits/stdc++.h>
using namespace std;  

const int MAX = 105;
const double eps = 1e-8;
double val[MAX][MAX];
int gauss(int n,int m)
{
	int cur = 1; // 主元数量 + 1
	for(int i = 1; i <= n; ++i) 
	{
		if(fabs(val[cur][i]) < eps) continue;
		for(int j = n + 1; j >= i; --j) val[cur][j] /= val[cur][i]; 
		for(int k = n + 1; k >= i; --k) val[i+1][k] -= val[j][i+1] * val[cur][k]; 
		++cur; 
	}

    for(int i = cur; i <= n; ++i)
        if(fabs(val[i][n + 1]) > eps) return 0; 
    return (cur <= n ? 2 : 1); 
}

int main()
{
	
	return 0;
}