
#include<bits/stdc++.h>
using namespace std;

int n; double a[20];
double f(double x)
{
	double tot = x, ans = a[n];
	for(int i = n - 1; i >= 1; i--, tot *= x)
		ans += a[i] * tot;
	return ans;
}

const double eps = 1e-8;
int main()
{
	double l, r;
	cin >> n >> l >> r; n++;
	for(int i = 1; i <= n; i++) cin >> a[i];

	while(r - l > eps)
	{
		double mid1 = l + (r - l) / 3;
		double mid2 = r - (r - l) / 3;
		if(f(mid1) < f(mid2)) l = mid1;
		else r = mid2;
	}
	cout << fixed << setprecision(5) << (l + r) / 2 << endl;
	return 0;

}