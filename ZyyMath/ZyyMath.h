// ZyyMath.cpp : 定义静态库的函数。
//
#pragma once
#include <string>
#include <vector>

class BigDecimal
{
	public:
		std::vector<uint8_t> digits; // 存储数字的每一位
		bool negative = 0; // 是否为负数,1表示负数，0表示正数

		BigDecimal();
		BigDecimal(const std::string& value);
		BigDecimal(const BigDecimal& other);
		BigDecimal(BigDecimal&& other) noexcept;
		~BigDecimal();
		BigDecimal& operator=(const BigDecimal& other);
		BigDecimal& operator=(BigDecimal&& other) noexcept;
		BigDecimal operator+(const BigDecimal& other) const;
		BigDecimal operator-(const BigDecimal& other) const;
		BigDecimal operator*(const BigDecimal& other) const;
		BigDecimal operator/(const BigDecimal& other) const;
		std::string toString() const;

		void trim();
		static int cmpAbs(const BigDecimal& a, const BigDecimal& b);
		static BigDecimal add(const BigDecimal& a, const BigDecimal& b);
		static BigDecimal subAbs(const BigDecimal& a, const BigDecimal& b);
};
