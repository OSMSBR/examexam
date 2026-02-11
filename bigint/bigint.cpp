#include "bigint.hpp"
#include <algorithm>
#include <cstdlib>

bigint::bigint(unsigned long n)
{
	if (n == 0)
		digits = "0";
	else
	{
		while (n > 0)
		{
			digits.push_back((n % 10) + '0');
			n /= 10;
		}
	}
}

bigint::bigint(const std::string& n)
{
	// Validate all characters are digits
	for (size_t i = 0; i < n.length(); ++i)
	{
		if (n[i] < '0' || n[i] > '9')
		{
			digits = "0";
			return;
		}
	}
	if (n.empty())
	{
		digits = "0";
		return;
	}
	digits = n;
	std::reverse(digits.begin(), digits.end());
	while (digits.length() > 1 && digits[digits.length() - 1] == '0')
		digits.erase(digits.length() - 1);
	if (digits.empty())
		digits = "0";
}

bigint::bigint(const bigint& other) : digits(other.digits) {}

bigint& bigint::operator=(const bigint& other)
{
	if (this != &other)
		digits = other.digits;
	return *this;
}

bigint::~bigint() {}

bigint& bigint::operator+=(const bigint& other)
{
	int carry = 0;
	std::string res;
	for (size_t i = 0; i < digits.length() || i < other.digits.length() || carry; ++i)
	{
		int d1 = i < digits.length() ? digits[i] - '0' : 0;
		int d2 = i < other.digits.length() ? other.digits[i] - '0' : 0;
		int sum = d1 + d2 + carry;
		res.push_back((sum % 10) + '0');
		carry = sum / 10;
	}
	digits = res;
	return *this;
}

bigint bigint::operator+(const bigint& other) const
{
	return bigint(*this) += other;
}

bigint& bigint::operator++()
{
	return *this += bigint(1);
}

bigint bigint::operator++(int)
{
	bigint tmp = *this;
	++(*this);
	return tmp;
}

int bigint::to_int(const bigint& other) const
{
	std::string res = other.digits;
	std::reverse(res.begin(), res.end());
	return std::atoi(res.c_str());
}

bigint& bigint::operator<<=(const bigint& other)
{
	int n = to_int(other);
	if (digits != "0" && n > 0)
		digits.insert(0, n, '0');
	return *this;
}

bigint bigint::operator<<(const bigint& other) const
{
	return bigint(*this) <<= other;
}

bigint& bigint::operator>>=(const bigint& other)
{
	int n = to_int(other);
	if (n > 0)
	{
		if ((size_t)n >= digits.length())
			digits = "0";
		else
			digits.erase(0, n);
	}
	if (digits.empty())
		digits = "0";
	return *this;
}

bigint bigint::operator>>(const bigint& other) const
{
	return bigint(*this) >>= other;
}

bool bigint::operator<(const bigint& other) const
{
	if (digits.length() != other.digits.length())
		return digits.length() < other.digits.length();
	for (int i = digits.length() - 1; i >= 0; --i)
	{
		if (digits[i] != other.digits[i])
			return digits[i] < other.digits[i];
	}
	return false;
}

bool bigint::operator>=(const bigint& other) const
{
	return !(*this < other);
}

bool bigint::operator>(const bigint& other) const
{
	return other < *this;
}

bool bigint::operator<=(const bigint& other) const
{
	return !(other < *this);
}

bool bigint::operator==(const bigint& other) const
{
	return digits == other.digits;
}

bool bigint::operator!=(const bigint& other) const
{
	return !(*this == other);
}

std::ostream& operator<<(std::ostream& os, const bigint& b)
{
	for (int i = b.digits.length() - 1; i >= 0; --i)
		os << b.digits[i];
	return os;
}