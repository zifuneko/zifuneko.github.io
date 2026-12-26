#include<bits/stdc++.h>
using namespace std;

const int MAX = 1e8 + 5;
vector<int> prime, pre;
bool nprime[MAX], vis[MAX];

void get(const int N = 1e8)
{
    pre.resize(N + 1);
    for(int i = 2; i <= N; i++) {
        if(!nprime[i]) prime.push_back(i), pre[i] = i;
        for(int p : prime)
            if(i * p <= N) {
                int k = i * p;
                nprime[k] = true;
                pre[k] = p;
                if(i % p == 0) break;
            } else break;
    }
}

int main()
{
    get();
    cin.tie(nullptr)->ios::sync_with_stdio(false);
    int T; cin >> T;
    while(T--) {
        int n; cin >> n;
        memset(vis, 0, sizeof vis);
        vector<int> a(n);
        for(int i = 0; i < n; i++) cin >> a[i];
        if(n == 2) { cout << "Yes" << endl; continue; }
        bool ans = true;
        for(int i : a) {
            vector<int> tmp;
            while(i != 1) tmp.push_back(pre[i]), i /= pre[i];
            for(int j : tmp) if(vis[j]) ans = false;
            for(int j : tmp) vis[j] = true;
        }
        cout << (ans ? "Yes" : "No") << endl;
    }
    return 0;
}