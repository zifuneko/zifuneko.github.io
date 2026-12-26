
#include<bits/stdc++.h>
using namespace std;   

const int MAX = 2e3+5; 
const double eps = 1e-8;  
bitset<MAX> val[MAX]; 
int mr = 0;
int gauss(int n, int m)
{
	int cur = 1;
	for(int i = 1; i <= n; ++i) {
		for(int j = cur; j <= m; ++j)
			if(val[j][i] == true) { mr = max(mr, j); swap(val[cur], val[j]); break; }
		if(val[cur][i] == false) continue; 
		for(int j = 1; j <= m; ++j)
			if(j != cur && val[j][i] == true) val[j] ^= val[cur]; 
		cur++; 
	}

    for(int i = cur; i <= m; ++i)
        if(val[i][n + 1] == true) return 0; 
    return (cur <= n ? 2 : 1); 
}

int main()
{
	int n, m; cin >> n >> m;
	for(int i = 1; i <= m; i++)
	{
		string s; int x; cin >> s >> x;
		for(int j = 0; j < n; j++) val[i][j+1] = s[j] - '0';
		val[i][n+1] = x;
	}
	if(gauss(n, m) == 2) cout << "Cannot Determine";
	else 
	{
		cout << mr << endl;
		for(int i = 1; i <= n; i++) 
			if(val[i][n+1]) cout << "?y7M#" << endl;
			else cout << "Earth" << endl;
	}
	return 0;
}