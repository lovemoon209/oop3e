#include "Object.h"

int Object::count_ = 0;

Object::Object() { ++count_; }

Object::Object(const Object &) { ++count_; }

Object::~Object() { --count_; }

int Object::getCount() { return count_; }
