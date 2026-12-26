#include<bits/stdc++.h>
using namespace std;

const int N = 1000;
int SG[N];
int main() {
    ofstream fout("battle.out");
    for(int x = 1; x < N; x++) {
        set<int> s;
        for(int y = 1; y < x; y++) 
            if(x % y == 0) s.insert(SG[y]);
        int mex = 0;
        while(s.count(mex)) mex++;
        SG[x] = mex;
    }
    for(int i = 1; i < 100; i++)
        fout << i << ' ' << SG[i] << endl;
    return 0;
}