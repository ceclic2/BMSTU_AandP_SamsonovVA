#include <iostream>
#include <cmath>
using namespace std;

bool func(float x, float y, float R)
{
    bool a=((pow(x+R,2)+pow(y+R,2))<=R*R) && (x<=y);
    bool b=((pow(x-R,2)+pow(y-R,2))<=R*R) && (y<=x);
    return a||b;
}

int main()
{
    // Задание №1
    
    float n, k, dx, y, x;

    cout << "Введите значение шага: ";
    cin >> dx;
    cout << "Введите начало цикла: ";
    cin >> n;
    cout << "Введите конец цикла: ";
    cin >> k;

    x = n;
    cout << " X    Y " << endl << "--------" << endl;
    while (x <= k)
    {
        if(x<=-2) y=-x-2;
        else if(x<=0) y=pow(1-pow(x+1,2),0.5);
        else if(x<=4) y=0-pow(4-pow(x-2,2),0.5);
        else if(x<=6) y=0-0.5*x+2;
        else y=-1;

        cout << x << "    " << y << endl;
        x += dx;
    }

    // Задание №2
    float R;
    
    cout << "Введите значение R (R>0): "; cin >> R;
    cout << "Выстрелы по мишени:" << endl << "№   X   Y   Результат" << endl;

    n=-2*R;
    k=2*R;

    int hits = 0;
    for(int i = 0; i < 10; ++i){
        x=n+(k-n)*(rand()%11)/10;
        y=n+(k-n)*(rand()%11)/10;
        if(func(x,y,R)) ++hits;
        cout << i+1 << "   " << x << "   " << y << "   "; 
        if(func(x,y,R)) cout << "Попадание" << endl;
        else cout << "Не попал" << endl;
        
    }
    cout << hits << " попаданий из 10 выстрелов" << endl << endl;
    

    // Залание №3
    float nx,kx,eps;

    cout << "Введите начало интервала: "; cin >> nx;
    cout << "Введите конец интервала: "; cin >> kx;
    cout << "Введите шаг интервала: "; cin >> dx;
    cout << "Введите значение точности: "; cin >> eps;

    cout << "   X   | ln(x) |   n   " << endl;

    x = nx;

    while(x<=kx){
        if((x<=0)or(x>2)){
            cout << "X вне области сходимости";
            x += dx;
            continue;
        }

        double t = x - 1;
        int N = 0 ;
        double a = t;
        float S = a;
        int c = 1;

        bool B = false;
        int i = 0;
        while(i<1000){
            double k = -t*(N+1)/(N+2);
            a*=k;
            N++;

            if (fabs(a)<eps){
                B = true;
                break;
            }

            S+=a;
            c++;
            i++;
        }
        if(!B) cout << x << "  ряд не сошёлся  " << c << endl;
        else cout << x << "  " << (float(int(S*1000000))/1000000) << "  " << c << endl;

        x+= dx;
    }

    return 0;
}