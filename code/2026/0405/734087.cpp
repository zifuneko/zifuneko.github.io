#include<bits/stdc++.h>
#define int long long
using namespace std;

const int MAX = 5e6 + 5;
class frac { 
public:
	int x, y; 
	frac operator + (const frac& b) const
	{
		int l = lcm(y, b.y);
		int ax = x * (l / y);
		int bx = b.x * (l / b.y);
		return (frac){ax + bx, l};
	}
	bool operator < (const frac& b) const { return x * b.y < b.x * y; }
} ans[MAX];
int a[MAX];

signed main()
{
	cin.tie(nullptr)->ios::sync_with_stdio(false);
	int n; cin >> n;
	int fg = 0, k = 0;
	for(int i = 1; i <= n; i++) {
		cin >> a[i];
		if(i == 1) k = a[i];
		else if(!fg) {
			if(k != a[i]) fg = 1;
		}
	}

	for(int i = 1; i <= n; i++) ans[i] = {(int)1e18, 1};
	ans[1] = {0, 1};
	if(!fg) {
		int g = gcd(n - 1, a[1]);
		cout << (n - 1) / g << ' ' << a[1] / g;
	} else {
		for(int i = 1; i <= n; i++)
		{
			int flag = 0;
			for(int j = i + 1; j <= n; j++)
			{
				if(flag == 0 && a[j] == a[i]) {
					flag = 1;
					frac pl = ans[i] + (frac){1, 1};
					if(pl < ans[j]) ans[j] = pl;
				} else {
					frac pl = ans[i] + (frac){j - i, a[i]};
					if(pl < ans[j]) ans[j] = pl;
					// cout << i << ' ' << j << ' ' << ans[i].x << '/' << ans[i].y << ' ' << j - i << '/' << a[i] << endl;
				}
			}
		}
		int g = gcd(ans[n].x, ans[n].y);
		cout << ans[n].x / g << ' ' << ans[n].y / g;
	}

	return 0;
}