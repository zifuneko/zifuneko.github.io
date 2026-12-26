#include<bits/stdc++.h>
using namespace std;

const int MAX = 105;
int C[MAX][MAX];
int main() {
	int n;
	cin >> n;
	for(int i = 1; i < n; i++)
		for(int j = i + 1; j <= n; j++)
			cin >> C[i][j];
	for(int a = 1; a <= n - 2; a++)
		for(int b = a + 1; b <= n - 1; b++)
			for(int c = b + 1; c <= n; c++)
				if(C[a][b] + C[b][c] < C[a][c])
					cout << "Yes", exit(0);
	cout << "No";
	return 0;
}