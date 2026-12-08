// 11 ВАРИАНТ 2 УРОВЕНЬ СЛОЖНОСТИ

#include <iostream>
#include <cmath>
#include <limits>
#include <string>
#include <iomanip>

using namespace std;

double CheckNN(double& NN, string param ) {
    bool IsValid = false;
    while(!IsValid) {
        cin >> NN;
        if (cin.good()) {
            IsValid = true;
        } else {
            cout << "ОШИБКА! Введено НЕ ЧИСЛО! " << endl;
            cout << "Введите число " << param << ": ";
            cin.clear();
            cin.ignore(numeric_limits<streamsize>::max(), '\n');
        }
    }
    return NN;
}

int main() {

    setlocale(LC_ALL, "Russian");
    double a, b, h, n, K, k, x, Y, S, D;

    cout << "Введите нижний предел изменения x    a = ";
    CheckNN(a, "a");

    cout << "Введите верхний предел изменения x    b = ";
    CheckNN(b, "b");

    cout << "Введите шаг h =  ";
    CheckNN(h, "h");

    cout << "Введите n =  ";
    CheckNN(n, "n");

    cout << "-------------------------------------------------" << endl;
    cout << "|      Y(X)    |     S(X)    |    |Y(X) - S(X)| |" << endl;
    cout << "-------------------------------------------------" << endl;


    for (x = a; x <= b; x += h) {

        Y = (x * x / 4.0 + x / 2.0 + 1.0) * exp(x / 2.0);

        S = 1.0;
        K = 1.0;
        for (k = 1; k <= n; k++) {
            K *= (k * k + 1.0) / (k * (k * k - 2.0 * k + 2.0)) * (x / 2.0);
            S += K;
        }

        D = fabs(Y - S);

        cout << "| " << setw(12) << Y << " | " << setw(12) << S << " | " << setw(15) << D << " |" << endl;
        cout << "-------------------------------------------------" << endl;
    }


    return 0;
}