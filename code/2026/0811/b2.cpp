#include<bits/stdc++.h>
using namespace std;

const int N = 1000;
int SG[N];

int dfs(int x) {
    if(x == 0) return 0;
    if(SG[x]) return SG[x];
    vector<bool> book(60, 0);
    for(int i = 1; i <= 2 && x - i; i++)
        book[dfs(x - i)] = true;
    int mex = 0;
    while(book[mex]) mex++;
    return SG[x] = mex;
}

int main() {
    ofstream fout("b2.out");
    dfs(50);
    for(int i = 1; i < 50; i++)
        fout << i << ' ' << SG[i] << endl;
    return 0;
}