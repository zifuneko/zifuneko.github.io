#include <iostream>
#include <string>
#include <vector>
using namespace std;

bool isLeap(int y) {
    if (y % 400 == 0) return true;
    if (y % 100 == 0) return false;
    if (y % 4 == 0) return true;
    return false;
}

bool isLovely(const string &s) {
    int cnt[10] = {0};
    for (char c : s) {
        cnt[c - '0']++;
    }
    int first = -1;
    for (int d = 0; d < 10; d++) {
        if (cnt[d] > 0) {
            if (first == -1) first = cnt[d];
            else if (cnt[d] != first) return false;
        }
    }
    return true;
}

int main() {
    const int monthDays[] = {31, 28, 31, 30, 31, 30, 31, 31, 30, 31, 30, 31};

    long long total = 0;
    for (int y = 2239; y <= 9876; y++) {
        for (int m = 1; m <= 12; m++) {
            int maxDay = monthDays[m - 1];
            if (m == 2 && isLeap(y)) maxDay = 29;

            for (int d = 1; d <= maxDay; d++) {
                string s = to_string(y) + to_string(m) + to_string(d);
                if (isLovely(s)) {
                    total++;
                }
            }
        }
    }

    cout << total % 2381471 << endl;
    return 0;
}