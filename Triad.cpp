#include "Triad.h"
#include "Object.h"
#include <iostream>
#include <stdexcept>

void Triad::requireNonNegative(int value, const std::string &fieldName) {
  if (value < 0) {
    throw std::invalid_argument(fieldName + " must be non-negative");
  }
}

Triad::Triad() : Object(), first_(0), second_(0), third_(0) {
  Init(first_, second_, third_);
}

Triad::Triad(int first, int second, int third)
    : Object(), first_(0), second_(0), third_(0) {
  Init(first, second, third);
}

Triad::Triad(const Triad &other)
    : Object(other), first_(other.first_), second_(other.second_),
      third_(other.third_) {}

Triad &Triad::operator=(const Triad &other) {
  if (this != &other) {
    setFirst(other.first_);
    setSecond(other.second_);
    setThird(other.third_);
  }
  return *this;
}

int Triad::getFirst() const { return first_; }

int Triad::getSecond() const { return second_; }

int Triad::getThird() const { return third_; }

void Triad::setFirst(int value) {
  requireNonNegative(value, "first");
  first_ = value;
}

void Triad::setSecond(int value) {
  requireNonNegative(value, "second");
  second_ = value;
}

void Triad::setThird(int value) {
  requireNonNegative(value, "third");
  third_ = value;
}

void Triad::incrementFirst() { setFirst(getFirst() + 1); }

void Triad::incrementSecond() { setSecond(getSecond() + 1); }

void Triad::incrementThird() { setThird(getThird() + 1); }

void Triad::decrementFirst() {
  if (getFirst() == 0) {
    throw std::invalid_argument("first cannot be decremented below zero");
  }
  setFirst(getFirst() - 1);
}

void Triad::decrementSecond() {
  if (getSecond() == 0) {
    throw std::invalid_argument("second cannot be decremented below zero");
  }
  setSecond(getSecond() - 1);
}

void Triad::decrementThird() {
  if (getThird() == 0) {
    throw std::invalid_argument("third cannot be decremented below zero");
  }
  setThird(getThird() - 1);
}

void Triad::Init(int first, int second, int third) {
  setFirst(first);
  setSecond(second);
  setThird(third);
}

void Triad::Read() {
  int first = 0;
  int second = 0;
  int third = 0;

  std::cout << "Enter first, second, third: ";
  std::cin >> first >> second >> third;
  if (std::cin) {
    Init(first, second, third);
  }
}

void Triad::Display() const { std::cout << toString() << '\n'; }

std::string Triad::toString() const {
  return "Triad(" + std::to_string(getFirst()) + ", " +
         std::to_string(getSecond()) + ", " + std::to_string(getThird()) + ")";
}

Triad::operator std::string() const { return toString(); }

Triad &Triad::operator++() {
  incrementFirst();
  incrementSecond();
  incrementThird();
  return *this;
}

Triad Triad::operator++(int) {
  Triad copy(*this);
  ++(*this);
  return copy;
}

Triad &Triad::operator--() {
  decrementFirst();
  decrementSecond();
  decrementThird();
  return *this;
}

Triad Triad::operator--(int) {
  Triad copy(*this);
  --(*this);
  return copy;
}

std::ostream &operator<<(std::ostream &out, const Triad &value) {
  return out << value.toString();
}

std::istream &operator>>(std::istream &in, Triad &value) {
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

bool operator==(const Triad &t1, const Triad &t2) {
  return t1.first_ == t2.first_ && t1.second_ == t2.second_ &&
         t1.third_ == t2.third_;
}
bool operator!=(const Triad &t1, const Triad &t2) { return !(t1 == t2); }

bool operator<(const Triad &t1, const Triad &t2) {
  if (t1.first_ < t2.first_)
    return true;
  if (t1.first_ > t2.first_)
    return false;
  if (t1.second_ < t2.second_)
    return true;
  if (t1.second_ > t2.second_)
    return false;
  return t1.third_ < t2.third_;
}
bool operator<=(const Triad &t1, const Triad &t2) {
  return (t1 < t2) || (t1 == t2);
}
bool operator>(const Triad &t1, const Triad &t2) { return t2 < t1; }
bool operator>=(const Triad &t1, const Triad &t2) { return !(t1 < t2); }