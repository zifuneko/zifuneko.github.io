#include <iostream>
using namespace std;

bool isLeap(int year) {
    if (year % 400 == 0) return true;
    if (year % 100 == 0) return false;
    if (year % 4 == 0) return true;
    return false;
}

bool isLovely(int year, int month, int day) {
    int count[10] = {0};
    
    // 年
    int y = year;
    while (y > 0) {
        count[y % 10]++;
        y /= 10;
    }
    
    // 月
    int m = month;
    if (m < 10) {
        count[0]++;  // 前导0? 不对，月是01~12时，若数字<10，只有一位，不会有前导0？我们连接年月日时要看string表示，月如"01"需要前导0，所以不管月是1还是01，都必须有1个0，但我们不能根据数字添加0，应该用字符串合并
    }
    // 更稳妥的方法是：用字符串拼接年月日再统计
    // 但这里直接拆分开，注意月和日的两位形式：
    
    // 月：两位数
    if (month < 10) {
        count[0]++;  // 十位是0
        count[month]++; // 个位
    } else {
        count[month / 10]++;
        count[month % 10]++;
    }
    
    // 日：两位数
    if (day < 10) {
        count[0]++;  // 十位是0
        count[day]++; // 个位
    } else {
        count[day / 10]++;
        count[day % 10]++;
    }
    
    int firstFreq = -1;
    for (int d = 0; d <= 9; d++) {
        if (count[d] > 0) {
            if (firstFreq == -1) firstFreq = count[d];
            else if (count[d] != firstFreq) return false;
        }
    }
    return true;
}

int main() {
    int daysInMonth[] = {0, 31, 28, 31, 30, 31, 30, 31, 31, 30, 31, 30, 31};
    
    int y = 2239, m = 9, d = 9;
    int cnt = 0;
    
    while (!(y == 9876 && m == 1 && d == 1)) {
        if (isLovely(y, m, d)) cnt++;
        
        d++;
        int limit = daysInMonth[m];
        if (m == 2 && isLeap(y)) limit = 29;
        if (d > limit) {
            d = 1;
            m++;
            if (m > 12) {
                m = 1;
                y++;
            }
        }
        // 防止超出范围结束条件，9876-01-01当天还要检查一次
        if (y == 9876 && m == 1 && d == 1) {
            if (isLovely(y, m, d)) cnt++;
            break;
        }
    }
    
    cout << cnt << endl;
    return 0;
}