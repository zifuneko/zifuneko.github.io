#include<bits/stdc++.h>
using namespace std;
double d=(1+sqrt(5))/2;
signed main(){
	int a,b;
	cin>>a>>b;
	if(a>b)swap(a,b);
	int t=b-a;
	if(int((double)t*d)==a)cout<<0;
	else cout<<1;
	return 0;
}
