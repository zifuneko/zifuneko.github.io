#include<bits/stdc++.h>
#define int long long
using namespace std;

const int MAX = 5e5+1;
const int MID = 1000;

int val[MAX], ans[MID+5][MID+5]; 
void modify(int pos, int v)
{
	val[pos] += v;
	for(int i = 1; i < MID; i++)
		ans[i][pos % i] += v;
}

int work(int x, int y)
{
	if(x < MID) return ans[x][y];
	int res = 0;
	for(int i = y; i < MAX; i += x) res += val[i];
	return res;
}

signed main()
{
	int q; cin >> q;
	while(q--)
	{
		int op, x, y;
		scanf("%lld%lld%lld", &op, &x, &y);
		if(op == 1) modify(x, y);
		else printf("%lld\n", work(x, y));
	}
	return 0;
}