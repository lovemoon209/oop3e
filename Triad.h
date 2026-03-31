#pragma once

#include "Object.h"

#include <iosfwd>
#include <string>

class Triad : public Object {
private:
  int first_;
  int second_;
  int third_;

protected:
  static void requireNonNegative(int value, const std::string &fieldName);

public:
  Triad();
  Triad(int first, int second, int third);
  Triad(const Triad &other);
  virtual ~Triad() = default;

  Triad &operator=(const Triad &other);

  int getFirst() const;
  int getSecond() const;
  int getThird() const;

  virtual void setFirst(int value);
  virtual void setSecond(int value);
  virtual void setThird(int value);

  virtual void incrementFirst();
  virtual void incrementSecond();
  virtual void incrementThird();
  virtual void decrementFirst();
  virtual void decrementSecond();
  virtual void decrementThird();

  void Init(int first, int second, int third);
  void Read();
  void Display() const;
  virtual std::string toString() const;
  virtual operator std::string() const;

  virtual Triad &operator++();
  Triad operator++(int);
  virtual Triad &operator--();
  Triad operator--(int);

  friend bool operator==(const Triad &t1, const Triad &t2);
  friend bool operator!=(const Triad &t1, const Triad &t2);
  friend bool operator<(const Triad &t1, const Triad &t2);
  friend bool operator<=(const Triad &t1, const Triad &t2);
  friend bool operator>(const Triad &t1, const Triad &t2);
  friend bool operator>=(const Triad &t1, const Triad &t2);

  friend std::ostream &operator<<(std::ostream &out, const Triad &value);
  friend std::istream &operator>>(std::istream &in, Triad &value);
};
