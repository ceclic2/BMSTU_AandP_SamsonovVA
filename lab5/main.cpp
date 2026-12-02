#include <iostream>
#include <vector>
#include<cstdlib>
#include<cmath>
using namespace std;

vector<vector<float>> MakeMatr(int a) {//функция создания матрицы
    vector<vector<float>> mass(a);
    for (int i = 0; i < a; i++) {
        vector<float> b(a);
        for (int j = 0; j < a; j++) {
            b[j] = rand() % 10;
        }
        mass[i] = b;
    }
    return mass;
}

int PrintMatr(vector<vector<float>> mass, int a) {
    for (int i = 0; i < a; i++) {
        for (int j = 0; j < a; j++){
            cout << mass[i][j] << "\t";
        }
        cout << endl;
    }
    return 0;
}
///----------------------------------------------------------
float Midle(vector<vector<float>> mass,int a) {
    double summ=0;
    for (int i = 0; i < a; i++) {
        for (int j = 0; j < a; j++) {
            summ += mass[i][j];
        }
    }
    return summ / (a * a);
}
///----------------------------------------------------------
float Disp(vector<vector<float>> mass,int a,float midl) {
    float summ=0;
    for (int i = 0; i < a; i++) {
        for (int j = 0; j < a; j++) {
            summ += pow(mass[i][j]-midl,2);
        }
    }
    return (summ / (a * a - 1));
}
///----------------------------------------------------------
int CorrectMatr(vector<vector<float>> mass, int a,float dis,float midl) {
    for (int i = 0; i < a; i++) {
        for (int j = 0; j < a; j++) {
            if ((abs(mass[i][j] - midl)) > sqrt(dis)) {
                mass[i][j] = midl;
            }
        }
    }
    return 0;
}





int main() {
    setlocale(LC_ALL, "RU");
    
    int a;
    cout << "Ведите кол-во строк и столбцов:"; cin >> a;
    
    vector<vector<float>> mass = MakeMatr(a);
    PrintMatr(mass, a);
    cout << endl;
    
    cout << "Средн. знач:"<< Midle(mass, a)<<endl;
    float midl = Midle(mass, a);
    cout << "Дисперсия:" << Disp(mass, a, midl) << endl;
    float dis = Disp(mass, a, midl);
    CorrectMatr(mass, a, dis, midl);
    return 0;
    
}
