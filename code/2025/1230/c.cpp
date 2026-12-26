#include <bits/stdc++.h>
#define int long long
using namespace std;

map<string, double> M = {
    {"H", 1},
    {"He", 4},
    {"Li", 7},
    {"Be", 9},
    {"B", 11},
    {"C", 12},
    {"N", 14},
    {"O", 16},
    {"F", 19},
    {"Ne", 20},
    {"Na", 23},
    {"Mg", 24},
    {"Al", 27},
    {"Si", 28},
    {"P", 31},
    {"S", 32},
    {"Cl", 35.5},
    {"Ar", 40},
    {"K", 39},
    {"Ca", 40},
    {"Zn", 65},
    {"Fe", 56},
    {"Sn", 119},
    {"Pb", 207},
    {"Cu", 64},
    {"Hg", 201},
    {"Ag", 108},
    {"Pt", 195},
    {"Au", 197},
    {"Mn", 56},
    {"Ba", 137},
    {"I", 127},
};

// 提取从 i 开始的数字，更新 i
int parseNumber(const string& s, int& i) {
    int num = 0;
    while (i < s.size() && isdigit(s[i])) {
        num = num * 10 + (s[i] - '0');
        i++;
    }
    return num;
}

double compute(const string& s) {
    int n = s.size();
    int i = 0;
    
    // 处理最前面的系数
    long long factor = 1;
    if (isdigit(s[0])) {
        factor = parseNumber(s, i);
    }
    
    stack<double> st; // 存储每一层括号前的累加和
    double cur_sum = 0;
    
    while (i < n) {
        if (isupper(s[i])) {
            // 取元素符号
            string elem;
            elem += s[i];
            i++;
            if (i < n && islower(s[i])) {
                elem += s[i];
                i++;
            }
            double mass = M[elem];
            
            // 取数量
            int cnt = 1;
            if (i < n && isdigit(s[i])) {
                cnt = parseNumber(s, i);
            }
            
            cur_sum += mass * cnt;
        }
        else if (s[i] == '(' || s[i] == '[') {
            st.push(cur_sum);
            cur_sum = 0;
            i++;
        }
        else if (s[i] == ')' || s[i] == ']') {
            i++;
            int cnt = 1;
            if (i < n && isdigit(s[i])) {
                cnt = parseNumber(s, i);
            }
            double inside_sum = cur_sum;
            cur_sum = st.top() + inside_sum * cnt;
            st.pop();
        }
        else {
            // 不应该出现
            i++;
        }
    }
    
    return cur_sum * factor;
}

char s[6];
char s1[6];
signed main() {
    ios::sync_with_stdio(false);
    cin.tie(nullptr);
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
        cerr << 1e-9 << ' ' << s << ' ' << s1 << endl;
        freopen(s, "r", stdin);
        freopen(s1, "w", stdout);
    
    int T;
    cin >> T;
    
    while (T--) {
        string s;
        cin >> s;
        
        double res = compute(s);
        
        // 判断是否为整数
        if (fabs(res - round(res)) < 1e-9) {
            cout << (long long)round(res) << '\n';
        } else {
            cout << fixed << setprecision(1) << res << '\n';
        }
    }
}
    return 0;
}
