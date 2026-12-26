#include <bits/stdc++.h>
using namespace std;

int main() {
    vector<string> a = {
        "BJ","TJ","HE","SX","NM",
        "LN","JL","HL",
        "SH","JS","ZJ","AH","FJ","JX","SD",
        "HA","HB","HN",
        "GD","GX","HI",
        "CQ","SC","GZ","YN","XZ",
        "SN","GS","QH","NX","XJ",
        "TW","HK","MO"
    };

    int cnt[26] = {};
    for (auto s : a)
        cnt[s[0] - 'A']++;

    long long ans = 0;
    for (auto s : a)
        ans += cnt[s[1] - 'A'];

    cout << ans << '\n';
    return 0;
}