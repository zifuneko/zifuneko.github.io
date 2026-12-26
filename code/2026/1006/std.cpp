#include <bits/stdc++.h>
#define int unsigned
#define re register
using namespace std;
inline int read(){
	int s = 0,f = 1;char c = getchar();
	while (!isdigit(c)){if (c == '-')f = -1;c = getchar();}
	while (isdigit(c)){s = (s << 3) + (s << 1) + (c ^ 48);c = getchar();}
	return s*f;
}
const int N = 1e6 + 5;
int n,m;
struct node{
	int id,l;
};
vector<node> vec[N];
int a[N],b[N],c[N];
int val[N],timer[N],t,add[N];
//这里的 s[i] = val[i] + 时间 * add[N];
//val[i] 的定义有点抽象，这里可以理解为辅助得出 s 的一个数组。也就是加上增加量之前的 s。
int ans[5 * N];
int solve(int j){
	return val[j] + (t - timer[j]) * add[j];
}
int gcd(int x,int y){
	if (y == 0)
	    return x;
	return gcd(y,x%y);
}
signed main()
{
	std::ios::sync_with_stdio(false);
	std::cin.tie(nullptr);
    n = read();m = read();
    for (re int i=1;i<=n;++i)a[i] = read();
    for (re int i=1;i<=n;++i)b[i] = read();
    for (re int i=1;i<=n;++i)c[i] = read();
    for (re int i=1,l,r;i<=m;++i){
    	l = read(); r = read();
    	vec[r].push_back((node){i,l});
	}
	for (re int i=1;i<=n;++i){
		int p = i-1;
		while (p != 0){
			int a1 = a[p] & a[p+1];
			int b1 = b[p] | b[p+1];
			int c1 = gcd(c[p],c[p+1]);
			if (a1 == a[p] && b1 == b[p] && c1 == c[p])
	    		break;
			a[p] = a1,b[p] = b1,c[p] = c1;
			p--;
		}
		val[i] = solve(i-1);
        //s[i] = s[i-1] + add[i];显然先把 s[i-1] 赋值，因为后赋值会额外计算一个 add[i-1] 
		for (re int j=p+1;j<=i;++j){
			val[j] = solve(j);
			add[j] = add[j-1] + a[j] * b[j] * c[j];
			timer[j] = t;
		}
		++t;//因为前面更新的是 t-1,所以时间增加放在这里
		for (node k:vec[i])
		    ans[k.id] = solve(i) - solve(k.l - 1);
	}
	for (re int i=1;i<=m;++i)
	    std::cout << ans[i] << '\n';
	return 0;
}

