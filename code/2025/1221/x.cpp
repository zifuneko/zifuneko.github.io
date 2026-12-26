#include<bits/stdc++.h>
using namespace std;

int main()
{
	int n; cin >> n;
	vector<int> a;
	for(int i=1; i<=n; i++) { int x; cin >> x; a.push_back(x); }
	
	int flag = 0; do
	{
		flag = 0;
		vector<int> hold;
		hold.push_back(a[0]);
		for(int i=1; i<a.size()-1; i++)
			if(a[i-1] <= a[i] && a[i] <= a[i+1]) { flag = 1; continue; }
			else hold.push_back(a[i]);
		hold.push_back(a[a.size()-1]);
		a = hold;
		// for(auto t : a) cout << t << ' '; cout << endl;
	} while(flag && a.size() > 2);
	cout << a.size() << endl;

	return 0;
}