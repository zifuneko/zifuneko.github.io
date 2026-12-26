#include <bits/stdc++.h>
using namespace std;
using int64 = long long;

/*
  所有相对摩尔质量统一 *2 存储
*/
unordered_map<string, int64> mass = {
    {"H", 2}, {"He", 8}, {"Li", 14}, {"Be", 18}, {"B", 22},
    {"C", 24}, {"N", 28}, {"O", 32}, {"F", 38}, {"Ne", 40},
    {"Na", 46}, {"Mg", 48}, {"Al", 54}, {"Si", 56}, {"P", 62},
    {"S", 64}, {"Cl", 71}, {"Ar", 80}, {"K", 78}, {"Ca", 80},
    {"Zn", 130}, {"Fe", 112}, {"Sn", 238}, {"Pb", 414},
    {"Cu", 128}, {"Hg", 402}, {"Ag", 216}, {"Pt", 390},
    {"Au", 394}, {"Mn", 112}, {"Ba", 274}, {"I", 254}
};

char s[6];
char s1[6];
int main() {
for(int i=10; i<=50; i++)
{
        s[0] = i/10 + '0';
        s[1] = i%10 + '0';
        s[2] = '.';
        s[3] = 'i';
        s[4] = 'n';
        s1[0] = i/10 + '0';
        s1[1] = i%10 + '0';
        s1[2] = '.';
        s1[3] = 'o';
        s1[4] = 'u';
        s1[5] = 't';
        // cerr << 1e-9 << ' ' << s << ' ' << s1 << endl;
        freopen(s, "r", stdin);
        freopen(s1, "w", stdout);
    ios::sync_with_stdio(false);
    cin.tie(nullptr);

    int T;
    cin >> T;
    while (T--) {
        string s;
        cin >> s;

        stack<int64> st;
        st.push(0);  // 最外层

        int n = s.size();
        for (int i = 0; i < n; ) {
            if (isdigit(s[i])) {
                // 整体前缀系数（只可能在最外层起始）
                int64 num = 0;
                while (i < n && isdigit(s[i])) {
                    num = num * 10 + (s[i] - '0');
                    i++;
                }
                st.top() *= num;
            }
            else if (s[i] == '(' || s[i] == '[') {
                st.push(0);
                i++;
            }
            else if (s[i] == ')' || s[i] == ']') {
                int64 cur = st.top();
                st.pop();
                i++;

                int64 num = 0;
                while (i < n && isdigit(s[i])) {
                    num = num * 10 + (s[i] - '0');
                    i++;
                }
                if (num == 0) num = 1;
                st.top() += cur * num;
            }
            else {
                // 解析元素名
                string elem;
                elem += s[i++];  // 大写
                if (i < n && islower(s[i])) {
                    elem += s[i++];
                }

                int64 num = 0;
                while (i < n && isdigit(s[i])) {
                    num = num * 10 + (s[i] - '0');
                    i++;
                }
                if (num == 0) num = 1;

                st.top() += mass[elem] * num;
            }
        }

        int64 ans2 = st.top();  // *2 后的结果

        if (ans2 % 2 == 0)
            cout << ans2 / 2 << "\n";
        else
            cout << ans2 / 2 << ".5\n";
    }
    return 0;
}
}
