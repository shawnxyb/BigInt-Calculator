#include "FFT.h"
#include <complex>
#include <cmath>
#include <algorithm>

using namespace std;

const double PI = acos(-1.0);

void fft(vector<complex<double> >& a, bool invert) {
    int n = a.size();
    if (n == 1) return;

    vector<complex<double>> a0(n / 2), a1(n / 2);
    for (int i = 0; 2 * i < n; i++) {
        a0[i] = a[2 * i];
        a1[i] = a[2 * i + 1];
    }

    fft(a0, invert);
    fft(a1, invert);

    double angle = 2 * PI / n * (invert ? -1 : 1);
    complex<double> w(1, 0), wn(cos(angle), sin(angle));
    for (int i = 0; i < n / 2; i++) {
        a[i] = a0[i] + w * a1[i];
        a[i + n / 2] = a0[i] - w * a1[i];
        if (invert) {
            a[i] /= 2.0;
            a[i + n / 2] /= 2.0;
        }
        w *= wn;
    }
}

vector<int> multiplyByFFT(const vector<int>& a, const vector<int>& b, int base) {
    if (a.empty() || b.empty()) return vector<int>(1, 0);

    int n = 1;
    while (n < (int)a.size() + (int)b.size()) {
        n <<= 1;
    }

    vector<complex<double> > fa(n), fb(n);
    for (int i = 0; i < (int)a.size(); i++) fa[i] = complex<double>(a[i], 0);
    for (int i = 0; i < (int)b.size(); i++) fb[i] = complex<double>(b[i], 0);

    fft(fa, false);
    fft(fb, false);

    for (int i = 0; i < n; i++) {
        fa[i] *= fb[i];
    }

    fft(fa, true);

    vector<int> result;
    result.resize(n);
    long long carry = 0;

    for (int i = 0; i < n; i++) {
        long long cur = (long long)(fa[i].real() + 0.5) + carry;
        result[i] = (int)(cur % base);
        carry = cur / base;
    }

    while (carry > 0) {
        result.push_back((int)(carry % base));
        carry /= base;
    }

    while (result.size() > 1 && result.back() == 0) {
        result.pop_back();
    }

    return result;
}
