
#include<bits/stdc++.h>
using namespace std;

int main()
{
	int H, W, Q;
	cin >> H >> W >> Q;
	while(Q--)
	{
		int opt, l;
		cin >> opt >> l;
		if(opt == 1)
		{
			cout << l * W << endl;
			H -= l;
		}
		else
		{
			cout << l * H << endl;
			W -= l;
		}
	}
	
	return 0;
}