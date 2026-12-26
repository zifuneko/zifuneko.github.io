#include<bits/stdc++.h>
using namespace std;
#define int long long
#define N 300010
int n,m,k,x,y,val[N],len[N];

struct Edge {int x,y,w;} e[N];
bool cmp(Edge a,Edge b) {return a.w < b.w;}

int in_num[N];
vector<int>edge[N];
bool topo() 
{
    queue<int>sk;

    int sum = 0,maxx = 0;
    for(int i = 1;i <= n;++i)
        if(in_num[i] == 0) sk.push(i),sum++;

    while(!sk.empty()) {
        int u = sk.front();
        sk.pop();
        maxx = max(maxx,len[u]);

        for(auto v : edge[u]) {
            len[v] = max(len[v],len[u] + 1);
            if(--in_num[v] == 0) sk.push(v),sum++;
        }
    }
    return sum < n || maxx >= k;
}
bool judge(int x)
{
    for(int i = 1;i <= n;++i) 
        in_num[i] = 0,len[i] = 1,edge[i].clear();

    for(int i = 1;i <= m && e[i].w <= x;++i) {
        edge[e[i].x].push_back(e[i].y);
        in_num[e[i].y]++;
    }

    return topo();
}
int binary_search_min(int left,int right)
{
    while(left <= right) {
        int mid = left + (right - left >> 1);
        if(judge(mid) == true) right = mid - 1;
        else left = mid + 1;
    }
    return left;
}
signed main()
{
    ios::sync_with_stdio(false);

    cin>>n>>m>>k;
    for(int i = 1;i <= n;++i) cin>>val[i];
    for(int i = 1;i <= m;++i) {
        cin>>e[i].x>>e[i].y;
        e[i].w = max(val[e[i].x],val[e[i].y]);
    }

    sort(e + 1,e + m + 1,cmp);

    if(k == 1) cout<<*min_element(val + 1,val + n + 1)<<endl;
    else if(judge(1e18) == false) cout<<-1<<endl;
    else cout<<binary_search_min(1,1e9)<<endl;

    return 0;
}