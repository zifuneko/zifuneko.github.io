#include <bits/stdc++.h>
using namespace std;

unordered_map<string, long long> mass = {
    {"H", 2}, {"He", 8}, {"Li", 14}, {"Be", 18}, {"B", 22},
    {"C", 24}, {"N", 28}, {"O", 32}, {"F", 38}, {"Ne", 40},
    {"Na", 46}, {"Mg", 48}, {"Al", 54}, {"Si", 56}, {"P", 62},
    {"S", 64}, {"Cl", 71}, {"Ar", 80}, {"K", 78}, {"Ca", 80},
    {"Zn", 130}, {"Fe", 112}, {"Sn", 238}, {"Pb", 414},
    {"Cu", 128}, {"Hg", 402}, {"Ag", 216}, {"Pt", 390},
    {"Au", 394}, {"Mn", 112}, {"Ba", 274}, {"I", 254}
};

string s;
int n;

long long solve(int l, int r) {
    long long sum = 0;
    for (int i = l; i < r; ) {
        long long coef = 0;
        int start = i;
        while (i < r && isdigit(s[i])) {
            coef = coef * 10 + (s[i] - '0');
            i++;
        }
        if (coef == 0) coef = 1;

        if (s[i] == '(' || s[i] == '[') {
            char open = s[i];
            char close = (open == '(' ? ')' : ']');
            int dep = 1;
            int j = i + 1;
            while (j < r && dep) {
                if (s[j] == open) dep++;
                else if (s[j] == close) dep--;
                j++;
            }
            long long inside = solve(i + 1, j - 1);

            // 括号后的系数
            long long mul = 0;
            int k = j;
            while (k < r && isdigit(s[k])) {
                mul = mul * 10 + (s[k] - '0');
                k++;
            }
            if (mul == 0) mul = 1;

            sum += coef * inside * mul;
            i = k;
        }
        else {
            // 元素
            string e;
            e += s[i++];           // 大写
            if (i < r && islower(s[i]))
                e += s[i++];

            // 元素后的系数
            long long mul = 0;
            while (i < r && isdigit(s[i])) {
                mul = mul * 10 + (s[i] - '0');
                i++;
            }
            if (mul == 0) mul = 1;

            sum += coef * mass[e] * mul;
        }
    }
    return sum;
}

char sw[6];
char s1[6];
int main() 
{
    for(int i=10; i<=50; i++)
    {
        sw[0] = i/10 + '0';
        sw[1] = i%10 + '0';
        sw[2] = '.';
        sw[3] = 'i';
        sw[4] = 'n';
        s1[0] = i/10 + '0';
        s1[1] = i%10 + '0';
        s1[2] = '.';
        s1[3] = 'o';
        s1[4] = 'u';
        s1[5] = 't';
        // cerr << 1e-9 << ' ' << s << ' ' << s1 << endl;
        freopen(sw, "r", stdin);
        freopen(s1, "w", stdout);
    

        int T;
        cin >> T;
        while (T--) {
            cin >> s;
            n = s.size();

            // 特判：最外层前缀系数
            int pos = 0;
            long long outer = 0;
            while (pos < n && isdigit(s[pos])) {
                outer = outer * 10 + (s[pos] - '0');
                pos++;
            }
            if (outer == 0) outer = 1;

            long long ans2 = solve(pos, n) * outer;

            if (ans2 % 2 == 0)
                cout << ans2 / 2 << '\n';
            else
                cout << ans2 / 2 << ".5\n";
        }
    }
    return 0;
}
