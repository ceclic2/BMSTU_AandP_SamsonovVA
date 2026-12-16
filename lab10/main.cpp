#include <iomanip>
#include <iostream>
#include <cstddef>
#include <clocale>
using namespace std;

struct Date {
  int day;
  int month;
  int year;
};
bool IsLeapYear(int year) {
  return (year % 400 == 0) or ((year % 4 == 0) and (year % 100 != 0));
}

int DaysInMonth(int month, int year) {
  switch (month) {
  case 2:
    return IsLeapYear(year) ? 29 : 28;
  case 4:
  case 6:
  case 9:
  case 11:
    return 30;
  default:
    return 31;
  }
}

bool CorrectDate(const Date &date) {
  if ((date.year < 1) or (date.month < 1) or (date.month > 12))
    return false;
  return (date.day >= 1) and (date.day <= DaysInMonth(date.month, date.year));
}

void InputDate(Date &date) {
  while (!CorrectDate(date)) {
    cout << "Введите дату (день месяц год): ";
    if (!(cin >> date.day >> date.month >> date.year)) {
      if(cin.eof()) exit(1);
      cin.clear();
      while (cin.get() != '\n');
      continue;
    }
    if (!CorrectDate(date)) {
      cout << "Некорректная дата. Повторите ввод." << endl;
    }
  }
}

void PrintDate(const Date &date) {
  cout << setfill('0') << setw(2) << date.day << "." << setw(2) << date.month
       << "." << setw(4) << date.year << setfill(' ');
}

int DateToDays(const Date &date) {
  int y = date.year - 1;
  int days = y * 365 + y / 4 - y / 100 + y / 400;
  for (int m = 1; m < date.month; m++)
    days += DaysInMonth(m, date.year);
  return days + date.day;
}

int DiffDays(const Date &first, const Date &second) {
  int diff = DateToDays(first) - DateToDays(second);
  return diff < 0 ? -diff : diff;
}

int main() {
  setlocale(LC_ALL, "ru_RU.UTF-8");
  Date first = {};
  Date second = {};

  cout << "sizeof(Date) = " << sizeof(Date)
       << ", alignof(Date) = " << alignof(Date) << endl;
  cout << "offsetof: day = " << offsetof(Date, day)
       << ", month = " << offsetof(Date, month)
       << ", year = " << offsetof(Date, year) << endl;

  InputDate(first);
  InputDate(second);

  cout << "Первая дата: ";
  PrintDate(first);
  cout << endl;
  cout << "Вторая дата: ";
  PrintDate(second);
  cout << endl;
  cout << "Разность: " << DiffDays(first, second) << " дн." << endl;

  return 0;
}
