#include<bits/stdc++.h>
using namespace std;

int n;
struct doge{
	int prices,time;
}sale[100005];

struct edge{
	int work,price,t;
}arr[100005];
bool vis[100005] = {0}; 

int main()
{
	cin >> n;
	int s=0;
	int ans = 0;
	int start=0;
	for(int i=0;i<n;i++)
	{
		cin >> arr[i].work >> arr[i].price >> arr[i].t;
	}

	for(int i=0;i<n;i++)
	{
		while(start < s && arr[i].t - sale[start].time > 45) start++;
		if(arr[i].work == 0) 
		{
			sale[s].time = arr[i].t;
			sale[s].prices = arr[i].price;
			s ++;
			ans += arr[i].price; 
		}
		else if(arr[i].work == 1)
		{
			int flag = 0;
			for(int j=start; j<s; j++)
			{
				if(arr[i].t - sale[j].time <= 45)
				{
					if(arr[i].price <= sale[j].prices && vis[j] == 0)
					{
						flag = 1;
						vis[j] = 1;
						break;
					}
				}	
			}
			if(flag == 0) ans += arr[i].price;
		} 
	} 
	cout<<ans<<endl;
	return 0;
}