#include "bigint.hpp"
#include <iostream>

int main()
{
	std::cout << "=== Basic Construction ===" << std::endl;
	bigint a(123);
	bigint b(456);
	bigint zero(0);
	std::cout << "a = " << a << std::endl;
	std::cout << "b = " << b << std::endl;
	std::cout << "zero = " << zero << std::endl;

	std::cout << "\n=== Addition ===" << std::endl;
	std::cout << a << " + " << b << " = " << (a + b) << std::endl;
	std::cout << "999 + 1 = " << (bigint(999) + bigint(1)) << std::endl;
	std::cout << "999999999 + 1 = " << (bigint(999999999) + bigint(1)) << std::endl;

	std::cout << "\n=== Increment ===" << std::endl;
	bigint c(99);
	std::cout << "c = " << c << std::endl;
	std::cout << "++c = " << ++c << std::endl;
	std::cout << "c++ = " << c++ << std::endl;
	std::cout << "c = " << c << std::endl;

	std::cout << "\n=== Shift Left (multiply by 10^n) ===" << std::endl;
	bigint d(42);
	std::cout << d << " << 2 = " << (d << bigint(2)) << std::endl;
	std::cout << "0 << 5 = " << (zero << bigint(5)) << std::endl;

	std::cout << "\n=== Shift Right (divide by 10^n) ===" << std::endl;
	bigint e(12345);
	std::cout << e << " >> 2 = " << (e >> bigint(2)) << std::endl;
	std::cout << "42 >> 5 = " << (bigint(42) >> bigint(5)) << std::endl;

	std::cout << "\n=== Comparisons ===" << std::endl;
	std::cout << "123 < 456: " << (a < b) << std::endl;
	std::cout << "456 > 123: " << (b > a) << std::endl;
	std::cout << "123 == 123: " << (a == bigint(123)) << std::endl;
	std::cout << "123 != 456: " << (a != b) << std::endl;
	std::cout << "100 < 99: " << (bigint(100) < bigint(99)) << std::endl;

	std::cout << "\n=== String Constructor ===" << std::endl;
	bigint fromStr("98765");
	std::cout << "From string '98765': " << fromStr << std::endl;
	bigint withZeros("00042");
	std::cout << "From string '00042': " << withZeros << std::endl;

	std::cout << "\n=== Copy & Assignment ===" << std::endl;
	bigint copy(a);
	std::cout << "Copy of a: " << copy << std::endl;
	bigint assigned;
	assigned = b;
	std::cout << "Assigned from b: " << assigned << std::endl;

	std::cout << "\nAll tests completed!" << std::endl;
	return 0;
}
