#include <bits/stdc++.h>
using namespace std;

bool isLeap(int y) {
    if(y % 400 == 0) return true;
    if(y % 100 == 0) return false;
    if(y % 4 == 0) return true;
    return false;
}

int daysInMonth(int y, int m) {
    if(m == 2) return isLeap(y) ? 29 : 28;
    if(m == 4 || m == 6 || m == 9 || m == 11) return 30;
    return 31;
}

bool ok(int y, int m, int d) {
    string s = to_string(y) + to_string(m) + to_string(d);
    int cnt[10] = {0};
    for(char c : s) cnt[c - '0']++;

    int target = -1;
    for(int i = 0; i < 10; i++) {
        if(cnt[i]) {
            if(target == -1) target = cnt[i];
            else if(cnt[i] != target) return false;
        }
    }
    return true;
}

int main() {
    int ans = 0;

    for(int y = 2239; y <= 9876; y++) {
        for(int m = 1; m <= 12; m++) {
            int dmax = daysInMonth(y, m);
            for(int d = 1; d <= dmax; d++) {

                // 起点限制
                if(y == 2239 && (m < 9 || (m == 9 && d < 9))) continue;

                // 终点限制
                if(y == 9876 && (m > 1 || (m == 1 && d > 1))) continue;

                if(ok(y, m, d)) ans++;
            }
        }
    }

    cout << ans << endl;
    return 0;
}