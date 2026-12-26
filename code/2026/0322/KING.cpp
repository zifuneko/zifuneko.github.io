#include<bits/stdc++.h>
using namespace std;
const int MOD = 1e10;
int n, ka, kb;

struct BigInt {
    vector<int> digits;

    BigInt() {}
    BigInt(int x) {
        if (x == 0) digits.push_back(0);
        else {
            while (x) {
                digits.push_back(x % 10);
                x /= 10;
            }
        }
    }

    BigInt mul(int x) const {
        if (x == 0) return BigInt(0);
        BigInt res;
        res.digits.resize(digits.size());
        long long carry = 0;
        for (size_t i = 0; i < digits.size(); ++i) {
            carry += (long long)digits[i] * x;
            res.digits[i] = carry % 10;
            carry /= 10;
        }
        while (carry) {
            res.digits.push_back(carry % 10);
            carry /= 10;
        }
        return res;
    }

    BigInt div(int x) const {
        BigInt res;
        res.digits.resize(digits.size());
        long long remainder = 0;
        for (int i = digits.size() - 1; i >= 0; --i) {
            remainder = remainder * 10 + digits[i];
            res.digits[i] = remainder / x;
            remainder %= x;
        }

        while (res.digits.size() > 1 && res.digits.back() == 0)
            res.digits.pop_back();
        return res;
    }

    int cmp(const BigInt& other) const {
        if (digits.size() != other.digits.size())
            return digits.size() < other.digits.size() ? -1 : 1;
        for (int i = digits.size() - 1; i >= 0; --i) {
            if (digits[i] != other.digits[i])
                return digits[i] < other.digits[i] ? -1 : 1;
        }
        return 0;
    }

    void print() const {
        for (int i = digits.size() - 1; i >= 0; --i)
            cout << digits[i];
        cout << endl;
    }
};

struct pwp { int a, b; } dc[1005];
int main() {
    int n, ka, kb;
    cin >> n >> ka >> kb;
    for (int i = 1; i <= n; ++i) cin >> dc[i].a >> dc[i].b;

    sort(dc + 1, dc + n + 1, [](pwp x, pwp y) { return (long long)x.a * x.b < (long long)y.a * y.b; });

    BigInt hand(ka);
    BigInt ans(0);

    for (int i = 1; i <= n; ++i) 
    {
        BigInt cur = hand.div(dc[i].b); 
        if (cur.cmp(ans) > 0) ans = cur;
        hand = hand.mul(dc[i].a); 
    }

    ans.print();
    return 0;
}