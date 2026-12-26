#include<bits/stdc++.h>
using namespace std;

const int MAX = 1e4 + 5;
int q[MAX], l = 0, r = 0;
int main()
{
	int n; cin >> n;
	while(n --)
	{
		int op; cin >> op;
		switch(op) {
		case 1: 
			cin >> q[r++]; 
			break;
		case 2: 
			if(l == r) cout << "ERR_CANNOT_POP" << endl; 
			else l++; 
			break;
		case 3: 
			if(l == r) cout << "ERR_CANNOT_QUERY" << endl; 
			else cout << q[l] << endl;
			break;
		case 4: 
			cout << r - l << endl;
			break;
		}
	}
}