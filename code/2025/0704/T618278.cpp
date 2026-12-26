
#include <bits/stdc++.h>
using namespace std;

int main()
{
    int mins;
    cin >> mins;

    int hr = mins/60, minutes=mins%60;
    if(hr < 10) cout << "|" << 0 << "|" << hr << "|";
    else cout << "|" << hr/10 << "|" << hr%10 << "|";
    cout << ":";
    if(minutes < 10) cout << "|" << 0 << "|" << minutes << "|";
    else cout << "|" << minutes/10 << "|" << minutes%10 << "|";

    return 0;
}
