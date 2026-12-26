
#include<bits/stdc++.h>
using namespace std;

namespace zifu {
#define int long long
const int MAX = 2e5 + 5;
struct Query { int l, r, id; } q[MAX];
int n, m, val[MAX], len, ans[MAX], num[MAX], sum;

bool cmp(Query a, Query b) {
    if(a.l / len != b.l / len) return a.l / len < b.l / len;
    return a.r < b.r;
}
void add(int u)
void mo() {
    sort(q + 1, q + m + 1, cmp);
    int l = 1, r = 0;
    for(int i = 1; i <= m; i++) {
        while(l < q[i].l)
    }

}

void main() {
    cin >> n >> m;
    for(int i = 1; i <= n; i++) cin >> val[i];
    for(int i = 1; i <= m; i++)
        cin >> q[i].l >> q[i].r, q[i].id = i;
    len = sqrt(n);
}

}


int main()
{
    
}