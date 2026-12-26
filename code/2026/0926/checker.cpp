#include <bits/stdc++.h>
using namespace std;

void work(int T);

void init(int &x);
int slide(int x);
int cheat();
void complete();

static int T_expected;
static int group_done;
static bool inited;

static int n, g_idx, g_val;
static vector<int> a;
static int p, cnt;
static bool cheated;
static double min_score = 1.0;

void init(int &x) {
    if (inited) { fprintf(stderr, "init called twice\n"); exit(1); }
    if (group_done >= T_expected) { fprintf(stderr, "init called too many times\n"); exit(1); }
    if (!(cin >> n >> g_idx)) { fprintf(stderr, "failed to read n, g\n"); exit(1); }
    if (n < 1 || n > 200000) { fprintf(stderr, "invalid n\n"); exit(1); }
    if (g_idx < 0 || g_idx >= n) { fprintf(stderr, "invalid g\n"); exit(1); }
    a.resize(n);
    for (int i = 0; i < n; ++i) {
        if (!(cin >> a[i])) { fprintf(stderr, "failed to read a\n"); exit(1); }
    }
    for (int i = 1; i < n; ++i) {
        if (a[i] <= a[i-1]) { fprintf(stderr, "a not sorted\n"); exit(1); }
    }
    g_val = a[g_idx];
    x = g_val;
    p = 0;
    cnt = 0;
    cheated = false;
    inited = true;
}

int slide(int x) {
    if (!inited) { fprintf(stderr, "slide outside init/complete\n"); exit(1); }
    p = ((p + x) % n + n) % n;
    ++cnt;
    return a[p];
}

int cheat() {
    if (!inited) { fprintf(stderr, "cheat outside init/complete\n"); exit(1); }
    cheated = true;
    return n;
}

void complete() {
    if (!inited) { fprintf(stderr, "complete without init\n"); exit(1); }
    inited = false;
    ++group_done;
    if (a[p] != g_val) { min_score = 0.0; return; }
    double score;
    if (cnt <= 40)          score = 1.0;
    else if (cnt <= 1000)   score = 0.5;
    else if (cnt <= 200000) score = 0.2;
    else                    score = 0.0;
    if (cheated) score *= 0.3;
    min_score = min(min_score, score);
}

int main() {
    ios::sync_with_stdio(false);
    cin.tie(nullptr);
    if (!(cin >> T_expected)) { fprintf(stderr, "failed to read T\n"); return 1; }
    if (T_expected < 1) { fprintf(stderr, "invalid T\n"); return 1; }
    group_done = 0;
    inited = false;
    work(T_expected);
    if (group_done != T_expected) {
        fprintf(stderr, "only %d of %d groups done\n", group_done, T_expected);
        return 1;
    }
    cout << fixed << setprecision(3);
    cout << "Score: " << min_score << endl;
    return 0;
}