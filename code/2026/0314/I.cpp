
#include<bits/stdc++.h>
using namespace std;

const int MAX = 4e5+5;
int a[MAX];
int main()
{
	int T; cin >> T;
	while(T--)
	{
		int n, s, t;
		cin >> n >> s >> t;
		if(s > t) swap(s, t);
		for(int i = 1; i <= n; i++) cin >> a[i];
		if(s == t) cout << "Yes" << endl;
		else if(s <= n && t > n) cout << (a[s] == t ? "No" : "Yes") << endl;
		else if(n >= 3) cout << "Yes" << endl;
		else cout << "No" << endl;
	}
	
	return 0;
}