#include "pch.h"
#include "ZyyMath.h"

BigDecimal::BigDecimal()
{
	digits.clear();
}

void BigDecimal::trim() // 去除前导零
{
	while (digits.size() > 1 && digits.back() == 0)
	{
		digits.pop_back();
	}

	if (negative && digits.size() == 1 && digits[0] == 0)
		negative = 0;
}

BigDecimal::BigDecimal(const std::string & value)
{
	int i;
	negative = 0;

	for(i=0; i<value.size(); i++)
	{
		if (value[i] == ' ')
		{
			continue;
		}
		else
		{
			break;
		}
	}

	if (i >= value.size())
	{
		return;
	}

	if (value[i] == '-')
	{
		negative = 1;
		i++;
	}
	
	if (value[i] == '+')
	{
		negative = 0;
		i++;
	}

	for (int j = value.size() - 1; j >= i; j--)
	{
		char ch = value[j];

		if (ch >= '0' && ch <= '9')
		{
			digits.push_back(ch - '0');
		}
		else
		{
			digits.clear();
			break;
		}
	}

	this->trim();
}

BigDecimal::BigDecimal(const BigDecimal & other)
{
	digits = other.digits;
	negative = other.negative;
}

BigDecimal::BigDecimal(BigDecimal && other) noexcept
{
	digits = std::move(other.digits);
	negative = other.negative;
}

BigDecimal::~BigDecimal()
{

}

BigDecimal& BigDecimal::operator=(const BigDecimal & other)
{
	if (this != &other)
	{
		digits = other.digits;
		negative = other.negative;
	}
	return *this;
}

BigDecimal& BigDecimal::operator=(BigDecimal&& other) noexcept
{
	if (this != &other)
	{
		digits = std::move(other.digits);
	}
	return *this;
}

BigDecimal BigDecimal::operator+(const BigDecimal& other) const
{
	return add(*this, other);
}

BigDecimal BigDecimal::operator-(const BigDecimal& other) const
{
	BigDecimal negOther = other;
	negOther.negative = !negOther.negative;

	return add(*this, negOther);
}

BigDecimal BigDecimal::operator*(const BigDecimal& other) const
{
	BigDecimal res;
	res.digits.resize(digits.size() + other.digits.size() + 1, 0);
	int carry = 0;
	int i = 0;
	int j = 0;
	
	while (j < other.digits.size())
	{
		carry = 0;
		i = 0;
		while (i < digits.size())
		{
			int product = res.digits[i + j] + digits[i] * other.digits[j] + carry;
			res.digits[i + j] = product % 10;
			carry = product / 10;
			i++;
		}

		if (carry > 0)
		{
			res.digits[i + j] += carry;
		}

		j++;
	}

	res.negative = negative ^ other.negative;

	res.trim();
	
	return res;
}

BigDecimal BigDecimal::operator/(const BigDecimal& other) const
{
	return BigDecimal();
}

std::string BigDecimal::toString() const
{
	std::string str;
	str.reserve(digits.size() + 1);

	if (negative && !digits.empty() && digits.back() != 0) {
		str.push_back('-');
	}

	for (int i = (int)digits.size() - 1; i >= 0; --i) {
		str.push_back(digits[i] + '0');
	}

	return str;
}


int BigDecimal::cmpAbs(const BigDecimal& a, const BigDecimal& b)
{
	if (a.digits.size() != b.digits.size())
		return a.digits.size() < b.digits.size() ? -1 : 1;
	for (int i = (int)a.digits.size() - 1; i >= 0; --i) {
		if (a.digits[i] != b.digits[i])
			return a.digits[i] < b.digits[i] ? -1 : 1;
	}
	return 0;
}

BigDecimal BigDecimal::add(const BigDecimal& a, const BigDecimal& b) 
{
	BigDecimal res;

	if (a.negative != b.negative)
	{
		if (cmpAbs(a, b) < 0) 
		{
			res = subAbs(b, a);
			res.negative = b.negative;
		}
		else
		{
			res = subAbs(a, b);
			res.negative = a.negative;
		}

		return res;
	}
	else
	{
		res.negative = a.negative;
	}

	int sum = 0;
	BigDecimal* bd1, * bd2;
	
	if (a.digits.size() < b.digits.size())
	{
		bd1 = (BigDecimal*)&b;
		bd2 = (BigDecimal*)&a;
	}
	else
	{
		bd1 = (BigDecimal*)&a;
		bd2 = (BigDecimal*)&b;
	}
	
	res.digits.reserve(bd1->digits.size() + 1);

	int carry = 0;
	
	for (size_t i = 0; i < bd1->digits.size(); ++i) 
	{
		sum = bd1->digits[i] + carry;

		if (i < bd2->digits.size())
			sum += bd2->digits[i];

		if (sum >= 10)	
		{ 
			res.digits.push_back(sum - 10);
			carry = 1;
		}
		else
		{
			res.digits.push_back(sum);
			carry = 0;
		}
	}

	if (carry > 0)
		res.digits.push_back(1);

	return res;
}

BigDecimal BigDecimal::subAbs(const BigDecimal& a, const BigDecimal& b) //要求a>b
{
	BigDecimal res;
	res.digits.resize(a.digits.size());
	int borrow = 0;
	int diff;
	for (size_t i = 0; i < a.digits.size(); ++i) {
		diff = a.digits[i] - borrow;
		if (i < b.digits.size())
			diff -= b.digits[i];
		if (diff < 0)
		{
			diff += 10; 
			borrow = 1;
		}
		else
		{
			borrow = 0;
		}
		res.digits[i] = diff;
	}

	res.trim();

	return res;
}