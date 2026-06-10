#pragma once

#include<vector>
#include<string>
#include <iostream>

using namespace std;

class BigInt
{
private :
	static const int BASE = 1000; 
	static const int WIDTH = 3;
	vector<int> abs;
	int sign;
	void remove_leading_zeros();
	int compare_abs(const BigInt& other) const;

public:
	BigInt(long long n = 0);
	BigInt(const std::string& s);

	BigInt operator-() const;
	friend BigInt operator+(const BigInt& lhs, const BigInt& rhs);
	friend BigInt operator-(const BigInt& lhs, const BigInt& rhs);
	friend BigInt operator*(const BigInt& lhs, const BigInt& rhs);
	friend BigInt operator*(const BigInt& lhs, int rhs);
	friend BigInt operator/(const BigInt& lhs, const BigInt& rhs);
	friend BigInt operator/(const BigInt& lhs, const int rhs);

	friend std::ostream& operator<<(std::ostream& os, const BigInt& bi);
	friend std::istream& operator>>(std::istream& is, BigInt& bi);
};

