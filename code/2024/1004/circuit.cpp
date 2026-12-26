
#include<bits/stdc++.h>
using namespace std;

signed main()
{
    freopen("circuit.in", "r", stdin);
    freopen("circuit.out", "w", stdout);
    int n;
    cin >> n;
    if(n == 1)
    {
        int c, opt1, w1, opt2, w2;
        cin >> c >> opt1 >> w1 >> opt2 >> w2;
        if(c == 1)
        {
            if(w1 == 0 && w2 == 0) {cout << 1; return 0;}
            else if(w1 == 1 && w2 == 0) {cout << 2; return 0;}
            else if(w1 == 0 && w2 == 1) {cout << 2; return 0;}
            else if(w1 == 1 && w2 == 1) {cout << 3; return 0;}
        }
        else if(c == 0)
        {
            if(w1 == 0 && w2 == 0) {cout << 3; return 0;}
            else if(w1 == 1 && w2 == 0) {cout << 2; return 0;}
            else if(w1 == 0 && w2 == 1) {cout << 2; return 0;}
            else if(w1 == 1 && w2 == 1) {cout << 1; return 0;}
        }
    }
    else if(n == 2)
    {
        int c, opt1, w1, opt2, w2;
        cin >> c >> opt1 >> w1 >> opt2 >> w2;
        int ca, opta1, wa1, opta2, wa2;
        cin >> ca >> opta1 >> wa1 >> opta2 >> wa2;

        int ans = 0, l=0;
        if(ca == 1)
        {
            if(wa1 == 0 && wa2 == 0) {ans += 0; l=0;}
            else if(wa1 == 1 && wa2 == 0) {ans += 1; l=0;}
            else if(wa1 == 0 && wa2 == 1) {ans += 1; l=0;}
            else if(wa1 == 1 && wa2 == 1) {ans += 2; l=1;}
        }
        else if(ca == 0)
        {
            if(wa1 == 0 && wa2 == 0) {ans += 2; l=0;}
            else if(wa1 == 1 && wa2 == 0) {ans += 1; l=1;}
            else if(wa1 == 0 && wa2 == 1) {ans += 1; l=1;}
            else if(wa1 == 1 && wa2 == 1) {ans += 0; l=1;}
        }
        if(w2 == 2) swap(w1,w2), swap(opt1, opt2);
        if(c == 1 && w2 == 0) ans=0;
        else if(c == 0 && w2 == 1) ans=0;
        else if(c == 1)
        {
            if(l == 0 && w2 == 0) {ans += 1;}
            else if(l == 1 && w2 == 0) {ans += 2;}
            else if(l == 0 && w2 == 1) {ans += 2;}
            else if(l == 1 && w2 == 1) {ans += 3;}
        }
        else if(c == 0)
        {
            if(l == 0 && w2 == 0) {ans += 3;}
            else if(l == 1 && w2 == 0) {ans += 2;}
            else if(l == 0 && w2 == 1) {ans += 2;}
            else if(l == 1 && w2 == 1) {ans += 1;}
        }
        cout << ans;
    }
//    for(int i=1; i<=n; i++)
//    {
//        int c, opt1, w1, opt2, w2;
//        cin >> c >> opt1 >> w1 >> opt2 >> w2;
//
//    }
    return 0;
}
