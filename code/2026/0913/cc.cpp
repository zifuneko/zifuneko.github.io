#include<bits/stdc++.h>
using namespace std;
#define int long long

const int MAX = 6405;
bool vis[MAX]; 
int res[MAX], n, m, lef[MAX], cnt;
vector<int> edge[MAX];

bool match(int u) {
	if (vis[u] == true) return false; 
    vis[u] = true;
	for (auto v : edge[u])
		if (res[v] == 0 || match(res[v]) == true)
			{res[v] = u; return true;} 
	return false;
}

int hungarian() {
	int ans = 0; // 最大匹配
	for(int i = 1; i <= cnt; i++) if(lef[i])
		memset(vis, 0, sizeof(vis)), ans += match(i);
	return ans;
}

int mp[85][85], num[85][85], goods = 0, 
dir[5][5] = {{1, 0}, {-1, 0}, {0, 1}, {0, -1}, {0, 0}};
signed main() {
    freopen("exam.in", "r", stdin);
    freopen("exam.out", "w", stdout);
	cin >> n >> m;
    for(int i = 1; i <= n; i++)
        for(int j = 1; j <= m; j++) {
            char a; cin >> a;
            if(a == '1') mp[i][j] = 1;
            else if(a == '2') {
                goods++;
                for(int k = 0; k <= 4; k++) 
                    mp[i + dir[k][0]][j + dir[k][1]] = 1;
            }
        }

    for(int i = 1; i <= n; i++)
        for(int j = 1; j <= m; j++) {
            if(mp[i][j]) continue;
            num[i][j] = ++cnt;
            lef[cnt] = ((i + j) % 2 == 0);
        }
        
    for(int i = 1; i <= n; i++)
        for(int j = 1; j <= m; j++) {
            if(mp[i][j]) continue;
            if((i + j) % 2 != 0) continue;
            for(int k = 0; k < 4; k++) {
                int dx = i + dir[k][0];
                int dy = j + dir[k][1];
                if(dx < 1 || dx > n || dy < 1 || dy > m) continue;
                if(mp[dx][dy]) continue;
                edge[num[i][j]].push_back(num[dx][dy]);
            }
        }
	cout << goods + cnt - hungarian();
	return 0;
}
