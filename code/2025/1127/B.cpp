#include<bits/stdc++.h>
using namespace std;
using ULL = unsigned long long;

int main()
{
	int n, m, c, k;
	cin >> n >> m >> c >> k;
	ULL u = 0;
	for(int i=1; i<=n; i++) {ULL x; cin >> x; u |= x;}
	set<int> st;
	while(m--)
	{
		int p, q; cin >>p >> q;
		if(st.find(p) == st.end())
		{
			if(((u >> p) & 1) == 0) k--;
			st.insert(p);
		}
	}
	if(k == 64)
		if(n == 0) cout << "18446744073709551616";
		else cout << ULL(-n);
	else cout << ((1ULL << k) - n);

	return 0;
}