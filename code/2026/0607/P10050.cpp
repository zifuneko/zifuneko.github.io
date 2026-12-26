#include<bits/stdc++.h>
using namespace std;

const int MAX = 3000 + 5;
int N, K, Q, in[MAX], a[MAX];
vector<int> G[MAX];
queue<int> q;
bool kahn(int n) {
    int cnt = 0;
    while(!q.empty()) {
        int u = q.front(); q.pop(); cnt++;;
        for(int v : G[u]) if(--in[v] == 0) q.push(v);
    }
    return cnt == n;
}

bool t[MAX];
bool check(int l, int r)
{
    int num = a[l];
    memset(in, 0, sizeof in);
    for(int i = 0; i <= K; i++) G[i].clear();
    for(int i = l + 1, j = 1; i <= r; i++, j++) {
        num = max(num, a[i]);
        if(a[i - 1] == a[i]) return false;
        if(j % 2 == 1) G[a[i - 1]].push_back(a[i]), in[a[i]]++;
        else G[a[i]].push_back(a[i - 1]), in[a[i - 1]]++;
    } 
    int tol = 0;
    for(int i = l; i <= r; i++) {
        tol += !t[a[i]];
        if(in[a[i]] == 0 && t[a[i]] == 0) q.push(a[i]);
        t[a[i]] = 1;
    }
    memset(t, 0, sizeof t);
    bool ans = kahn(tol);
    return ans;
}

int lr[MAX];
void init()
{
    for(int i = 1; i <= N; i++) 
    {
        int l = i, r = N;
        while(l < r) {
            int mid = (l + r + 1) >> 1;
            if(check(i, mid)) l = mid;
            else r = mid - 1;
        }
        lr[i] = l;
    }
}

signed main()
{
    cin.tie(nullptr)->ios::sync_with_stdio(false);
    cin >> N >> K >> Q;
    for(int i = 1; i <= N; i++) cin >> a[i];
    init();
    while(Q--) {
        int l, r; cin >> l >> r;
        if(lr[l] >= r) cout << "YES" << endl;
        else cout << "NO" << endl;
    }
    return 0;
}