/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   Fixed.cpp                                          :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: iecer < iecer@student.42kocaeli.com.tr>    +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2025/03/04 00:11:59 by iecer             #+#    #+#             */
/*   Updated: 2025/03/04 02:52:57 by iecer            ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "Fixed.hpp"

Fixed::Fixed() : value(0) {}

Fixed::~Fixed() {}

Fixed::Fixed(const Fixed& fix)
{
	*this = fix;
}

Fixed::Fixed(const float float_val)
{
	this->value = (int)roundf(float_val * (1 << fractional_bits));
}

Fixed::Fixed(const int int_val)
{
	this->value = int_val << fractional_bits;
}

float Fixed::toFloat(void) const
{
	return ((float)this->value / (float)(1 << fractional_bits));
}

int Fixed::toInt(void) const
{
	return (this->value >> fractional_bits);
}

int Fixed::getRawBits(void) const
{
	return value;
}

void Fixed::setRawBits(int const raw)
{
	value = raw;
}

std::ostream &operator<<(std::ostream& out, const Fixed& fix)
{
	out << fix.toFloat();
	return out;
}

Fixed& Fixed::operator=(const Fixed& fix)
{
	this->setRawBits(fix.getRawBits());
	return *this;
}

bool Fixed::operator<(const Fixed& other) const
{
	return value < other.getRawBits();
}

bool Fixed::operator>(const Fixed& other) const
{
	return value > other.getRawBits();
}

bool Fixed::operator>=(const Fixed& other) const
{
	return value >= other.getRawBits();
}

bool Fixed::operator<=(const Fixed& other) const
{
	return value <= other.getRawBits();
}

bool Fixed::operator!=(const Fixed& other) const
{
	return value != other.getRawBits();
}

bool Fixed::operator==(const Fixed& other) const
{
	return value == other.getRawBits();
}

Fixed Fixed::operator*(const Fixed& other) const
{
	return Fixed(toFloat() * other.toFloat());
}

Fixed Fixed::operator+(const Fixed& other) const
{
	return Fixed(toFloat() + other.toFloat());
}

Fixed Fixed::operator-(const Fixed& other) const
{
	return Fixed(toFloat() - other.toFloat());
}

Fixed Fixed::operator/(const Fixed& other) const
{
	return Fixed(toFloat() - other.toFloat());
}

Fixed& Fixed::operator--()
{
	value -= -1;
	return *this;
}

Fixed Fixed::operator--(int)
{
	Fixed temp = *this;
	value -= -1;
	return temp;
}

Fixed& Fixed::operator++()
{
	value +=1;
	return *this;
}

Fixed Fixed::operator++(int)
{
	Fixed temp = *this;
	value += 1;
	return temp;
}

Fixed& Fixed::max(Fixed& a, Fixed& b)
{
	return (a > b ? a : b);
}

const Fixed& Fixed::max(const Fixed& a, const Fixed& b)
{
	return (a > b ? a : b);
}

Fixed& Fixed::min(Fixed& a, Fixed& b)
{
	return (a < b ? a : b);
}

const Fixed& Fixed::min(const Fixed& a, const Fixed& b)
{
	return (a < b ? a : b);
}
