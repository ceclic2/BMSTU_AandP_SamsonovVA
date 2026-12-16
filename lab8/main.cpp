#include <chrono>
#include <iostream>
#include <random>
#include <utility>
using namespace std;

int partitionLomuto(int *a, int l, int r) {
  int pivot = a[r];
  int i = l - 1;
  for (int j = l; j < r; ++j)
    if (a[j] <= pivot)
      swap(a[++i], a[j]);
  swap(a[i + 1], a[r]);
  return i + 1;
}

void quickSort(int *a, int l, int r) {
  if (l >= r)
    return;
  int p = partitionLomuto(a, l, r);
  quickSort(a, l, p - 1);
  quickSort(a, p + 1, r);
}

void selectionSort(int a[], int n) {
  for (int i = 0; i < n - 1; ++i) {
    int minIdx = i;
    for (int j = i + 1; j < n; ++j) {
      if (a[j] < a[minIdx])
        minIdx = j;
    }
    if (minIdx != i)
      swap(a[i], a[minIdx]);
  }
}

void bubbleSort(int a[], int n) {
  bool swapped = true;
  for (int pass = 0; swapped && pass < n - 1; ++pass) {
    swapped = false;
    for (int j = 0; j < n - 1 - pass; ++j) {
      if (a[j] > a[j + 1]) {
        swap(a[j], a[j + 1]);
        swapped = true;
      }
    }
    if (!swapped)
      break;
  }
}

void insertionSort(int a[], int n) {
  for (int i = 1; i < n; ++i) {
    int key = a[i];
    int j = i - 1;
    while (j >= 0 && a[j] > key) {
      a[j + 1] = a[j];
      --j;
    }
    a[j + 1] = key;
  }
}

void shakerSort(int a[], int n) {
    int left = 0;
    int right = n-1;
    bool swapped = true;
    while (swapped){
        swapped = false;
        for (int j = left; j < right; ++j)
            if (a[j] > a[j + 1]) {
                swap(a[j],a[j+1]);
                swapped = true;
            }
        --right;
        if (!swapped) break;
        swapped = false;
        for (int j = right; j > left; --j)
            if (a[j-1]>a[j]){
                swap(a[j-1],a[j]);
                swapped = true;
            }
        ++left;
    }
}

bool isSorted(int a[], int n) {
    for (int i = 0; i < n - 1; ++i)
        if (a[i] > a[i + 1]) return false;
    return true;
}

void makeNearlySorted(int a[], int n, mt19937 &gen){
    insertionSort(a,n);
    uniform_int_distribution<int> pos(0, n - 1);
    int swaps = n / 100;
    if (swaps < 1) swaps = 1;
    for (int i = 0; i < swaps; ++i) swap(a[pos(gen)],a[pos(gen)]);
}

int main() {
  int N = 50000;
  int *a = new int[N];
  int *b = new int[N];
  mt19937 gen(42);
  uniform_int_distribution<int> dist(0, 1000000);
  for (int n : {10, 50, 200, 500}) {
    double sel = 0, bub = 0, ins = 0, quick = 0;
    for (int j = 0; j < 5; ++j) {

        for (int i = 0; i < n; ++i) 
          a[i] = dist(gen);

        for (int i = 0; i < n; ++i)
            b[i] = a[i];
        auto t1 = chrono::high_resolution_clock::now();
        selectionSort(b, n);
        auto t2 = chrono::high_resolution_clock::now();
        sel += chrono::duration<double, milli>(t2 - t1).count();
        if (!isSorted(b, n)) cout << "ОШИБКА: selectionSort\n";

        for (int i = 0; i < n; ++i)
            b[i] = a[i];
        t1 = chrono::high_resolution_clock::now();
        bubbleSort(b, n);
        t2 = chrono::high_resolution_clock::now();
        bub += chrono::duration<double, milli>(t2 - t1).count();
        if (!isSorted(b, n)) cout << "ОШИБКА: bubbleSort\n";

        for (int i = 0; i < n; ++i)
            b[i] = a[i];
        t1 = chrono::high_resolution_clock::now();
        insertionSort(b, n);
        t2 = chrono::high_resolution_clock::now();
        ins += chrono::duration<double, milli>(t2 - t1).count();
        if (!isSorted(b, n)) cout << "ОШИБКА: insertionSort\n";

        for (int i = 0; i < n; ++i)
            b[i] = a[i];
        t1 = chrono::high_resolution_clock::now();
        quickSort(b, 0, n - 1);
        t2 = chrono::high_resolution_clock::now();
        quick += chrono::duration<double, milli>(t2 - t1).count();
        if (!isSorted(b, n)) cout << "ОШИБКА: quickSort\n";
    }

    cout << "selectionSort N=" << n << ": " << sel / 5 << " ms\n";
    cout << "bubbleSort N=" << n << ": " << bub / 5 << " ms\n";
    cout << "insertionSort N=" << n << ": " << ins / 5 << " ms\n";
    cout << "QuickSort N=" << n << ": " << quick / 5 << " ms\n" << endl;
  }

  for (int n : {10, 50, 200, 500}) {
    double bubNear = 0, shkNear = 0;
    for (int j = 0; j < 5; ++j) {
      for (int i = 0; i < n; ++i)
        a[i] = dist(gen);
      makeNearlySorted(a, n, gen);

      for (int i = 0; i < n; ++i)
        b[i] = a[i];
      auto t1 = chrono::high_resolution_clock::now();
      bubbleSort(b, n);
      auto t2 = chrono::high_resolution_clock::now();
      bubNear += chrono::duration<double, milli>(t2 - t1).count();

      for (int i = 0; i < n; ++i)
        b[i] = a[i];
      t1 = chrono::high_resolution_clock::now();
      shakerSort(b, n);
      t2 = chrono::high_resolution_clock::now();
      shkNear += chrono::duration<double, milli>(t2 - t1).count();
    }
    cout << "Почти отсортированный N=" << n << ":\n";
    cout << "  bubbleSort: " << bubNear / 5 << " ms\n";
    cout << "  shakerSort: " << shkNear / 5 << " ms\n" << endl;
  }

  delete[] a;
  delete[] b;
  return 0;
}
