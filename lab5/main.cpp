#include <iostream>
#include <vector>
#include <cstdlib>
using namespace std;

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

int PrintMatr(vector<vector<float>> mass, int a, int b) {
    for (int i = 0; i < a; i++) {
        for (int j = 0; j < b; j++){
            cout << mass[i][j] << "\t";
        }
        cout << endl;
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





int main() {
    setlocale(LC_ALL, "RU");
    
    int a, b;
    cout << "Введите кол-во строк:"; cin >> a;
    cout << "Введите кол-во столбцов: "; cin >> b;
    
    vector<vector<float>> mass = MakeMatr(a, b);
    PrintMatr(mass, a, b);
    cout << endl;

    cout << "Кол-во строк с хотя бы одним нулевым элементом: " << Null(mass, a, b) << endl;
    int n = Seriya(mass, a, b)[0];
    int k = Seriya(mass, a, b)[1];
    cout << "Столбец с самой длинной серией повторяющихся чисел и её длина: " << n << ", " << k << endl;

    return 0;
}