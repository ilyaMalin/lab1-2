// 11 Вариант 3 уровень сложности
#include <iostream>

using namespace std;

double Fun(int n)
{
    if (n < 1)
        return 1. / 2;
    double x = 1. / 2;
    for (int i = 1; i <= n; i++)
        x = 1. / (i + x);
    return x;
}

double FunFun(int n)
{
    if (n < 1)
        return 1. / 2;
    double x = 1. / (n + FunFun(n - 1));
    return x;
}

int main()
{
    cout << "\n";
    for (int i = 1; i < 10; i++)
        cout << "FunFun(" << i << ") = " << FunFun(i) << endl;
    for (int i = 1; i < 10; i++)
        cout << "Fun(" << i << ") = " << Fun(i) << endl;
}