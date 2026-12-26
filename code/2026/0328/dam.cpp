#include <iostream>
using namespace std;

bool isLeap(int year) {
    if (year % 400 == 0) return true;
    if (year % 100 == 0) return false;
    if (year % 4 == 0) return true;
    return false;
}

bool isLovely(int year, int month, int day) {
    int cnt[10] = {0};
    
    // 年
    int y = year;
    while (y > 0) {
        cnt[y % 10]++;
        y /= 10;
    }
    
    // 月
    int m = month;
    while (m > 0) {
        cnt[m % 10]++;
        m /= 10;
    }
    
    // 日
    int d = day;
    while (d > 0) {
        cnt[d % 10]++;
        d /= 10;
    }
    
    int first = -1;
    for (int i = 0; i < 10; i++) {
        if (cnt[i] > 0) {
            if (first == -1) first = cnt[i];
            else if (cnt[i] != first) return false;
        }
    }
    return true;
}

int main() {
    int days[] = {0, 31, 28, 31, 30, 31, 30, 31, 31, 30, 31, 30, 31};
    int y = 2239, m = 9, d = 9;
    int ans = 0;
    
    while (!(y == 9876 && m == 1 && d == 1)) {
        if (isLovely(y, m, d)) ans++;
        d++;
        int limit = days[m];
        if (m == 2 && isLeap(y)) limit = 29;
        if (d > limit) {
            d = 1;
            m++;
            if (m > 12) {
                m = 1;
                y++;
            }
        }
        if (y == 9876 && m == 1 && d == 1) {
            if (isLovely(y, m, d)) ans++;
            break;
        }
    }
    
    cout << ans << endl;
    return 0;
}