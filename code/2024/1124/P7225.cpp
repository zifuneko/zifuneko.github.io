
#include<bits/stdc++.h>
using namespace std;

extern "C" bool move_to(char position);
//int nowx, nowy;
int mp[505][505], dr[10][10] = {{0, 1}, {0, -1}, {-1, 0}, {1, 0}};
//char mmp[505][505];
char c[5] = "DAWS", ch[5] = "ADSW";
//bool move_to(char position)
//{
//    cout << nowx << " " << nowy << " " << position << endl;
//    if (position=='W')
//    {
//        if (mmp[nowx-1][nowy]=='1') return 0;
//        else
//        {
//            nowx--;
//            return 1;
//        }
//    }
//    if (position=='S')
//    {
//        if (mmp[nowx+1][nowy]=='1') return 0;
//        else
//        {
//            nowx++;
//            return 1;
//        }
//    }
//    if (position=='A')
//    {
//        if (mmp[nowx][nowy-1]=='1') return 0;
//        else
//        {
//            nowy--;
//            return 1;
//        }
//    }
//    if (position=='D')
//    {
//        if (mmp[nowx][nowy+1]=='1') return 0;
//        else
//        {
//            nowy++;
//            return 1;
//        }
//    }
//}

void dfs(int x, int y)
{
    mp[x][y] = 0;
    for(int i=0; i<4; i++)
    {
        int dx = x + dr[i][0];
        int dy = y + dr[i][1];
        cout << dx << ' ' << dy << endl;
        if(mp[dx][dy] != -1) continue;
        if(move_to(c[i]) == 1) dfs(dx, dy), move_to(ch[i]);
        else mp[dx][dy] = 1;
    }
}

extern "C" string find_out_map(int X, int Y, int n)
{
    memset(mp, -1, sizeof(mp));
    dfs(X, Y);
    string s = "";
    for(int i=1; i<=n; i++)
        for(int j=1; j<=n; j++) {
            if(mp[i][j] == 0) s += '0';
            else s += '1';
        }
//    for(int i=1; i<=n; i++){
//        for(int j=1; j<=n; j++) {
//            cout << mp[i][j] << ' ';
//        }
//        cout << endl;}
	return s;
}
//
//int main()
//{
//    int n;
//    cin >> n;
//    for (int i=1; i<=n; i++)
//    {
//        for (int j=1; j<=n; j++)
//        {
//            cin >> mmp[i][j];
//        }
//    }
//    int x, y;
//    cin >> x >> y;
//    nowx = x;
//    nowy = y;
//    cout << find_out_map(x, y, n);
//
//    return 0;
//}

