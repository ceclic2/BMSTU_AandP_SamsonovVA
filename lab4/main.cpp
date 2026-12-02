#include <cmath>
#include <cstdlib>
#include <iostream>
using namespace std;

int main() {
  // Ввод значений
  int N,C;
  cout << "Введите значение N (N>0): "; cin >> N;
  cout << "Введите значение C: "; cin >> C;

  if ((0 <= N) or (N > 30)) {
    cout << "Некоректнное значение N (N=30)" << endl;
    N = 30;
  }

  // заполнение массива
  double arr[N];
  for (int i = 0; i < N; i++) {
    arr[i] = -5 + rand() % (11);
    cout << i + 1 << ".) " << arr[i] << endl;
  }

  
  double x1 = -5;    // x1 - максимальное значение
  for (int i = 0; i < N; i++) {
    if (arr[i] > x1) {
      x1 = arr[i];
      if (x1 == 5) break;
    }
  }

  // Подсчёт кол-ва
  double k = 0;
  for (int i = 0; i < N; i++) if (arr[i] < C) ++k;
  cout << "Количество элементов меньше C: " << k << endl;

  // Подсчёт суммы
  int sum = 0;
  for (int i = N-1; arr[i]>0; i--) sum += arr[i];
  cout << "Cумма элементов после последнего отрицательного: " << sum << endl;

  // Сортировка
  double d = 0.2 * fabs(x1);
  cout << "Отсортированный массив: ";
  for (int i = 0; i < N; i++) if(abs(arr[i]-x1)<=d) cout << arr[i] << " ";
  for (int i = 0; i < N; i++) if(abs(arr[i]-x1)>d) cout << arr[i] << " ";
  cout << endl;
  
  return 0;
}
