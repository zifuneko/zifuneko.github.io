#include<bits/stdc++.h>
using namespace std;

const int MAX = 1e5+5;
const int INF = 0x3f3f3f3f;
int n, c = 0, v[MAX], f[MAX];
int main()
{
    freopen("P1282_4.in", "r", stdin);
    cin >> n;
    for(int i=1; i<=n; i++)
    {
        int a, b; cin >> a >> b;
        v[i] = a-b;
        c += v[i];
    }
    
    memset(f, 0x7f, sizeof(f));
    f[0] = c;
    for(int i=1; i<=n; i++)
        for(int j=i; j>=1; j--)
            if(abs(f[j]) > abs(f[j-1] - 2 * v[i]) && f[j-1] != INF)
                f[j] = f[j-1] - 2 * v[i];

    int minn = 0x3f3f3f3f, num = 0;
    for(int i=0; i<=n; i++)
        if(abs(f[i]) < minn)
            minn = abs(f[i]), num = i;
    cout << num << endl;

    return 0;
}