#include<bits/stdc++.h>
using namespace std;
int a[5005][5005];
int sum[5005][5005];
int main(){
	int n,m;
	cin>>n>>m;
	for(int i=1;i<=n;i++){
		for(int j=1;j<=m;j++){
			cin>>a[i][j]; 
		}
	}
	for(int i=1;i<=n;i++){
		for(int j=1;j<=m;j++){
			sum[i][j]=a[i][j]+sum[i-1][j]+sum[i][j-1]-sum[i-1][j-1];
		}
	}
	int mx=0,idx=0;
	for(int i=1;i<=n;i++){
		for(int j=1;j<=m;j++){
			for(int k=1;k<=min(n,m);k++){
				int x = i+k-1,y = j+k-1;
				int ans=sum[x][y]-sum[i-1][y]-sum[x][j-1]+sum[i-1][j-1];
				if(ans==k*k&&ans>mx){
					mx=ans;
					idx=k;
				}
			}
		}
	}
	cout<<idx;
	return 0;
}
