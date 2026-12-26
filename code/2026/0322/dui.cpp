#include<bits/stdc++.h>
#define int long long
using namespace std;

const int MAX = 1e6 + 5;
int heap[MAX], siz = 0;

void push(int val) { heap[++siz] = val; up(siz); }
void up(int x) {
	while(x > 1 && heap[x] < heap[x / 2])
		swap(heap[x], heap[x / 2]), x /= 2;
}
void down(int x) {
	while(x * 2 <= siz) {
		int t = x * 2;
		if(t + 1 <= siz && heap[t + 1] < heap[t]) t++;
		if(heap[t] >= heap[x]) break;
		swap(heap[x], heap[t]);
		x = t;
	}
}
void pop() {
	if(siz == 0) return;
	heap[1] = heap[siz--];
	if(siz > 0) down(1);
}

signed main() {
	
	int n; cin >> n;
	while(n--)
	{
		int op; cin >> op;
		if(op == 1) {
			int a; cin >> a;
			push(a);
		}
		else if(op == 2) cout << heap[1] << endl;
		else if(op == 3) pop();
		
	}
	return 0;
}