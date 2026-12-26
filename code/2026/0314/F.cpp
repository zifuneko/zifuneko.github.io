
#include<bits/stdc++.h>
using namespace std;

int main()
{
	int T; cin >> T;
	while(T--)
	{
		int x_0, y_0, x_1, y_1, x_2, y_2;
		cin >> x_0 >> y_0 >> x_1 >> y_1 >> x_2 >> y_2;
		int ans = INT_MAX, ansh = 0, ansm = 0;
		for(int i = 0; i <= 11; i++)
			for(int j = 0; j <= 59; j++)
			{
				int hs = abs(x_0 - i); if(hs > 6) hs = 12 - hs;
				int ms = abs(y_0 - j); if(ms > 30) ms = 60 - ms;
				
				if(ans > hs * 60 + ms * 13)
					ans = hs * 60 + ms * 13,
					ansh = i, ansm = j;
			}
		cout << ansh << ' ' << ansm << endl;
	}
	
	return 0;
}