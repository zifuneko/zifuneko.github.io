#include<bits/stdc++.h>
using namespace std;

const int MAX = 1e7+5;
int pi[MAX];
int main()
{
	string st, s;
	cin >> st >> s;
	int n = s.size();
	s += '#'; s += st; 
	pi[0] = 0;
	for(int i = 1; i < s.size(); i++)
	{
		int j = pi[i - 1];
		while(j && s[j] != s[i]) j = pi[j - 1];
		if(s[i] == s[j]) j++;
		pi[i] = j;
		
	}
	for(int i = n + 1; i < s.size(); i++)
		if(pi[i] == n) cout << i - 2*n + 1 << endl;
	for(int i = 0; i < n; i++) cout << pi[i] << ' ';
	return 0;
}