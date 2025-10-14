#pragma once
#include<cassert>
#include<iostream>
using namespace std;

class Date
{
	friend ostream& operator<<(ostream& out, const Date& d);
	friend istream& operator>>(istream& in, Date& d);
public:
	int GetMonthDay(int year, int month) {
		assert(month > 0 && month < 13);
		static int monthDay[13] = { -1,31,28,31,30,31,30,31,31,30,31,30,31 };
		if (month == 2 && isLeapYear(year))
			return 29;
		return monthDay[month];
	}
	static bool isLeapYear(int year) {
		return ((year % 4 == 0 && year % 100) || year % 400 == 0);
	}
	Date(int year = 1, int month = 1, int day = 1);
	bool CheckDate();
	void Print() const;
	Date operator=(const Date& d) {
		if (this != &d) {
			_year = d._year;
			_month = d._month;
			_day = d._day;
		}
		return *this;
	}
	Date operator+(int day) const;
	Date& operator+=(int day);
	Date operator-(int day) const;
	Date& operator-=(int day);
	int operator-(const Date& d);
	bool operator==(const Date& d) const;
	bool operator!=(const Date& d) const;
	bool operator<(const Date& d) const;
	bool operator<=(const Date& d) const;
	bool operator>(const Date& d) const;
	bool operator>=(const Date& d) const;
	Date& operator++(); //前置
	Date operator++(int); //后置
	Date& operator--();
	Date operator--(int);
	Date* operator&() {
		return this;
	}
	const Date* operator&()const {
		return this;
	}

	//ostream& operator<<(ostream& out) //二元运算符的左侧参数默认为第1个参数,右侧为第2个参数,因此这种写法要 d1 << cout 来调用
	//{
	//	out << _year << "年" << _month << "月" << _day << "日" << endl;
	//	return out;
	//}

private:
	int _year;
	int _month;
	int _day;
};

ostream& operator<<(ostream& out, const Date& d);
istream& operator>>(istream& in, Date& d);

