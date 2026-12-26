
#include <bits/stdc++.h>
#define int long long
using namespace std;

int get(char c) {
    if(c == 'a' || c == 'b' || c == 'c') return 2;
    if(c == 'd' || c == 'e' || c == 'f') return 3;
    if(c == 'g' || c == 'h' || c == 'i') return 4;
    if(c == 'j' || c == 'k' || c == 'l') return 5;
    if(c == 'm' || c == 'n' || c == 'o') return 6;
    if(c == 'p' || c == 'q' || c == 'r' || c == 's') return 7;
    if(c == 't' || c == 'u' || c == 'v') return 8;
    if(c == 'w' || c == 'x' || c == 'y' || c == 'z') return 9;
    return 0;
}

signed main() {
    int N; cin >> N;
    while (N--) {
        string s; cin >> s;
        cout << get(s[0]);
    }
    return 0;
}