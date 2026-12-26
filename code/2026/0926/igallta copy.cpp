#include<bits/stdc++.h>
using namespace std;

void init(int &x);
int slide(int x);
int cheat();
void complete();

// void work(int T){
//     while(T--) {
//         int g; init(g);
//         int get = slide(0);
//         int step = 1, last = 0, flag = 0;
//         while(get == g) {
//             last = get;
//             get = slide(step);
//             if(get < last) slide(-step), step /= 2;
//             else {
//                 if(get == g) break;
//                 if(flag) {
//                     if(get > g) step = step < 0 ? step : -step;
//                     else step = step > 0 ? step : -step;
//                     step /= 2;
//                 } else {
//                     if(get > g) step /= -2, flag = 1;
//                     else step *= 2;
//                 }
//             }
//         }
//         complete();
//     }
// }

void work(int T){
    while(T--) {
        int g; init(g);
        int n = cheat();
        int l = 0, r = n - 1, pos = 0;
        while(l <= r) {
            int mid = (l + r) >> 1;
            int get = slide(mid - pos);
            pos = mid;
            if(get == g) break;
            if(get < g) l = mid + 1;
            if(get > g) r = mid - 1;
        }
        complete();
    }
}