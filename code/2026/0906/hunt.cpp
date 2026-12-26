#include<bits/stdc++.h>
using namespace std;
#define int long long

ifstream fin("hunt.in");
ofstream fout("hunt.out");

const int N = 2e5 + 5;
struct Node { int x, y, z; };
vector<Node> s;
signed main() {
    int n, k; fin >> n >> k;
    for(int i = 1; i <= k; i++) {
        int x, y, z; fin >> x >> y >> z;
        s.push_back({x, y, z});
    }
    int maxs = 0, num = 0;
    for(int bit = 0; bit < (1 << n); bit++) {
        int res = 0;
        for(auto &[x, y, z] : s) if((bit & (1 << (x-1))) && !(bit & (1 << (y-1))) && !(bit & (1 << (z-1)))) res++;
        if(res == maxs) num++;
        if(res > maxs) num = 1, maxs = res;
    }
    fout << maxs << " " << num;
    return 0;
}