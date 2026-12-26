#include<bits/stdc++.h>
using namespace std;
bitset<1000008> fl;
int n,l,r,ans1=0,ans2=0,rm=0,lm = 0x3f3f3f3f;
signed main() {
	scanf("%d",&n);
	for(int i=1;i<=n;i++){
		scanf("%d%d",&l,&r);
        lm=min(lm, l);
		rm=r>rm?r:rm;
		for(int j=l;j<r;j++)
			fl[j]=1;
	}
	int sum1=0,sum2=0;
	for(int i=lm;i<rm;i++){
		if(fl[i]){
			sum1++;
			ans2=ans2>sum2?ans2:sum2;
			sum2=0;
		}else{
			sum2++;
			ans1=ans1>sum1?ans1:sum1;
			sum1=0;
		}
	}
    ans1 = max(ans1, sum1);
    ans2 = max(ans2, sum2);
    cout<<ans1<<' '<<ans2;
	return 0;
}
