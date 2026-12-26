#include<bits/stdc++.h>
#define ep emplace 
#define eb emplace_back
#define ll long long
#define ull unsigned ll
#define fr(a,b,c) for(int a = (b);a <= (c);a ++)
using namespace std;
template<typename T>void read(T &x){x = 0;int f = 1;char c = getchar();while(!isdigit(c)){if(c == '-') f = -1;c = getchar();}while(isdigit(c)) x = x * 10 + c - '0',c = getchar();x *= f;}
const int N = 200000;
int T,n,m,L,V,d[N],v[N],a[N],p[N],ans,lst;
vector<pair<int,int>> sg;
int main(){
  cin.tie(0)->sync_with_stdio(0);
  cin >> T;
  while(T --){
    sg.clear(),ans = lst = 0;
    cin >> n >> m >> L >> V;
    fr(i,1,n) cin >> d[i] >> v[i] >> a[i];
    fr(i,1,m) cin >> p[i];
    fr(i,1,n){
      int l,r;//要将超速区间表述为整数闭区间 [l,r]
      if(a[i] > 0){
       if(v[i] > V) l = d[i],r = L;//一路超速到尽头
       else l = d[i] + (V * V - v[i] * v[i]) / (2 * a[i]) + 1,r = L;//如果整除，速度到达 V 的瞬间不算超速，左端点应该+1；不整除考虑向上取整，在不整除的情况下就是向下取整再+1
      }
      else if(a[i] < 0){
        if(v[i] > V) l = d[i],r = d[i] + (v[i] * v[i] - V * V - 1) / (-2 * a[i]);//和上面的讨论类似，这里是上取整再-1
        //为了避免负数计算除法向零舍入的讨论，我把上式分子分母取反，变为正数后进行运算
        else continue;//做减速运动，一开始没有超速，就一直不会超速
      }
      else{
        if(v[i] > V) l = d[i],r = L;//一路超速到尽头
        else continue;
      }
      int X,Y;//将 [l,r] 转化为测速仪数列 p 上的区间 p[x...y]
      X = lower_bound(p + 1,p + m + 1,l) - p;
      Y = upper_bound(p + 1,p + m + 1,r) - p - 1;
      if(X <= Y) sg.eb(X,Y);
    }
    sort(sg.begin(),sg.end(),[](pair<int,int> a,pair<int,int> b){
      return a.second < b.second;
    });//按右端点排序
    for(auto [l,r] : sg) if(lst < l) ans ++,lst = r;//贪心过程
    printf("%d %d\n",int(sg.size()),m - ans);
  }
  return 0;
} 
