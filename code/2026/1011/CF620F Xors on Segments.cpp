#include<bits/stdc++.h>
using namespace std;
#define N 1000010
#define M 2000010
int n,q,l,r,x,val[N],w[N],ans[N],res,len,block[N];
struct Qry {int l,r,id;} qry[N];
bool cmp(Qry a,Qry b) {return block[a.l] < block[b.l] || (block[a.l] == block[b.l] && a.r < b.r);}
stack<int> his;
struct Trie01
{
	int next[M][2],maxx[M],minn[M],num[M],cnt = 1;
    struct His {int pos,pre_maxx,pre_minn,pre_num;};
    stack<His> his;
	void insert(int x,int id,bool save) 
    {
		int pos = 1;
		for(int i = 20;i >= 0;--i) {
			int c = (x >> i) & 1;
			if(next[pos][c] == 0) next[pos][c] = ++cnt,num[cnt] = 0,maxx[cnt] = -1e9,minn[cnt] =  1e9;
			pos = next[pos][c];
            if(save == true) his.push({pos,maxx[pos],minn[pos],num[pos]});
            maxx[pos] = max(maxx[pos],id);
            minn[pos] = min(minn[pos],id);
            num[pos]++;
		}
	}
	int find_b(int x,int id) 
    {
		int pos = 1,ans = 0;
        for(int i = 20;i >= 0;--i) {
			int c = (x >> i) & 1,a = next[pos][1 - c],b = next[pos][c];
            if(num[a] > 0 && maxx[a] > id) pos = a,ans = 2 * ans + 1;
            else if(num[b] > 0 && maxx[b] > id) pos = b,ans = 2 * ans;
        }
        return ans;
	}
    int find_s(int x,int id) 
    {
		int pos = 1,ans = 0;
        for(int i = 20;i >= 0;--i) {
			int c = (x >> i) & 1,a = next[pos][1 - c],b = next[pos][c];
            if(num[a] > 0 && minn[a] < id) pos = a,ans = 2 * ans + 1;
            else if(num[b] > 0 && minn[b] < id) pos = b,ans = 2 * ans;
        }
        return ans;
	}
    void roll_back()
    {
        while(his.empty() == false) {
            auto [pos,pre_maxx,pre_minn,pre_num] = his.top();
            his.pop();
            maxx[pos] = pre_maxx;
            minn[pos] = pre_minn;
            num[pos] = pre_num;
        }
    }
    void clear()
    {
        maxx[1] = -1e15;
        minn[1] = 1e15;
        for(int i = 1;i <= cnt;++i) next[i][0] = next[i][1] = num[i] = 0;
        cnt = 1;
    }
} sk1,sk2;
void add(int pos,bool save) 
{
    if(save == true) his.push(res);
    sk1.insert(w[val[pos] - 1],val[pos] - 1,save);
    sk2.insert(w[val[pos]],val[pos],save);
    res = max({res,sk1.find_s(w[val[pos]],val[pos]),sk2.find_b(w[val[pos] - 1],val[pos] - 1)});
}
void clear()
{
    sk1.clear();
    sk2.clear();
    res = 0;
}
void roll_back()
{
    while(his.empty() == false) res = his.top(),his.pop();
    sk1.roll_back();
    sk2.roll_back();
}
void roll_back_mo() 
{
    len = sqrt(n);
    for(int i = 1;i <= n;++i) block[i] = (i - 1) / len + 1;
    sort(qry + 1,qry + q + 1,cmp);

    for(int i = 1,l,r;i <= q;++i) {
        if(block[qry[i].l] != block[qry[i - 1].l]) r = min(n,block[qry[i].l] * len),l = r + 1,clear();

        if(block[qry[i].l] != block[qry[i].r]) {
            while(r < qry[i].r) add(++r,false);
            int ori_l = l;
            while(l > qry[i].l) add(--l,true);
            l =  ori_l; 
        }
        else for(int j = qry[i].l;j <= qry[i].r;++j) add(j,true);

        ans[qry[i].id] = res;
        roll_back();
    }
}
void init(int m) {for(int i = 1;i <= m;++i) w[i] = w[i - 1] ^ i;}
signed main()
{
    ios::sync_with_stdio(false);
    
    init(1e6);

    cin>>n>>q;
    for(int i = 1;i <= n;++i) cin>>val[i];
    for(int i = 1;i <= q;++i) cin>>l>>r,qry[i] = {l,r,i};
    
    roll_back_mo();
    
    for(int i = 1;i <= q;++i) cout<<ans[i]<<endl;
    
    return 0;
}