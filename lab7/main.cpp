#include <random>
#include <iostream>
#include <chrono>
#include <utility> 
using namespace std;

long long fact(int n){
    if(n<=1){return 1;}
    else{return n*(fact(n-1));}
}

int summ_n(int x){
    if (x<10){ return x; }
    else{ return (x%10+summ_n(x/10)); }
}

void task1() {
    cout << "Введите значение n (n >= 0): ";
    int n = 0;
    if(!(cin >> n) or (n<0)){
        cout << "Некорректный ввод" << endl;
        return;
    }
    cout << "Факториал заданного числа: " << fact(n) << endl;

    cout << "Введите значение X (натуральное число): ";
    int X;
    if (!(cin >> X) or (X <= 0)) {
        cout << "Некорректный ввод" << endl;
        return;
    }
    cout << "Сумма цифр числа X: " << summ_n(X) << endl;
}

int moves = 0;
void hanoi (int n, int A, int B, int C){
    if (n==0){ return; }
    hanoi(n-1,A,C,B);
    cout << A << " -> " << C << endl;
    ++moves;
    hanoi(n-1,B,A,C);
}

void task2(){
    cout << "Введите число дисков n (1 <= n <= 60): ";
    int n;
    if (!(cin >> n) or (n<1) or (n>60)){
        cout << "Некорректный ввод" << endl;
        return;
    }
    moves = 0;
    hanoi(n,1,2,3);
    long long expect = (1LL << n) - 1;
    cout << "Всего ходов: " << moves << " (Ожидалось 2^n - 1 = " << expect << ")" << endl;
}

int partitionLomuto(int *a, int l, int r) { // r – включительно
  int pivot = a[r];
  int i = l - 1;
  for (int j = l; j < r; ++j)
    if (a[j] <= pivot)
      swap(a[++i], a[j]);
  swap(a[i + 1], a[r]);
  return i + 1; // позиция опорного
}

void quickSort(int *a, int l, int r) {
  if (l >= r)
    return;
  int p = partitionLomuto(a, l, r);
  quickSort(a, l, p - 1);
  quickSort(a, p + 1, r);
} // база: 0 или 1 элемент

void selectionSort(int *a, int n) {
  for (int i = 0; i < n - 1; ++i) {
    int mn = i;
    for (int j = i + 1; j < n; ++j)
      if (a[j] < a[mn])
        mn = j;
    swap(a[i], a[mn]);
  }
}

void task3(){
    const int N = 20000;
    int *a = new int[N];
    mt19937 gen(42);
    uniform_int_distribution<int> dist(0, 1000000);
    for (int n : {1000, 5000, 20000}) {
      for (int i = 0; i < n; ++i)
        a[i] = dist(gen);
      auto t1 = chrono::high_resolution_clock::now();
      quickSort(a, 0, n - 1);
      auto t2 = chrono::high_resolution_clock::now();
      cout << "quickSort N=" << n << ": "
           << chrono::duration<double, milli>(t2 - t1).count() << " ms\n";
      // аналогично замерьте selectionSort и сравните
      t1 = chrono::high_resolution_clock::now();
      selectionSort(a, n);
      t2= chrono::high_resolution_clock::now();
      cout << "selectionSort N=" << n << ": "
           << chrono::duration<double, milli>(t2 - t1).count() << " ms\n";
    }
    delete[] a;
}

int main(){

    cout << "Выберите задачу (1 - рекурсивные вычисления, 2 - Ханойские башни, 3 - быстрая сортировка): ";
    int choice;
    if (!(cin >> choice)){
        cout << "Некорректный ввод" << endl;
        return 1;
    }
    switch(choice) {
        case 1: task1(); break;
        case 2: task2(); break;
        case 3: task3(); break;
        default: cout << "Неверный выбор" << endl; return 1;
    }
    
    return 0;
}
