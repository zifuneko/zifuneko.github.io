#include <bits/stdc++.h>
#define int long long
using namespace std;

const int MAX = 1.1e7 + 5;
int d[2 * MAX];

void manacher(string t, int *d) {
    // 统一处理奇长偶长回文："(#x#x#x#x#x#)"
    string s = "(#"; for(char c : t) s += c, s += '#'; s += ')';
    for(int i = 1, l = 0, r = -1; i < s.size() - 1; i++) {
        // 该点是否在区间 [l, r] 内？不在将长度设为 1 尝试暴力扩展（如果连 1 都不可以到时候会减去成 0 的）；在则找 i 节点在区间内的镜像节点的回文值，但是该节点的镜像值可能会超出当前区间，取最小值然后暴力扩展。
        int len = (i > r) ? 1 : min(d[r + l - i], r - i + 1);
        while(s[i - len] == s[i + len]) len++; // 暴力扩展，两端哨兵保证不会下标越界
        d[i] = --len; // 由于 len 是现在该尝试判断回文的地方（已经失败了），因此会多探一步，真正成立的回文值比 len 小 1
        if(r < i + len) r = i + len, l = i - len; // 如果区间变大，更新区间
    } // d[i] 为改造后字符串的回文半径，该值正好等于原字符串回文子串的长度
}