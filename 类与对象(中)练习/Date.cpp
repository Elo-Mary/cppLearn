#include"Date.h"
#include <iostream>

Date::Date(int year, int month, int day) {
	_year = year;
	_month = month;
	_day = day;
	if (!CheckDate()) {
		std::cout << "Wrong Date! " << *this << std::endl;
	}
}

bool Date::CheckDate()
{
	if (_year < 0 || _month < 1 || _month > 12 || _day < 1 || _day > GetMonthDay(_year, _month))
		return false;
	return true;
}

Date Date::operator+(int day) const
{
	Date tmp(*this);
	tmp += day;
	return tmp;
}

Date& Date::operator+=(int day) 
{
	if (day < 0){
		return *this -= -day;
	}
	_day += day;
	while (_day > GetMonthDay(_year, _month)) {
		_day -= GetMonthDay(_year, _month);
		_month++;
		while (_month > 12) { _month -= 12; _year++; }
	}
	return *this;
}

Date Date::operator-(int day) const
{
	Date tmp(*this);
	tmp -= day;
	return tmp;
}

Date& Date::operator-=(int day)
{
	if (day < 0) {
		return *this += -day;
	}
	_day -= day;
	while (_day < 1) {
		_month--;
		while (_month < 1) { _year--; _month += 12; }
		_day += GetMonthDay(_year, _month);
	}
	return *this;
}

int Date::operator-(const Date& d)
{
	if (*this == d) return 0;
	int cnt = 0;
	Date bd(*this > d ? *this : d); //big date
	Date sd(*this < d ? *this : d); //small date
	for (int i = sd._year; i < bd._year; i++) {
		cnt += (isLeapYear(i) ? 366 : 365);
	}
	int bdDay = 0, sdDay = 0; // how much day from (year,1,1) to (year,month,day)
	for (int i = 1; i < bd._month; i++) {
		bdDay += GetMonthDay(bd._year, i);
	}
	bdDay += bd._day;
	for (int i = 1; i < sd._month; i++) {
		sdDay += GetMonthDay(sd._year, i);
	}
	sdDay += sd._day;
	cnt += (bdDay - sdDay);
	if (*this < d)
		cnt = -cnt;
	return cnt;
}

bool Date::operator==(const Date& d) const
{
	if (_year == d._year && _month == d._month && _day == d._day)
		return true;
	return false;
}

bool Date::operator!=(const Date& d) const
{
	return !(*this == d);
}

bool Date::operator<(const Date& d) const
{
	if (_year != d._year) return _year < d._year;
	if (_month != d._month) return _month < d._month;
	return _day < d._day;
}

bool Date::operator<=(const Date& d) const
{
	return ((*this < d) || (*this == d));
}

bool Date::operator>(const Date& d) const
{
	return !(*this <= d);
}

bool Date::operator>=(const Date& d) const
{
	return ((*this > d) || (*this == d));
}

Date& Date::operator++()
{
	*this += 1;
	return *this;
}

Date Date::operator++(int)
{
	Date tmp(*this);
	*this += 1;
	return tmp;
}

Date& Date::operator--()
{
	*this -= 1;
	return *this;
}

Date Date::operator--(int)
{
	Date tmp(*this);
	*this -= 1;
	return tmp;
}

void Date::Print() const {
	std::cout << _year << '/' << _month << '/' << _day << std::endl;
}

ostream& operator<<(ostream& out, const Date& d)
{
	out << d._year << "年" << d._month << "月" << d._day << "日" << endl;
	return out;
}
//重载<<和>>时，需要重载为全局函数，因为重载为成员函数，this指针默认抢占了第一个形参位置，
//第一个形参位置是左侧运算对象，调用时就变成了对象<<cout，不符合使用习惯和可读性。
//重载为全局函数把ostream/istream放到第一个形参位置就可以了，第二个形参位置当类类型对象。

istream& operator>>(istream& in, Date& d)
{
	while (true) {
		std::cout << "please input the Date: ";
		in >> d._year >> d._month >> d._day;
		if (d.CheckDate()) break;
		else {
			std::cout << "Wrong Date! please input agant: ";
		}
	}
	return in;
}

