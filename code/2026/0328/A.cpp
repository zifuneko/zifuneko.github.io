
#include<bits/stdc++.h>
using namespace std;

bool isLeap(int y){
    if(y % 400 == 0) return true;
    if(y % 100 == 0) return false;
    return y % 4 == 0;
}

bool pd(int y, int m, int d)
{
    int t[20] = {0};
    while(y) t[y % 10]++, y /= 10;
    while(m) t[m % 10]++, m /= 10;
    while(d) t[d % 10]++, d /= 10;

    return (t[1] == 3 && t[2] == 3);
}

int main()
{
    int y = 2239, m = 9, d = 9;
    for(y; y <= 9875; y++)
        for(int i = 1; i <= 12; i++)
            for()
}
