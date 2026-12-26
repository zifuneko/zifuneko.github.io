#include<bits/stdc++.h>
using namespace std;
#define int long long
#define M 6000010
int n,m;
string s;
struct Trie
{
    int next[M][3],exist[M],cnt;

    void insert(string s) {
        int pos = 0;
        for(auto c : s) {
            if(next[pos][c - 'a'] == 0) next[pos][c - 'a'] = ++cnt;
            pos = next[pos][c - 'a'];
        }
        exist[pos] = true;
    }

    bool find(int u,int pos,bool flag) {
        if(s[pos] == 0) return flag && exist[u];
        
        char c = s[pos] - 'a';
        for(int i = 0;i < 3;++i)
            if(next[u][i] == 0) continue;
            else if(i == c && find(next[u][i],pos + 1,flag) == true) return true; 
            else if(i != c && flag == false && find(next[u][i],pos + 1,true) == true) return true; 
        return false;
    }
} sk;
signed main()
{
    ios::sync_with_stdio(false);
 
    cin>>n>>m;
    for(int i = 1;i <= n;++i) cin>>s,sk.insert(s);
    for(int i = 1;i <= m;++i) {
        cin>>s;
        cout<<(sk.find(0,0,false) == true ?  "YES" : "NO")<<endl;
    }

    return 0;
}