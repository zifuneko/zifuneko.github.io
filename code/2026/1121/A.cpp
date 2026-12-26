#include<bits/stdc++.h>
using namespace std;

int main() {
    int x, y, w; cin >> w >> x >> y;
    cout << w * ( x + y + w + 3 ) - 3;
    return 0;
}