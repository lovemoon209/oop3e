#pragma once

class Object {
private:
  static int count_;

public:
  Object();
  Object(const Object &other);
  virtual ~Object();

  static int getCount();
};
