#include "BigInt.h"
#include "FFT.h"
#include <algorithm>
#include <iomanip>
#include <stdexcept>
#include <cstdlib>

using namespace std;

BigInt::BigInt(long long n) {
    sign = n < 0 ? -1 : 1;
    unsigned long long un = n < 0 ? (0ULL - (unsigned long long)n) : (unsigned long long)n;
    if (un == 0) abs.push_back(0); 
    while (un > 0) {
        abs.push_back(un % BASE);
        un /= BASE;
    }
}

BigInt::BigInt(const std::string& s) {
    if (s.empty() || s == "0") {
        sign = 1; abs.push_back(0); return;
    }
    int start = 0;
    sign = 1;
    if (s[0] == '-') { sign = -1; start = 1; }
    else if (s[0] == '+') { start = 1; }

    abs.reserve((s.size() - start) / WIDTH + 1);

    int val = 0;
    int multiplier = 1;
    for (int i = (int)s.size() - 1; i >= start; --i) {
        val += (s[i] - '0') * multiplier;
        multiplier *= 10;
        if (multiplier == BASE || i == start) { 
            abs.push_back(val);
            val = 0;
            multiplier = 1;
        }
    }
    remove_leading_zeros();
}

void BigInt::remove_leading_zeros() {
    while (abs.size() > 1 && abs.back() == 0) abs.pop_back();
    if (abs.empty()) {
        abs.push_back(0);
        sign = 1;
    }
    if (abs.size() == 1 && abs[0] == 0) sign = 1; 
}

int BigInt::compare_abs(const BigInt& other) const {
    if (abs.size() > other.abs.size()) return 1;
    else if (abs.size() < other.abs.size()) return -1;
    for (int i = (int)abs.size() - 1; i >= 0; --i) {
        if (abs[i] > other.abs[i]) return 1;
        if (abs[i] < other.abs[i]) return -1;
    }
    return 0;
}

BigInt BigInt::operator-() const {
    BigInt res = *this;
    if (!(res.abs.size() == 1 && res.abs[0] == 0)) res.sign = -sign;
    return res;
}

BigInt operator+(const BigInt& lhs, const BigInt& rhs) {
    if (lhs.sign == rhs.sign) {
        BigInt res;
        res.sign = lhs.sign;
        res.abs.clear();
        res.abs.reserve(max(lhs.abs.size(), rhs.abs.size()) + 1);
        int carry = 0;
        int n = max((int)lhs.abs.size(), (int)rhs.abs.size());
        for (int i = 0; i < n || carry; ++i) {
            int a_val = (i < (int)lhs.abs.size()) ? lhs.abs[i] : 0;
            int b_val = (i < (int)rhs.abs.size()) ? rhs.abs[i] : 0;
            int sum = a_val + b_val + carry;
            res.abs.push_back(sum % BigInt::BASE);
            carry = sum / BigInt::BASE;
        }
        return res;
    }
    else return lhs - (-rhs);
}

BigInt operator-(const BigInt& lhs, const BigInt& rhs) {
    if (lhs.sign != rhs.sign) {
        return lhs + (-rhs);
    }

    int cmp = lhs.compare_abs(rhs);
    if (cmp == 0) return BigInt(0);
    if (cmp < 0) {
        BigInt res = rhs - lhs;
        res.sign = -lhs.sign;
        return res;
    }

    BigInt res;
    res.sign = lhs.sign;
    res.abs.clear();
    int borrow = 0;
    for (int i = 0; i < (int)lhs.abs.size(); ++i) {
        int a_val = lhs.abs[i];
        int b_val = (i < (int)rhs.abs.size()) ? rhs.abs[i] : 0;
        int sub = a_val - borrow - b_val;
        if (sub < 0) {
            sub += BigInt::BASE;
            borrow = 1;
        }
        else {
            borrow = 0;
        }
        res.abs.push_back(sub);
    }
    res.remove_leading_zeros();
    return res;
}

BigInt operator*(const BigInt& lhs, const BigInt& rhs) {
    if ((lhs.abs.size() == 1 && lhs.abs[0] == 0) ||
        (rhs.abs.size() == 1 && rhs.abs[0] == 0)) {
        return BigInt(0);
    }

    BigInt res;
    res.sign = lhs.sign * rhs.sign;

    const int FFT_THRESHOLD = 32;
    if ((int)lhs.abs.size() < FFT_THRESHOLD || (int)rhs.abs.size() < FFT_THRESHOLD) {
        res.abs.assign(lhs.abs.size() + rhs.abs.size(), 0);

        for (int i = 0; i < (int)lhs.abs.size(); ++i) {
            int carry = 0;
            for (int j = 0; j < (int)rhs.abs.size() || carry; ++j) {
                int r_val = (j < (int)rhs.abs.size()) ? rhs.abs[j] : 0;
                int cur = res.abs[i + j] + lhs.abs[i] * r_val + carry;
                res.abs[i + j] = cur % BigInt::BASE;
                carry = cur / BigInt::BASE;
            }
        }
    }
    else {
        res.abs = multiplyByFFT(lhs.abs, rhs.abs, BigInt::BASE);
    }

    res.remove_leading_zeros();
    return res;
}

BigInt operator*(const BigInt& lhs, int rhs) {
    if (rhs == 0 || (lhs.abs.size() == 1 && lhs.abs[0] == 0)) return BigInt(0);
    int rhs_sign = rhs > 0 ? 1 : -1;
    int rhs_abs = std::abs(rhs);
    BigInt res;
    res.sign = lhs.sign * rhs_sign;
    res.abs.clear();
    res.abs.reserve(lhs.abs.size() + 1);
    long long carry = 0;
    for (int i = 0; i < (int)lhs.abs.size(); ++i) {
        long long cur = (long long)lhs.abs[i] * rhs_abs + carry;
        res.abs.push_back((int)(cur % BigInt::BASE));
        carry = cur / BigInt::BASE;
    }
    if (carry > 0) res.abs.push_back((int)carry);
    res.remove_leading_zeros();
    return res;
}

/* Binary search
BigInt operator/(const BigInt& lhs, const BigInt& rhs) {
    if (rhs.abs.size() == 1 && rhs.abs[0] == 0) {
        throw invalid_argument("divisor is 0");
    }

    int cmp = lhs.compare_abs(rhs);
    if ((lhs.abs.size() == 1 && lhs.abs[0] == 0) || cmp < 0) {
        return BigInt(0);
    }

    if (cmp == 0) {
        BigInt res(1);
        res.sign = lhs.sign * rhs.sign;
        return res;
    }

    int n = (int)lhs.abs.size();
    int m = (int)rhs.abs.size();
    BigInt quotient;
    quotient.sign = lhs.sign * rhs.sign;
    quotient.abs.assign(n - m + 1, 0);

    BigInt b = rhs;
    b.sign = 1;

    BigInt remainder;
    remainder.sign = 1;
    remainder.abs.assign(lhs.abs.end() - (m - 1), lhs.abs.end());
    remainder.remove_leading_zeros(); 

    for (int i = n - m; i >= 0; --i) {
        remainder.abs.insert(remainder.abs.begin(), lhs.abs[i]);
        remainder.remove_leading_zeros();

        int low = 0, high = BigInt::BASE - 1, s = 0;
        while (low <= high) {
            int mid = low + (high - low) / 2;
            if ((b * mid).compare_abs(remainder) <= 0) {
                s = mid;  // temporarily store the qualified candidate in s
                low = mid + 1;
            }
            else {
                high = mid - 1;
            }
        }

        quotient.abs[i] = s;
        remainder = remainder - (b * s);
    }

    quotient.remove_leading_zeros();
    return quotient;
}
*/

// Trial division
BigInt operator/(const BigInt& lhs, const BigInt& rhs) {
    if (rhs.abs.size() == 1 && rhs.abs[0] == 0) {
        throw invalid_argument("divisor is 0");
    }

    int cmp = lhs.compare_abs(rhs);
    if (cmp < 0) return BigInt(0);
    if (cmp == 0) {
        BigInt res(1);
        res.sign = lhs.sign * rhs.sign;
        return res;
    }

    if (rhs.abs.size() == 1) {
        return lhs / (rhs.sign * rhs.abs[0]);
    }

    int d = BigInt::BASE / (rhs.abs.back() + 1);

    BigInt u = lhs * d;
    BigInt v = rhs * d;
    u.sign = 1; v.sign = 1;

    int n = (int)u.abs.size();
    int m = (int)v.abs.size();

    BigInt quotient;
    quotient.sign = lhs.sign * rhs.sign;
    quotient.abs.assign(n - m + 1, 0);

    BigInt remainder;
    remainder.sign = 1;
    remainder.abs.assign(u.abs.end() - (m - 1), u.abs.end());
    remainder.remove_leading_zeros();

    int v_hi = v.abs.back(); 

    for (int i = n - m; i >= 0; --i) {
        remainder.abs.insert(remainder.abs.begin(), u.abs[i]);
        remainder.remove_leading_zeros();

        if (remainder.compare_abs(v) < 0) {
            quotient.abs[i] = 0;
            continue;
        }

        int r_size = (int)remainder.abs.size();
        int r_hi = (r_size > m) ? remainder.abs[m] : 0;
        int r_hi_1 = (r_size >= m) ? remainder.abs[m - 1] : 0;
        int s = (r_hi * BigInt::BASE + r_hi_1) / v_hi;
        if (s >= BigInt::BASE) {
            s = BigInt::BASE - 1;
        }

        BigInt vs = v * s;
        while (vs.compare_abs(remainder) > 0) {
            s--;
            vs = v * s;
        }
        quotient.abs[i] = s;
        remainder = remainder - vs;
    }

    quotient.remove_leading_zeros();
    return quotient;
}

BigInt operator/(const BigInt& lhs, const int rhs) {
    if (rhs == 0) throw invalid_argument("divisor is 0"); 
    BigInt quotient;
    int rhs_sign = rhs > 0 ? 1 : -1;
    int rhs_abs = std::abs(rhs);
    quotient.sign = lhs.sign * rhs_sign;
    quotient.abs.assign(lhs.abs.size(), 0);
    int remainder = 0;
    for (int i = (int)lhs.abs.size() - 1; i >= 0; --i) {
        int cur = remainder * BigInt::BASE + lhs.abs[i];
        quotient.abs[i] = cur / rhs_abs;
        remainder = cur % rhs_abs;
    }
    quotient.remove_leading_zeros();
    return quotient;
}

ostream& operator<<(ostream& os, const BigInt& bi) {
    if (bi.sign == -1) os << '-';
    os << bi.abs.back(); 
    for (int i = (int)bi.abs.size() - 2; i >= 0; --i) {
        os << setfill('0') << setw(BigInt::WIDTH) << bi.abs[i];
    }
    return os;
}

istream& operator>>(istream& is, BigInt& bi) {
    string s;
    if (is >> s) {
        bi = BigInt(s);
    }
    return is;
}

