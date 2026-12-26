#include <bits/stdc++.h>
using namespace std;

// op = 0 更新点（二维差分角点），权值 w；op = 1 查询点，编号 id
struct Ev { int x, y, w, op, id; };

int n, q;
vector<Ev> ev, tmp;
vector<long long> bit, ans;

void bitAdd(int i, long long v) {
    for (; i < (int)bit.size(); i += i & -i) bit[i] += v;
}
long long bitSum(int i) {
    long long s = 0;
    for (; i > 0; i -= i & -i) s += bit[i];
    return s;
}

// 进入时 ev[l..r] 按时间有序，返回时按 x 非降归并
void cdq(int l, int r) {
    if (l >= r) return;
    int m = (l + r) >> 1;
    cdq(l, m);
    cdq(m + 1, r);

    // —— 跨半：一根从左到右的扫描线 ——
    int i = l;
    for (int j = m + 1; j <= r; ++j) {
        while (i <= m && ev[i].x <= ev[j].x) {       // x 相等：更新先激活
            if (ev[i].op == 0) bitAdd(ev[i].y, ev[i].w);
            ++i;
        }
        if (ev[j].op == 1) ans[ev[j].id] += bitSum(ev[j].y);
    }
    for (int k = l; k < i; ++k)                      // 回滚 BIT
        if (ev[k].op == 0) bitAdd(ev[k].y, -(long long)ev[k].w);

    // —— 按 x 稳定归并，供上层扫描 ——
    int p = l, q2 = m + 1, t = l;
    while (p <= m && q2 <= r)
        tmp[t++] = (ev[p].x <= ev[q2].x) ? ev[p++] : ev[q2++];
    while (p <= m) tmp[t++] = ev[p++];
    while (q2 <= r) tmp[t++] = ev[q2++];
    for (int k = l; k <= r; ++k) ev[k] = tmp[k];
}

int main() {
    ios::sync_with_stdio(false);
    cin.tie(nullptr);
    cin >> n >> q;
    string s; cin >> s;

    set<int> st;                       // 熄灭的路灯 + 哨兵
    st.insert(0); st.insert(n + 1);
    vector<char> on(n + 2, 0);
    for (int i = 1; i <= n; ++i) {
        on[i] = (s[i - 1] == '1');
        if (!on[i]) st.insert(i);
    }

    vector<long long> qtime;
    vector<char> qconn;
    int qid = 0;

    // 矩形 [x1,x2] × [y1,y2] 加 w：标准二维前缀差分四点
    auto addRect = [&](int x1, int x2, int y1, int y2, int w) {
        ev.push_back({x1,     y1,      w, 0, -1});
        ev.push_back({x2 + 1, y1,     -w, 0, -1});
        ev.push_back({x1,     y2 + 1, -w, 0, -1});
        ev.push_back({x2 + 1, y2 + 1,  w, 0, -1});
    };

    for (int t = 1; t <= q; ++t) {
        string op; cin >> op;
        if (op == "toggle") {
            int i; cin >> i;
            if (on[i]) {                 // 亮 -> 灭：分裂 +t
                auto it = st.lower_bound(i);
                int r = *it, p = *prev(it);
                addRect(p + 1, i, i + 1, r, t);
                st.insert(i);
            } else {                     // 灭 -> 亮：合并 -t
                auto it = st.lower_bound(i);
                int r = *next(it), p = *prev(it);
                addRect(p + 1, i, i + 1, r, -t);
                st.erase(it);
            }
            on[i] ^= 1;
        } else {
            int a, b; cin >> a >> b;
            bool conn = (*st.lower_bound(a) >= b);
            qconn.push_back(conn);
            qtime.push_back(t);
            ev.push_back({a, b, 0, 1, qid++});
        }
    }

    ans.assign(qid, 0);
    tmp.assign(ev.size(), {0,0,0,0,0});
    bit.assign(n + 5, 0);               // 外角点坐标最大 n+2
    if (!ev.empty()) cdq(0, (int)ev.size() - 1);

    for (int k = 0; k < qid; ++k)
        cout << (qconn[k] ? qtime[k] + ans[k] : ans[k]) << '\n';
    return 0;
}
