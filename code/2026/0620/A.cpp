
#include<bits/stdc++.h>
using namespace std;
#define int long long

class Node {
public:
    double val; int id;
};
signed main()
{
    int T; cin >> T;
    while(T--) {
        double a, b, c, x, y, z;
        cin >> a >> b >> c >> x >> y >> z;
        vector<Node> f(3);
        f[0] = {a / x, 1};
        f[1] = {b / y, 2};
        f[2] = {c / z, 3};
        sort(f.begin(), f.end(), [](Node aa, Node bb) {
            if(aa.val != bb.val) return aa.val > bb.val;
            else return aa.id < bb.id;
        });
        cout << f[0].id << endl;
    }
    return 0;
}