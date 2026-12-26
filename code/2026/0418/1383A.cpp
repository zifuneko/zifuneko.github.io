#include<bits/stdc++.h>
using namespace std;

const int MAX = 1e5 + 5;
int fa[MAX];
int find(int x) { return fa[x] == x ? x : fa[x] = find(fa[x]); }
void merge(int x, int y) { fa[find(x)] = find(y); }
void init(int n) { for(int i = 1; i <= n; i++) fa[i] = i; }
int main()
{
	int t; cin >> t;
	while(t--)
	{
		int n, flag = 0; cin >> n;
		string A, B;
		cin >> A >> B;
		init(200);
		for(int i = 0; i < n; i++)
		{
			if(A[i] > B[i]) flag = 1;
			else if(A[i] != B[i]) merge(A[i], B[i]);
		}
		if(flag) { cout << -1 << endl; continue; }
		int ans = 0;
		for(int i = 1; i <= 200; i++)
			ans += (fa[i] != i);
		cout << ans << endl;
	}
	return 0;
}