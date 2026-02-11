#ifndef BIGINT_HPP
#define BIGINT_HPP

#include <iostream>
#include <string>

class bigint
{
private:
	std::string digits;

public:
	bigint(unsigned long n = 0);
	bigint(const std::string& n);
	bigint(const bigint& other);
	bigint& operator=(const bigint& other);
	~bigint();

	bigint& operator+=(const bigint& other);
	bigint operator+(const bigint& other) const;

	bigint& operator++();
	bigint operator++(int);

	bigint& operator<<=(const bigint& other);
	bigint operator<<(const bigint& other) const;

	bigint& operator>>=(const bigint& other);
	bigint operator>>(const bigint& other) const;

	bool operator<(const bigint& other) const;
	bool operator>(const bigint& other) const;
	bool operator<=(const bigint& other) const;
	bool operator>=(const bigint& other) const;
	bool operator==(const bigint& other) const;
	bool operator!=(const bigint& other) const;

	friend std::ostream& operator<<(std::ostream& os, const bigint& b);

private:
	int to_int(const bigint& other) const;
};

#endif
