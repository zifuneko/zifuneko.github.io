
#include<bits/stdc++.h>
using namespace std;

const int N = 1e4;
int h[N + 5];
int main() {
    int L, H, R;
    while(scanf("%d%d%d", &L, &H, &R) != EOF) {
        for(int i = L; i < R; i++)
            h[i] = max(h[i], H);
    }
    for(int i = 1, x = 0; i <= N; i++)
        if(h[i] != x) x = h[i], cout << i << ' ' << h[i] << ' ';
    return 0;
}