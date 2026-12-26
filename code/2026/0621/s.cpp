#include<bits/stdc++.h>
using namespace std;

const int MAX = 1;
bool vis[MAX];
void Eratosthenes(int n) {
    for (int i = 2; i <= n; i++)
        if (!vis[i])
            for (int j = i * i; j <= n; j += i)
                vis[j] = 1;
}
bool vis[MAX];
vector<int> prime;
void Euler(int n) {
    for (int i = 2; i <= n; i++) {
        if (!vis[i]) prime.push_back(i);
        for (int j : prime) {
            if (i * j > n) break;
            vis[i * j] = 1;
            if (i % j == 0) break; // 关键去重
        }
    }
}