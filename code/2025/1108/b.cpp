#include<bits/stdc++.h>
using namespace std;

unordered_map<string, int> mp;
string s[1505];

char check(char a, char b)
{
	bool t[10] = {0};
	char x[5] = {'S', 'E', 'T'};
	for(int i=0; i<=2; i++)
		if(a == x[i] || b == x[i]) t[i] = 1;

	for(int i=0; i<=2; i++)
		if(t[i] == 0) return x[i];
}

int main()
{
	int n, k; cin >> n >> k;
	for(int i=1; i<=n; i++) cin >> s[i], mp[s[i]]++;

	int ans = 0;
	for(int i=1; i<=n; i++)
		for(int j=i+1; j<=n; j++)
		{
			string a = s[i], b = s[j], c = "";
			for(int l=0; l<k; l++)
				if(a[l] == b[l]) c += a[l];
				else c += check(a[l], b[l]);

			ans += mp[c];
			if(a == c) ans --;
			if(b == c) ans --;
		}
	cout << ans / 3 << endl;
	return 0;
}
