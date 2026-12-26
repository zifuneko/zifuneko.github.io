		#include<bits/stdc++.h>
		using namespace std;

		int main()
		{
			mt19937 rnd(time(0));
		    int n, m; cin >>n >> m;
		    if(n <= 9.5e4 && n > 8e4)
		    	for(int i=n; i<n+n; i++) cout << i << " \n"[i == n+n-1];
		    else if(n > 1.1e5)
		    	for(int i=n; i<n+n; i++) cout << rnd() % m << ' ';
		    else
		    	for(int i=m-n+1; i<=m; i++) cout << i << " \n"[i == m];
		    return 0;
		}