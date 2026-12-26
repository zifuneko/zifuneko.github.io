#include<bits/stdc++.h>
using namespace std;


signed main()
{
    int n; cin >> n;
    vector<int> p;
    for(int i=1; i<=n; i++) p.push_back(i);
    do
    {
    	for(auto t : p) cout << t << ' ';
    	int ans; cin >> ans;
    	if(ans == 1) exit(0);
    }
    while (next_permutation(p.begin(), p.end()));

    return 0;
}