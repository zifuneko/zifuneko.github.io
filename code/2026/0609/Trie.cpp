#include <bits/stdc++.h>
using namespace std;

const int MAX = 1e4 + 5;
const int N = 1e3 + 5;
struct Trie {
    int next[MAX][26]; // 当前节点走下一个子节点的编号
    int num[MAX]; // 记录以当前节点结尾的字符串有多少个
    int cnt; // 节点数
    void insert(string s) {
        int pos = 0; // 从根开始
        for (auto c : s) { // 遍历字符串
            if (next[pos][c - 'a'] == 0) // 如果当前节点没有这个字符的子节点
                next[pos][c - 'a'] = ++cnt; // 新建一个节点
            pos = next[pos][c - 'a']; // 走向子节点
        }
        ++num[pos]; // 以当前节点结尾的字符串个数 +1
    }
    int find(string s) {
        int pos = 0; // 从根开始
        for (auto c : s) // 遍历字符串
            // 如果走到这里没路了，说明这个字符串没出现过，返回 0
            if (next[pos][c - 'a'] == 0) return 0;
            // 继续向下走
            else pos = next[pos][c - 'a'];
        // 走到头返回这个字符串的出现次数
        return num[pos];
    }
}sk[N];

signed main()
{
    cin.tie(0)->ios::sync_with_stdio(false);
    int n;
    cin >> n; 
    for(int i = 1; i <= n; i ++) {
        int l; cin >> l;
        while(l--) {
            string s; cin >> s;
            sk[i].insert(s);
        }
    }
    int m; cin >> m;
    while(m--) {
        string s; cin >> s;
        for(int i = 1; i <= n; i ++)
            if(sk[i].find(s)) cout << i << ' ';
        cout << endl;
    }
    return 0;
}