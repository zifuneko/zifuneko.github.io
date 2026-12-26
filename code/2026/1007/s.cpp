
#include<bits/stdc++.h>
using namespace std;
#define mid ((l + r) >> 1)
#define int long long

const int N = 3e5 + 10;
int n, Q, c[N], ans[N];
struct line { int x, y, w, op, id; };
vector<line> ev, tmp;
void update(int x, int k) { for(; x <= n + 5; x += x&-x) c[x] += k; }
int query(int x) { int res = 0; while(x) res += c[x], x -= x&-x; return res;}
void cdq_sort(int l, int r) {
    if(l >= r) return;
    cdq_sort(l, mid);
    cdq_sort(mid + 1, r);
    int i = l;
    for(int j = mid + 1; j<= r; j++) {
        while(i <= mid && ev[i].x <= ev[j].x) {
            if(ev[i].op == 0) update(ev[i].y, ev[i].w); i++;
        } if(ev[j].op == 1) ans[ev[j].id] += query(ev[j].y);
    }
    for(int k = l; k < i; k++)
        if(ev[k].op == 0) update(ev[k].y, -ev[k].w);

    int p = l, q = mid + 1, t = l;
    while(p <= mid && q <= r)
        tmp[t++] = (ev[p].x <= ev[q].x ? ev[p++] : ev[q++]);
    while(p <= mid) tmp[t++] = ev[p++];
    while(q <= r) tmp[t++] = ev[q++];
    for(int k = l; k <= r; k++) ev[k] = tmp[k];
}

signed main() {
    cin.tie(nullptr)->ios::sync_with_stdio(false);
    cin >> n >> Q;
    string s; cin >> s;
    set<int> st;
    st.insert(0); st.insert(n + 1);
    vector<char> on(n + 2, 0);
    for(int i = 1; i <= n; i++) {
        on[i] = (s[i - 1] == '1');
        if(!on[i]) st.insert(i);
    }
    auto add = [&](int x1, int x2, int y1, int y2, int w) {
        ev.push_back({x1, y1, w, 0, -1});
        ev.push_back({x2 + 1, y1, -w, 0, -1});
        ev.push_back({x1, y2 + 1, -w, 0, -1});
        ev.push_back({x2 + 1, y2 + 1,  w, 0, -1});
    };
    vector<int> qt; vector<char> qc;
    int qid = 0;
    for(int t = 1; t <= Q; t++) {
        string op; cin >> op;
        if(op == "toggle") {
            int i; cin >> i;
            if(on[i]) {
                auto it = st.lower_bound(i);
                int r = *it, p = *prev(it);
                add(p + 1, i, i + 1, r, t); 
                st.insert(i);
            } else {
                auto it = st.lower_bound(i);
                int r = *next(it), p = *prev(it);
                add(p + 1, i, i + 1, r, -t);
                st.erase(it);
            } on[i] ^= 1;
        } else {
            int a, b; cin >> a >> b;
            bool c = (*st.lower_bound(a) >= b);
            qc.push_back(c);
            qt.push_back(t);
            ev.push_back({a, b, 0, 1, qid++});
        }
    }
    tmp.assign(ev.size(), {0, 0, 0, 0, 0});
    if(!ev.empty()) cdq_sort(0, ev.size() - 1);
    for(int k = 0; k < qid; k++)
        cout << (qc[k] ? qt[k] + ans[k] : ans[k]) << '\n';
    return 0;
}