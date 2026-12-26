
#include <bits/stdc++.h>
#define int long long
using namespace std;

signed main() {
    for(int i = 1; i <= 5; i++) {
        cout << "id: " << i << endl;
        system("gen.exe > tem.in");
        string s = "P13274.exe < tem.in > tem";
        s += to_string(i);
        s += ".out";
        system(s.c_str());
        // if(system("cf tem.out tem.ans")) cout;
        _sleep(1000);
    }
    return 0;
}
