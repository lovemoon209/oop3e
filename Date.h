#pragma once

#include "Triad.h"

class Date : public Triad {
private:
  static int daysInMonth(int year, int month);

public:
  Date();
  Date(int year, int month, int day);
  Date(const Date &other);
  ~Date() override = default;

  Date &operator=(const Date &other);

  static bool isLeapYear(int year);

  int getYear() const;
  int getMonth() const;
  int getDay() const;

  void setFirst(int value) override;
  void setSecond(int value) override;
  void setThird(int value) override;

  void setYear(int value);
  void setMonth(int value);
  void setDay(int value);

  void incrementFirst() override;
  void incrementSecond() override;
  void incrementThird() override;
  void decrementFirst() override;
  void decrementSecond() override;
  void decrementThird() override;

  void addDays(int days);

  void Init(int year, int month, int day);
  void Read();
  void Display() const;
  std::string toString() const override;
  operator std::string() const override;

  Date &operator++() override;
  Date operator++(int);
  Date &operator--() override;
  Date operator--(int);
  friend bool operator==(const Date &d1, const Date &d2);
  friend bool operator!=(const Date &d1, const Date &d2);
  friend bool operator<(const Date &d1, const Date &d2);
  friend bool operator<=(const Date &d1, const Date &d2);
  friend bool operator>(const Date &d1, const Date &d2);
  friend bool operator>=(const Date &d1, const Date &d2);

  friend std::ostream &operator<<(std::ostream &out, const Date &value);
  friend std::istream &operator>>(std::istream &in, Date &value);
};
