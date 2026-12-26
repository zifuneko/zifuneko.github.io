#include<bits/stdc++.h>
using namespace std;

void init(int &x);
int slide(int x);
int cheat();
void complete();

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