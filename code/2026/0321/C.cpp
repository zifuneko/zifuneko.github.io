#include<bits/stdc++.h>
using namespace std;

const int MAX = 1005;
int S[MAX][MAX], vis[MAX][MAX], flag = 0, H, W;
int dir[4][2] = {{1, 0}, {-1, 0}, {0, 1}, {0, -1}};
void dfs(int x, int y) {
    if(x == 1 || x == H || y == 1 || y == W) flag = 1;
	for(int i = 0; i < 4; i++) {
		int dx = x + dir[i][0];
		int dy = y + dir[i][1];
		if(dx >= 1 && dx <= H && dy >= 1 && dy <= W)
			if(S[dx][dy] == 1 && vis[dx][dy] == 0) 
				vis[dx][dy] = true, dfs(dx, dy);
	}
}

int main() {
	cin >> H >> W;
	for(int i = 1; i <= H; i++)
		for(int j = 1; j <= W; j++) {
			char a; cin >> a;
			S[i][j] = (a == '.');
		}

	int ans = 0;
	for(int i = 1; i <= H; i++)
		for(int j = 1; j <= W; j++) 	
			if(vis[i][j] == 0 && S[i][j] == 1) {
				flag = 0; vis[i][j] = true; 
				dfs(i, j); 
				if(flag == 0) ans++;
			}
	cout << ans;

	return 0;
}