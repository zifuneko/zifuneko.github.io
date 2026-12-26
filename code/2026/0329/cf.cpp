#include<bits/stdc++.h>
#define int long long
using namespace std;

const int MAX = 1e5 + 5;
int a[MAX], d[MAX];
signed main() 
{
	int n; 
	cin >> n;
	int positive = 0, negative = 0;
	for(int i = 1; i <= n; i++) 
	{
		cin >> a[i];
		d[i] = a[i] - a[i - 1]; 
		if(i == 1 || d[i] == 0) continue;
		if(d[i] > 0) positive += d[i];
		else negative -= d[i];
	}
	cout << max(positive, negative) << endl; // min(positive, negative) + abs(positive - negative)
	cout << abs(positive - negative) + 1 << endl;

	return 0;
}