#include <iostream>
#include <cmath>
#include <limits>
#include <string>
using namespace std;
// Функция для проверки на нечисловые значения
double CheckNN(double& NN, string param) {    bool IsValid = false;
    while(!IsValid) {
        cin >> NN;
        if (cin.good()) {
            IsValid = true;
        } else {
            cout << "ОШИБКА! Введено НЕ ЧИСЛО! " << endl;
            cout << "Введите переменную " << param << ": ";
            cin.clear();
            cin.ignore(numeric_limits<streamsize>::max(), '\n');
        }
    }return NN;
}
int main() {
    double a, b, x, y, z, phi,d;
    int n;
    cout << "Введите параметр a: ";
    CheckNN(a,"a");
    cout << "Введите параметр b: ";
    CheckNN(b, "b");
    cout << endl << "Аргумент x = 1/(z^2 + 2*z) при z > 0." << endl << "Аргумент x = 1 - z^3 при z <= 0." << endl << endl;
    cout << "Введите переменную z: ";
    cin >> z;
    CheckNN(z, "z");
    // Выбор расчёта переменной x
    if (z > 0) {
        x = 1 / (pow(z, 2) + 2 * z);
        cout << "Значение x = " << x << endl << endl;
    }    else {
        x = 1 - pow(z, 3);
        cout << "Значение x = " << x << endl << endl;
    }
    // Выбор функции phi и проверка на правильность ввода
    cout << "Выберите функцию phi: 1 - 2*x; 2 - x*x; 3 - x/3   : ";
    cin >> n;
    switch(n) {
        case 1: phi = 2*x; cout << endl << "Выбранная функция phi = 2*x" << endl; break;
        case 2: phi = x*x; cout << endl << "Выбранная функция phi = x*x" << endl; break;
        case 3: phi = x/3; cout << endl << "Выбранная функция phi = x/3" << endl; break;
        default: phi = x;  cout << endl << "Выбранная функция phi = x" << endl;
    }
    cout << "Значение функции phi = " << phi << endl << endl;
    // Расчёт знаменателя и проверка его на 0 (при z ~ 0.82929498105 и phi = 2x)
     d = log(fabs(x)) + phi;
     while(d == 0) {
         cout << "При данном значении переменной x и соответственно z знаменатель выражения обращается в 0. Измените z: ";
         cin >> z;
     }
     cout << "Значение знаменателя d = " << d << endl;
     // Расчёт самого значения выражения
     y = (2.5*a*exp(-3*x) - b*x*x)/d;
     cout << "Результат вычислений: y =  " << y;
     return 0;
}
