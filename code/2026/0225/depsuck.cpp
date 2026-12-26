#include <cstdio>
#include <algorithm>
using namespace std;

typedef long long ll;

ll gcd(ll a, ll b) {
    while (b) {
        ll t = a % b;
        a = b;
        b = t;
    }
    return a;
}

int main() {
    int n;
    scanf("%d", &n);
    ll min_x, min_y, max_x, max_y;
    // 读入第一个数
    scanf("%lld %lld", &min_x, &min_y);
    max_x = min_x; max_y = min_y;

    for (int i = 2; i <= n; ++i) {
        ll x, y;
        scanf("%lld %lld", &x, &y);
        // 更新最小值
        if (x * min_y < min_x * y) {
            min_x = x;
            min_y = y;
        }
        // 更新最大值
        if (x * max_y > max_x * y) {
            max_x = x;
            max_y = y;
        }
    }

    ll numerator = min_x * max_y;
    ll denominator = min_y * max_x;
    ll g = gcd(numerator, denominator);
    numerator /= g;
    denominator /= g;
    printf("%lld %lld\n", numerator, denominator);
    return 0;
}