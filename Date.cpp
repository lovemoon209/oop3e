#include "Date.h"

#include <iostream>
#include <stdexcept>

bool Date::isLeapYear(int year) {
  return (year % 400 == 0) || (year % 4 == 0 && year % 100 != 0);
}

int Date::daysInMonth(int year, int month) {
  static const int days[] = {31, 28, 31, 30, 31, 30, 31, 31, 30, 31, 30, 31};

  if (year <= 0) {
    throw std::invalid_argument("year must be positive");
  }
  if (month < 1 || month > 12) {
    throw std::invalid_argument("month must be in range [1, 12]");
  }

  if (month == 2 && isLeapYear(year)) {
    return 29;
  }
  return days[month - 1];
}

Date::Date() : Triad(1, 1, 1) {}

Date::Date(int year, int month, int day) : Triad(1, 1, 1) {
  Init(year, month, day);
}

Date::Date(const Date &other) : Triad(other) {}

Date &Date::operator=(const Date &other) {
  if (this != &other) {
    Init(other.getYear(), other.getMonth(), other.getDay());
  }
  return *this;
}

int Date::getYear() const { return getFirst(); }

int Date::getMonth() const { return getSecond(); }

int Date::getDay() const { return getThird(); }

void Date::setFirst(int value) { setYear(value); }

void Date::setSecond(int value) { setMonth(value); }

void Date::setThird(int value) { setDay(value); }

void Date::setYear(int value) {
  if (value <= 0) {
    throw std::invalid_argument("year must be positive");
  }

  const int currentMonth = Triad::getSecond();
  const int currentDay = Triad::getThird();

  Triad::setFirst(value);
  if (currentMonth >= 1 && currentMonth <= 12 && currentDay > 0) {
    const int maxDay = daysInMonth(value, currentMonth);
    if (currentDay > maxDay) {
      Triad::setThird(maxDay);
    }
  }
}

void Date::setMonth(int value) {
  if (value < 1 || value > 12) {
    throw std::invalid_argument("month must be in range [1, 12]");
  }

  const int year = Triad::getFirst();
  const int day = Triad::getThird();

  Triad::setSecond(value);
  if (year > 0 && day > 0) {
    const int maxDay = daysInMonth(year, value);
    if (day > maxDay) {
      Triad::setThird(maxDay);
    }
  }
}

void Date::setDay(int value) {
  const int year = Triad::getFirst();
  const int month = Triad::getSecond();

  if (value < 1 || value > daysInMonth(year, month)) {
    throw std::invalid_argument("day is out of range for the selected month");
  }

  Triad::setThird(value);
}

void Date::incrementFirst() { setYear(getYear() + 1); }

void Date::incrementSecond() {
  int year = getYear();
  int month = getMonth() + 1;
  if (month > 12) {
    month = 1;
    ++year;
  }

  Triad::setFirst(year);
  setMonth(month);
}

void Date::incrementThird() { addDays(1); }

void Date::decrementFirst() {
  if (getYear() == 1) {
    throw std::invalid_argument("year cannot be decremented below 1");
  }
  setYear(getYear() - 1);
}

void Date::decrementSecond() {
  int year = getYear();
  int month = getMonth() - 1;
  if (month < 1) {
    month = 12;
    if (year == 1) {
      throw std::invalid_argument("date cannot be decremented before year 1");
    }
    --year;
  }

  Triad::setFirst(year);
  setMonth(month);
}

void Date::decrementThird() {
  int year = getYear();
  int month = getMonth();
  int day = getDay() - 1;

  if (day >= 1) {
    setDay(day);
    return;
  }

  --month;
  if (month < 1) {
    month = 12;
    if (year == 1) {
      throw std::invalid_argument(
          "date cannot be decremented before 01.01.0001");
    }
    --year;
  }

  Triad::setFirst(year);
  Triad::setSecond(month);
  Triad::setThird(daysInMonth(year, month));
}

void Date::addDays(int days) {
  if (days < 0) {
    throw std::invalid_argument("days must be non-negative");
  }

  while (days > 0) {
    int day = getDay() + 1;
    int month = getMonth();
    int year = getYear();

    if (day > daysInMonth(year, month)) {
      day = 1;
      ++month;
      if (month > 12) {
        month = 1;
        ++year;
      }
    }

    Triad::setFirst(year);
    Triad::setSecond(month);
    Triad::setThird(day);
    --days;
  }
}

void Date::Init(int year, int month, int day) {
  setYear(year);
  setMonth(month);
  setDay(day);
}

void Date::Read() {
  int year = 0;
  int month = 0;
  int day = 0;

  std::cout << "Enter year, month, day: ";
  std::cin >> year >> month >> day;
  if (std::cin) {
    Init(year, month, day);
  }
}

void Date::Display() const { std::cout << toString() << '\n'; }

std::string Date::toString() const {
  return "Date(" + std::to_string(getYear()) + "." +
         std::to_string(getMonth()) + "." + std::to_string(getDay()) + ")";
}

Date::operator std::string() const { return toString(); }

Date &Date::operator++() {
  incrementFirst();
  incrementSecond();
  incrementThird();
  return *this;
}

Date Date::operator++(int) {
  Date copy(*this);
  ++(*this);
  return copy;
}

Date &Date::operator--() {
  decrementFirst();
  decrementSecond();
  decrementThird();
  return *this;
}

Date Date::operator--(int) {
  Date copy(*this);
  --(*this);
  return copy;
}
std::ostream &operator<<(std::ostream &out, const Date &value) {
  return out << value.toString();
}

std::istream &operator>>(std::istream &in, Date &value) {
  int first = 0;
  int second = 0;
  int third = 0;

  in >> first >> second >> third;
  if (in) {
    value.setFirst(first);
    value.setSecond(second);
    value.setThird(third);
  }
  return in;
}

bool operator==(const Date &d1, const Date &d2) {
  return d1.getYear() == d2.getYear() && d1.getMonth() == d2.getMonth() &&
         d1.getDay() == d2.getDay();
}
bool operator!=(const Date &d1, const Date &d2) { return !(d1 == d2); }

bool operator<(const Date &d1, const Date &d2) {
  if (d1.getYear() < d2.getYear())
    return true;
  if (d1.getYear() > d2.getYear())
    return false;
  if (d1.getMonth() < d2.getMonth())
    return true;
  if (d1.getMonth() > d2.getMonth())
    return false;
  return d1.getDay() < d2.getDay();
}
bool operator<=(const Date &d1, const Date &d2) {
  return (d1 < d2) || (d1 == d2);
}
bool operator>(const Date &d1, const Date &d2) { return d2 < d1; }
bool operator>=(const Date &d1, const Date &d2) { return !(d1 < d2); }