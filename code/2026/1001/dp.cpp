
#include<bits/stdc++.h>
using namespace std;
#define int long long

signed main() {
    for(int i = 1; 1; i++) {
        cout << "No." << i << "\n";
        system("./gen > gen.out");
        system("./power < gen.out > power.out");
        system("./checkfp < gen.out > checkfp.out");
        if(system("diff power.out checkfp.out")) {
            cout << "GG";
            return 0;
        }
    }
    return 0;
}