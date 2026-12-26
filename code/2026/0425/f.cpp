#include<bits/stdc++.h>
#define int long long
using namespace std;

char e[55][55];
int vis[55][55], book[55][55];
int dir[10][10] = {{1, 0}, {-1, 0}, {0, 1}, {0, -1}};
struct Edge { int x, y; };
signed main() 
{
    int T; cin >> T;
    while(T--)
    {
        memset(e, 0, sizeof(e));
        memset(vis, 0, sizeof(vis));
        memset(book, 0, sizeof(book));
        int n, m;
        cin >> n >> m;
        for(int i = 1; i <= n; i++) 
            for(int j = 1; j <= m; j++) 
                cin >> e[i][j];
        if(e[n][m] == '#' || e[n][m] == 'B') { cout << "No" << endl; continue; }
        int flag = 0;
        for(int i = 1; i <= n; i++)
        {
            if(flag) break;
            for(int j = 1; j <= m; j++)
                if(e[i][j] == 'B')
                    for(int k = 0; k < 4; k++)
                    {
                        int dx = i + dir[k][0];
                        int dy = j + dir[k][1];
                        if(e[dx][dy] == 'G') flag = 1;
                        else e[dx][dy] = '#';
                    }
        }
        if(flag) { cout << "No" << endl; continue; }
        else
        {
            queue<Edge> q;
            q.push({n, m}); vis[n][m] = 1; book[n][m] = 1;
            while(!q.empty())
            {
                Edge t = q.front(); q.pop();
                for(int k = 0; k < 4; k++)
                {
                    int dx = t.x + dir[k][0];
                    int dy = t.y + dir[k][1];
                    if((e[dx][dy] == '.' || e[dx][dy] == 'G') && vis[dx][dy] == 0) 
                        book[dx][dy] = 1, q.push({dx, dy});
                    vis[dx][dy] = 1;
                }
            }
        }
        for(int i = 1; i <= n; i++) 
            for(int j = 1; j <= m; j++)
                if(e[i][j] == 'G')
                    if(!book[i][j])
                        flag = 1;

        if(flag) { cout << "No" << endl; continue; }
        cout << "Yes" << endl;

    }
    return 0;
}