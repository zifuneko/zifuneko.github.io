#include<bits/stdc++.h>
using namespace std;
#define int long long
ifstream fin("spasmodic6.in");
ofstream fout("spasmodic.out");

int mex(vector<int> v) {
    unordered_set<int> s(v.begin(), v.end());
    int res = 0; while (s.count(res)) res++;
    return res;
}

signed main() {
    int t = clock();
    int T; fin >> T;
    while(T--) {
        vector<int> cnt(26, 0);
        int n, k, maxs = 0, mins = 1e18, l = 0, r = 0; string s;
        fin >> n >> k >> s;
        for(; r < k; r++) cnt[s[r] - 'a']++;
        maxs = max(maxs, mex(cnt)); mins = min(mins, mex(cnt)); 
        for(; r < n; l++, r++) {
            cnt[s[l] - 'a']--, cnt[s[r] - 'a']++; 
            int res = mex(cnt);
            maxs = max(maxs, mex(cnt)); mins = min(mins, mex(cnt)); 
        }
        fout << maxs << ' ' << mins << '\n';
    }
    cout << (clock() - t) * 1.0 / CLOCKS_PER_SEC << " sec";
    return 0;
}