#include<bits/stdc++.h>
using namespace std;

int main()
{
	int T; cin >> T;
	while(T--)
	{
		int n, x, pre = 0, flag = 0;
		cin >> n >> x;
		for(int i = 1; i <= n; i ++)
		{
			int a; cin >> a;
			if(i == 1) { pre = a; continue; }

			if(a > pre + 1 || pre - a > x) flag = 1;
			pre = a;
		}
		if(flag) cout << "Lose" << endl;
		else cout << "Win" << endl;
	}
	return 0;
}