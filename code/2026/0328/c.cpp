#include <bits/stdc++.h>
using namespace std;

bool isLeap(int y){
    if(y % 400 == 0) return true;
    if(y % 100 == 0) return false;
    return y % 4 == 0;
}

int days(int y, int m){
    if(m == 2) return isLeap(y) ? 29 : 28;
    if(m==1||m==3||m==5||m==7||m==8||m==10||m==12) return 31;
    return 30;
}

bool check(int y, int m, int d){
    int cnt[10] = {0};
    string s = to_string(y) + to_string(m) + to_string(d);

    for(char c : s) cnt[c - '0']++;

    int val = 0;
    for(int i = 0; i < 10; i++){
        if(cnt[i]){
            if(val == 0) val = cnt[i];
            else if(cnt[i] != val) return false;
        }
    }
    return true;
}

int main(){
    int ans = 0;

    for(int y = 2239; y <= 9876; y++){
        for(int m = 1; m <= 12; m++){
            for(int d = 1; d <= days(y, m); d++){

                if(y == 2239 && (m < 9 || (m == 9 && d < 9))) continue;
                if(y == 9876 && (m > 1 || (m == 1 && d > 1))) continue;

                if(check(y, m, d)) ans++;
            }
        }
    }

    cout << ans << endl;
}