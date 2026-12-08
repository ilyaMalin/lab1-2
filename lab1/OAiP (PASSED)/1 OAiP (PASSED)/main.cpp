// 11 вариант 2 уровень сложности
#include <iostream>
#include <cmath>
#include <limits>

double pi = pi;

using namespace std;

int main()
{

    setlocale(LC_ALL, "Russian");
    double b, z1, z2;
    bool isValid = false;

    cout << "Введите угол b: ";
    while (!isValid)
    {
        cin >> b;
        if (cin.good())
        {
            isValid = true;
        }
        else
        {
            cout << "ОШИБКА! Введено НЕ ЧИСЛО! " << endl;
            cin.clear();
            cin.ignore(numeric_limits<streamsize>::max(), '\n');
            cout << "Введите угол b: ";
        }
    }

    z1 = pow(cos(3.0 / 8.0 * pi - b / 4.0), 2) - pow(cos(11.0 / 8.0 * pi + b / 4.0), 2);
    z2 = sqrt(2) / 2 * sin(b / 2);

    cout << "Значение z1 = " << z1 << endl;
    cout << "Значение z2 = " << z2 << endl;

    return 0;
}