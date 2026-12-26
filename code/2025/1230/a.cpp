#include<bits/stdc++.h>
using namespace std;

char s[6];
string m[32] = {"H", "He", "Li", "Be", "B", "C", "N", "O", "F", "Ne", "Na", "Mg", "Al", "Si", "P", "S", "Cl", "Ar", "K", "Ca", "Zn", "Fe", "Sn", "Pb", "Cu", "Hg", "Ag", "Pt", "Au", "Mn", "Ba", "I"};
int main()
{
	mt19937 rnd(time(0));
	for(int i=10; i<=50; i++)
	{
		s[0] = i/10 + '0';
		s[1] = i%10 + '0';
		s[2] = '.';
		s[3] = 'i';
		s[4] = 'n';
		freopen(s, "w", stdout);

		int t = rnd() % 2001;
		cout << t << endl;
		while(t--)
		{
			int num = rnd() % 66;
			if(num != 0 && num != 1) cout << num;
			int n = rnd() % 499;
			if(n == 0) n ++;
			while(n--)
			{
				int g = rnd() % 16;
				if(g == 1 || g == 0) cout << m[rnd() % 32];
				else cout << m[rnd() % 32] << g;
			}
			cout << endl;
		}
	}

	// char s[8] = "H10.in";
	// freopen("H.in", "r", stdin);
	
	// string a; int b;
	// cin >> a >> b;
	// while(b)
	// {
	// 	cout << "\"" << a << "\", ";
	// 	cin >> a >> b;
	// }

	return 0;
}