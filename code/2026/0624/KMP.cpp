#include <bits/stdc++.h>
using namespace std;
#define int long long

const int MAX = 2e6 + 5;
int pi[MAX];
void get_prefix(string s, int *pi) {
    for(int i = 1; s[i]; i++) {
        int len = pi[i - 1]; // 找到最大可能 border
        while(len && s[i] != s[len]) len = pi[len - 1]; // 匹配失败就找 border 的 border 直至为 0
        pi[i] = len + (s[i] == s[len]); // 储存新的前缀数组
    }
} // 下标从 0 开始，前缀数组存储的是长度，因此需要对应到字符串时需 -1

signed main() {
    string s1, s2; cin >> s1 >> s2;
    string s = s2 + '#' + s1;
    get_prefix(s, pi);
    for(int i = s2.size() + 1, j = 1; i < s.size(); i++, j++)
        if(pi[i] == s2.size()) cout << j - s2.size() + 1 << endl;
    for(int i = 0; i < s2.size(); i++)
        cout << pi[i] << ' ';
    return 0;
}