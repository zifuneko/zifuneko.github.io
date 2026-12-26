#include<bits/stdc++.h>
#define int long long
using namespace std;

int q[30][100]
int f(int i, int l, int r, char c)
{
	if(l > r) return 0;
	if(i == 1 || i == 2) return q[c - 'a'][r] - q[c - 'a'][l - 1];
	if(l == 1 && r == len[i]) return q[c - 'a'][i];
	if(r <= len[i - 1]) return f(i - 1, l, r, c);
	else if()
}

signed main() {

	string s1, s2;
	cin >> s1 >> s2;
	for(char t : s1) q[t - 'a'][1]++;
	for(char t : s2) q[t - 'a'][2]++;
	for(int j = 3; j <= 90; j ++)
		for(int i = 0; i < 26; i++)
			q[i][j] = q[i][j - 1] + q[i][j - 2];
	
	return 0;
}