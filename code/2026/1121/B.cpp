#include<bits/stdc++.h>
using namespace std;
#define int long long
const int N = 1e5 + 5;

int q[N];
struct Node { 
    int id, w; 
    bool operator< (const Node& a) const { return q[id] > q[a.id]; }
};

signed main() {
    int T; cin >> T;
    while(T--) {
        int n, s, t, ans = 0, ext = 0, flag = 0;
        priority_queue<Node> pq;
        cin >> n >> s >> t;
        vector<int> l(n + 1), r(n + 1);
        for(int i = 1; i <= n; i++) cin >> q[i];
        for(int i = 1; i <= n; i++) cin >> l[i] >> r[i];
        
        ext += s;
        for(int i = 1; i <= n; i++) {
            int rem = r[i] - l[i];
            if(ext < l[i]) {
                int fg = 0;
                while(!pq.empty()) {
                    auto [id, w] = pq.top(); pq.pop();
                    ext += w; ans -= q[id] * w;
                    if(ext >= l[i]) {
                        fg = 1;
                        ans += l[i] * q[i];
                        ext -= l[i];
                        if(ext) ans += ext * q[id], pq.push({id, ext}), ext = 0;
                        break;
                    } 
                }
                if(fg == 0) { flag = 1; break; }
            } else {
                ans += l[i] * q[i];
                ext -= l[i];
            }

            if(rem >= ext) {
                pq.push({i, ext});
                ans += ext * q[i];
                rem -= ext;
                ext = 0;
            } else {
                pq.push({i, rem});
                ans += rem * q[i];
                ext -= rem;
                rem = 0;
            }

            while(!pq.empty() && rem && q[i] > q[pq.top().id]) {
                auto [id, w] = pq.top(); pq.pop();
                ext += w;
                ans -= w * q[id];
                if(ext >= rem) {
                    ans += rem * q[i];
                    ext -= rem;
                    pq.push({i, rem});
                    if(ext)
                        ans += ext * q[id],
                        pq.push({id, ext});
                    ext = 0;
                    break;
                }
            }
            if(rem && ext) {
                ans += ext * q[i];
                pq.push({i, ext});
                rem -= ext;
                ext = 0;
            }
            ext += t;
        }
        if(flag == 1) cout << "Bansakutsukita!" << '\n';
        else cout << ans << '\n';
    }
    return 0;
}