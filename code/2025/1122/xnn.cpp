
#include<bits/stdc++.h>
using namespace std;

int main()
{
	string a, b;
	cin >> a >> b;

	int x = (a[0]-'0')*100 + (a[1]-'0')*10 + (a[2]-'0'); 
	int y = (b[0]-'0')*100 + (b[1]-'0')*10 + (b[2]-'0');
	cout << (x <= y ? 1 : 0) << endl;
	return 0;
}