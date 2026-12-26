#include<bits/stdc++.h>
using namespace std;

string stk(string s)
{
	vector<char> sk;
	for(auto t : s)
		if(t == ')') {
			int l = sk.size();
			if(l >= 3 && sk[l - 3] == '(' && sk[l - 2] == 'x' && sk[l - 1] == 'x')
			{
				for(int i = 1; i <= 3; i++) sk.pop_back();
				for(int i = 1; i <= 2; i++) sk.push_back('x');
			}
			else sk.push_back(t);
		} else sk.push_back(t);
	return string(sk.begin(), sk.end());
}

int main()
{
	int T; cin >> T;
	while(T--)
	{
		string A, B;
		cin >> A >> B;
		if(stk(A) == stk(B)) cout << "Yes" << endl;
		else cout << "No" << endl;
	}

	return 0;
}