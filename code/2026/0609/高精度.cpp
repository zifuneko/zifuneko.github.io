#include <iostream>
#include <vector>
#include <string>
#include <algorithm>
#include <cstdio>
#include <cstdlib>
using namespace std;

struct BigInt {
    static const int BASE = 100000000;
    static const int WIDTH = 8;
    int sign;
    vector<long long> num;

    BigInt() : sign(1) {}
    BigInt(long long v) {
        *this = v;
    }
    BigInt(const string &s) {
        *this = s;
    }

    void trim() {
        while (!num.empty() && num.back() == 0) num.pop_back();
        if (num.empty()) {
            sign = 1;
        }
    }

    BigInt abs() const {
        BigInt res = *this;
        res.sign = 1;
        return res;
    }

    BigInt operator=(long long v) {
        sign = 1;
        num.clear();
        if (v < 0) {
            sign = -1;
            v = -v;
        }
        while (v > 0) {
            num.push_back(v % BASE);
            v /= BASE;
        }
        trim();
        return *this;
    }

    BigInt operator=(const string &s) {
        sign = 1;
        num.clear();
        int pos = 0;
        if (s[0] == '-') {
            sign = -1;
            pos = 1;
        }
        for (int i = s.size() - 1; i >= pos; i -= WIDTH) {
            long long tmp = 0;
            for (int j = max(pos, i - WIDTH + 1); j <= i; j++) {
                tmp = tmp * 10 + s[j] - '0';
            }
            num.push_back(tmp);
        }
        trim();
        return *this;
    }

    friend bool operator<(const BigInt &a, const BigInt &b) {
        if (a.sign != b.sign) return a.sign < b.sign;
        if (a.num.size() != b.num.size()) return a.sign == 1 ? a.num.size() < b.num.size() : a.num.size() > b.num.size();
        for (int i = a.num.size() - 1; i >= 0; i--) {
            if (a.num[i] != b.num[i]) return a.sign == 1 ? a.num[i] < b.num[i] : a.num[i] > b.num[i];
        }
        return false;
    }

    friend bool operator>(const BigInt &a, const BigInt &b) { return b < a; }
    friend bool operator<=(const BigInt &a, const BigInt &b) { return !(a > b); }
    friend bool operator>=(const BigInt &a, const BigInt &b) { return !(a < b); }
    friend bool operator==(const BigInt &a, const BigInt &b) { return a.sign == b.sign && a.num == b.num; }
    friend bool operator!=(const BigInt &a, const BigInt &b) { return !(a == b); }

    friend BigInt operator+(const BigInt &a, const BigInt &b) {
        if (a.sign != b.sign) return a.sign == 1 ? a - b.abs() : b - a.abs();
        BigInt res;
        res.sign = a.sign;
        long long carry = 0;
        int sz = max(a.num.size(), b.num.size());
        for (int i = 0; i < sz || carry > 0; i++) {
            long long va = i < a.num.size() ? a.num[i] : 0;
            long long vb = i < b.num.size() ? b.num[i] : 0;
            long long sum = va + vb + carry;
            res.num.push_back(sum % BigInt::BASE);
            carry = sum / BigInt::BASE;
        }
        res.trim();
        return res;
    }

    friend BigInt operator-(const BigInt &a, const BigInt &b) {
        if (a.sign != b.sign) return a + (-b);
        if (a.abs() < b.abs()) return -(b - a);
        BigInt res;
        res.sign = 1;
        long long borrow = 0;
        for (int i = 0; i < a.num.size(); i++) {
            long long va = a.num[i] - borrow;
            long long vb = i < b.num.size() ? b.num[i] : 0;
            if (va < vb) {
                va += BigInt::BASE;
                borrow = 1;
            } else borrow = 0;
            res.num.push_back(va - vb);
        }
        res.trim();
        return res;
    }

    friend BigInt operator*(const BigInt &a, const BigInt &b) {
        BigInt res;
        res.sign = a.sign * b.sign;
        res.num.resize(a.num.size() + b.num.size(), 0);
        for (int i = 0; i < a.num.size(); i++) {
            long long carry = 0;
            for (int j = 0; j < b.num.size() || carry > 0; j++) {
                long long vb = j < b.num.size() ? b.num[j] : 0;
                long long mul = res.num[i + j] + a.num[i] * vb + carry;
                res.num[i + j] = mul % BigInt::BASE;
                carry = mul / BigInt::BASE;
            }
        }
        res.trim();
        return res;
    }

    friend BigInt operator/(const BigInt &a, const BigInt &b) {
        BigInt res, tmp;
        res.sign = a.sign * b.sign;
        BigInt abs_a = a.abs(), abs_b = b.abs();
        res.num.resize(abs_a.num.size(), 0);
        for (int i = abs_a.num.size() - 1; i >= 0; i--) {
            tmp.num.insert(tmp.num.begin(), abs_a.num[i]);
            tmp.trim();
            long long l = 0, r = BigInt::BASE - 1, mid, ans = 0;
            while (l <= r) {
                mid = (l + r) >> 1;
                if (abs_b * mid <= tmp) {
                    ans = mid;
                    l = mid + 1;
                } else r = mid - 1;
            }
            res.num[i] = ans;
            tmp = tmp - abs_b * ans;
        }
        res.trim();
        return res;
    }

    friend BigInt operator%(const BigInt &a, const BigInt &b) {
        return a - (a / b) * b;
    }

    BigInt operator-() const {
        BigInt res = *this;
        if (!res.num.empty()) res.sign *= -1;
        return res;
    }

    BigInt &operator+=(const BigInt &b) { return *this = *this + b; }
    BigInt &operator-=(const BigInt &b) { return *this = *this - b; }
    BigInt &operator*=(const BigInt &b) { return *this = *this * b; }
    BigInt &operator/=(const BigInt &b) { return *this = *this / b; }
    BigInt &operator%=(const BigInt &b) { return *this = *this % b; }

    BigInt &operator++() {
        *this += 1;
        return *this;
    }
    BigInt operator++(int) {
        BigInt tmp = *this;
        *this += 1;
        return tmp;
    }
    BigInt &operator--() {
        *this -= 1;
        return *this;
    }
    BigInt operator--(int) {
        BigInt tmp = *this;
        *this -= 1;
        return tmp;
    }

    friend istream &operator>>(istream &in, BigInt &x) {
        string s;
        in >> s;
        x = s;
        return in;
    }

    friend ostream &operator<<(ostream &out, const BigInt &x) {
        if (x.sign == -1 && !x.num.empty()) out << '-';
        if (x.num.empty()) {
            out << 0;
            return out;
        }
        out << x.num.back();
        for (int i = x.num.size() - 2; i >= 0; i--) {
            char buf[20];
            sprintf(buf, "%08lld", x.num[i]);
            out << buf;
        }
        return out;
    }

    long long toLongLong() const {
        long long res = 0;
        for (int i = num.size() - 1; i >= 0; i--) {
            res = res * BASE + num[i];
        }
        return res * sign;
    }

    string toString() const {
        if (num.empty()) return "0";
        string s;
        if (sign == -1) s += '-';
        char buf[20];
        sprintf(buf, "%lld", num.back());
        s += buf;
        for (int i = num.size() - 2; i >= 0; i--) {
            sprintf(buf, "%08lld", num[i]);
            s += buf;
        }
        return s;
    }
};