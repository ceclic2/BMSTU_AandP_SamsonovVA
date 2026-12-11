#include <iostream>
#include <fstream>
#include <cmath>
#include <vector>
using namespace std;



double f1(float a){
    return ((a + 2) / pow(2 * a, 0.5) - a / (pow(2 * a, 0.5) + 2) + 2 / (a - pow(2 * a, 0.5))) * ((pow(a, 0.5) - pow(2, 0.5)) / (a + 2));
}
double f2(float a){
    return 1 / (pow(a, 0.5) + pow(2, 0.5));
}

vector<vector<float>> MakeMatr(int a, int b) {//функция создания матрицы
    vector<vector<float>> mass(a);
    for (int i = 0; i < a; i++) {
        vector<float> c(b);
        for (int j = 0; j < b; j++) {
            c[j] = rand() % 10;
        }
        mass[i] = c;
    }
    return mass;
}

int PrintMatr(vector<vector<float>> mass, int a, int b, ofstream &fout) {
    for (int i = 0; i < a; i++) {
        for (int j = 0; j < b; j++){
            fout << mass[i][j] << "\t";
        }
        fout << endl;
    }
    return 0;
}

int Null(vector<vector<float>> mass, int a, int b) {
    int k=0;
    for (int i = 0; i < a; i++) {
        for (int j = 0; j < b; j++) {
            if (mass[i][j]==0){
                k++;
                break;
            } 
        }
    }
    return k;
}

vector<int> Seriya(vector<vector<float>> mass, int a, int b) {
    int k=0;
    int n=0;
    for (int j = 0; j < b; j++) {
        int m = 1;
        for (int i = 1; i < a; i++) {
            if (mass[i][j]==mass[i-1][j]) m++;
            else{
                if (k<m){k=m;n=j+1;}
                m=1;
            }
        }
        if (k<m){k=m;n=j+1;}
    }
    vector<int> man(2);
    man[0] = n;
    man[1] = k;
    return man;
}

int main()
{

    // №1
    float f;
    double z;

    ifstream fin1("lab1_in.txt");
    ofstream fout1("lab1_out.txt");

    while(fin1 >> f){
    fout1 << "Результат вычисления: Z1 = " << f1(f) << " a = " << f << endl;
    fout1 << "Результат вычисления: Z2 = " << f2(f) << " a = " << f << endl << endl;
    }
    fin1.close();
    fout1.close();

    // №4
    ifstream fin4("lab4_in.txt");
    ofstream fout4("lab4_out.txt");

    // Ввод значений
    int N,C;
    while(fin4 >> N >> C){
  
    if (N <= 0 || N > 30) {
      fout4 << "Некорректное значение N (N=30)" << endl;
      N = 30;
    }
  
    // заполнение массива
    double arr[N];
    for (int i = 0; i < N; i++) {
      arr[i] = -5 + rand() % (11);
      fout4 << i + 1 << ".) " << arr[i] << endl;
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
    fout4 << "Количество элементов меньше C: " << k << endl;
  
    // Подсчёт суммы
    int sum = 0;
    for (int i = N-1; i >= 0 && arr[i]>0; i--) sum += arr[i];
    fout4 << "Сумма элементов после последнего отрицательного: " << sum << endl;
  
    // Сортировка
    double d = 0.2 * fabs(x1);
    fout4 << "Отсортированный массив: ";
    for (int i = 0; i < N; i++) if(abs(arr[i]-x1)<=d) fout4 << arr[i] << " ";
    for (int i = 0; i < N; i++) if(abs(arr[i]-x1)>d) fout4 << arr[i] << " ";
    fout4 << endl;
    }
    
    fin4.close();
    fout4.close();

    // №5
    ifstream fin5("lab5_in.txt");
    ofstream fout5("lab5_out.txt");
    int a, b;
    while (fin5 >> a >> b){
    vector<vector<float>> mass = MakeMatr(a, b);
    PrintMatr(mass, a, b, fout5);
    fout5 << endl;

    fout5 << "Кол-во строк с хотя бы одним нулевым элементом: " << Null(mass, a, b) << endl;
    int n = Seriya(mass, a, b)[0];
    int k = Seriya(mass, a, b)[1];
    fout5 << "Столбец с самой длинной серией повторяющихся чисел и её длина: " << n << ", " << k << endl;

    fin5.close();
    fout5.close();
    }
    
    return 0;
}
