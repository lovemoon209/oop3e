#include "Date.h"
#include <iostream>

#pragma pack(push, 1)
struct PackedDate {
  int f, s, t;
};
#pragma pack(pop)

int main() {
  setlocale(LC_ALL, "Ukrainian");

  std::cout << "Розмір Triad: " << sizeof(Triad) << std::endl;
  std::cout << "Розмір PackedDate (pack 1): " << sizeof(PackedDate) << "\n"
            << std::endl;

  Date d1(2023, 12, 31);
  std::cout << "Початкова дата d1: " << d1 << std::endl;

  std::cout << "Виконуємо d1++ (наступний день): ";
  ++d1;
  std::cout << d1 << std::endl;

  std::cout << "Додаємо 10 днів до d1: ";
  d1.addDays(10);
  std::cout << d1 << std::endl;

  std::cout << "\nКількість живих об'єктів (Object::count): "
            << Object::getCount() << std::endl;

  Date *arr = new Date[2];
  std::cout << "Створено масив з 2 об'єктів. Кількість: " << Object::getCount()
            << std::endl;

  delete[] arr;
  std::cout << "Масив видалено. Кількість: " << Object::getCount() << std::endl;

  return 0;
}