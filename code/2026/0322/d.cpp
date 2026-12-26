#include<bits/stdc++.h>
#define int long long
using namespace std;

const int MAX = 1e6 + 5;
int d[MAX], len = 0;

void up(int id)
{
	if(id == 1) return;
	if(d[id] < d[id/2])
	{
		swap(d[id], d[id/2]);
		up(id/2);
	}
}

void down(int id)
{
	if(2*id > len) return;
	if(2*id == len)
	{
		swap(d[id], d[2*id]);
		return;
	}
	if(d[2*id] > d[2*id+1]) {
		swap(d[id], d[id*2+1]);
		down(d[id*2+1]);
	} else {
		swap(d[id], d[id*2]);
		down(d[id*2]);
	}
}

void push(int x)
{
	d[++len] = x;
	up(len);
}

int pop()
{
	int r=d[1];
	d[1] = d[len];
	len--;
	if(len > 1) down(1);
	return r;
}

void out()
{
	for(int i=1;i<=len;i++) cout << d[i] << ' ';
	cout << endl;
}

signed main()
{
	
	int n;
	cin >> n;

	for(int i=0;i<n;i++)
	{
		int op;
		cin >> op;
		if(op == 1)
		{
			int a;
			cin >> a;
			push(a);
		}
		else if(op == 2) cout << d[1] << endl;
		else if(op == 3) pop();
		
	}
	return 0;
}