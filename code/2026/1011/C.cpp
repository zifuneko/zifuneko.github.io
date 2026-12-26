
#include<bits/stdc++.h>
using namespace std;
#define int long long

const int N = 1e5 + 5;
int Log[N], flag = 0, ti = 0, C;
const int ot = 2e8;
void preLog(int n) {
    Log[2] = 1;
    for(int i = 3; i <= n; i++) Log[i] = Log[i / 2] + 1;
}


namespace pa {

const int N = 1e5 + 5;
int Log[N], flag = 0, ti = 0;
const int ot = 1e9;
void preLog(int n) {
    Log[2] = 1;
    for(int i = 3; i <= n; i++) Log[i] = Log[i / 2] + 1;
}

struct ST {
    int st[N][30];
    int best(int x, int y) { return max(x, y); }
    void init(int n, vector<int> a) {
        for(int i = 1; i <= n; i++) st[i][0] = a[i];
        for(int j = 1; (1 << j) <= n; j++)
            for(int i = 1; i + (1 << j) - 1 <= n; i++)
                st[i][j] = best(st[i][j - 1], st[i + (1 << (j - 1))][j - 1]);
    }
    int query(int l, int r) {
        int x = Log[r - l + 1];
        return best(st[l][x], st[r - (1 << x) + 1][x]);
    }
} sk;

void solve() {
    int n, K;
    cin >> n >> K;
    vector<int> p(n + 1);
    for(int i = 1; i <= n; i++) p[i] = i;
    do {
        int k = 0;
        for(int i = 1; i <= n; i++) {
            if(ti > ot) break;
            int l = 0;
            for(int j = i - 1; j >= 1; j--)  {
                ti++;
                if(p[j] > p[i]) {l = p[j]; break;}
            }
                
            int r = 0;
            for(int j = i + 1; j <= n; j++) {
                ti++;
                if(p[j] > p[i]) {r = p[j]; break;}
            }
            if(l && r) k = k + min(l, r); 
        } if(k == K) {
            for(int i = 1; i <= n; i++) cout << p[i] << ' ';
            cout << '\n';
            return;
        } if(ti > ot) break;
    } while(next_permutation(p.begin() + 1, p.end()));
    cout << -1 << '\n';
}
}

struct ST {
    int st[N][30];
    int best(int x, int y) { return max(x, y); }
    void init(int n, vector<int> a) {
        for(int i = 1; i <= n; i++) st[i][0] = a[i];
        for(int j = 1; (1 << j) <= n; j++)
            for(int i = 1; i + (1 << j) - 1 <= n; i++)
                st[i][j] = best(st[i][j - 1], st[i + (1 << (j - 1))][j - 1]);
    }
    int query(int l, int r) {
        int x = Log[r - l + 1];
        return best(st[l][x], st[r - (1 << x) + 1][x]);
    }
} sk;

map<pair<int, int>, vector<int>> mp;
void solve() {
    int n, K;
    cin >> n >> K;
    if(C == 1) { 
        if(mp.find({n, K}) != mp.end()) {
            vector<int> s = mp[{n, K}];
            for(int v : s) if(v) cout << v << ' ';
            cout << '\n';
        } else cout << "-1\n";
        return;
    }
    vector<int> p(n + 1);
    for(int i = 1; i <= n; i++) p[i] = i;
    do {
        int k = 0;
        for(int i = 1; i <= n; i++) {
            if(ti > ot) break;
            int l = 0;
            for(int j = i - 1; j >= 1; j--)  {
                ti++;
                if(p[j] > p[i]) {l = p[j]; break;}
            }
                
            int r = 0;
            for(int j = i + 1; j <= n; j++) {
                ti++;
                if(p[j] > p[i]) {r = p[j]; break;}
            }
            if(l && r) k = k + min(l, r); 
        } if(k == K) {
            for(int i = 1; i <= n; i++) cout << p[i] << ' ';
            cout << '\n';
            // mp[{n, K}] = p;
            return;
        } if(ti > ot) break;
    } while(next_permutation(p.begin() + 1, p.end()));
    // mp[{n, K}] = vector<int>();
    cout << -1 << '\n';
}

signed main() {
    cin.tie(nullptr)->ios::sync_with_stdio(false);
    int T; cin >> T >> C;
    // preLog(1e5);
    if(C == 1) {
        for(int n = 1; n <= 8; n++) {
            vector<int> p(n + 1);
            for(int i = 1; i <= n; i++) p[i] = i;
            do {
                int k = 0;
                for(int i = 1; i <= n; i++) {
                    if(ti > ot) break;
                    int l = 0;
                    for(int j = i - 1; j >= 1; j--)  {
                        if(p[j] > p[i]) {l = p[j]; break;}
                    }
                        
                    int r = 0;
                    for(int j = i + 1; j <= n; j++) {
                        if(p[j] > p[i]) {r = p[j]; break;}
                    }
                    if(l && r) k = k + min(l, r); 
                } if(mp.find({n, k}) == mp.end()) mp[{n, k}] = p;
            } while(next_permutation(p.begin() + 1, p.end()));
        }
    while(T--) {
        if(ti > ot) cout << "-1\n"; 
        else solve();
    }
    } else if(C == 2) {
    while(T--) {
        if(ti > ot) cout << "-1\n"; 
        else pa::solve();
    }
    } else {
    while(T--) {
        if(ti > ot) cout << "-1\n"; 
        else solve();
    }
    }
    return 0;
}