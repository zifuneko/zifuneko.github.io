
#include<bits/stdc++.h>
using namespace std;

int main() {
    cin.tie(nullptr)->sync_with_stdio(false);
    mt19937 myrand(time(NULL));
    iota(a + 1, a + n + 1, 1);
    
    int t = clock();
    while(clock() - t <= 0.9 * CLOCKS_PER_SEC) {
        shuffle(a + 1, a + n + 1, myrand); // shuffle 里传入的是一个随机数生成器
        ???
    }
    return 0;
}