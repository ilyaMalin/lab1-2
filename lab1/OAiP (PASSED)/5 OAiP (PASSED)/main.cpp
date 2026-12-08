// 11 ВАРАИНТ 2 УРОВЕНЬ СЛОЖНОСТИ

#include <iostream>
#include <random>
#include <iomanip>

using namespace std;

int main() {
    int **mass, n, m, k;
    setlocale(LC_ALL, "ru");

    cout << "Введите размеры матрицы n x m: ";
    cin >> n >> m;
    cout << "Размеры матрицы: " << n << " x " << m << endl;

    mass = new int *[n];
    for (int i = 0; i < n; i++) {
        mass[i] = new int[m];
    }

    random_device random;
    mt19937 gen(random());
    uniform_int_distribution<int> dist(-20, 20);

    cout << "Выберите способ заполнения матрицы: " << endl
         << "1. Ввод с клавиатуры." << endl
         << "2. Заполнить случайными числами." << endl;
    cin >> k;
    switch (k) {
        case 1:
            for (int i = 0; i < n; i++)
                for (int j = 0; j < m; j++)
                    cin >> mass[i][j];
            break;
        case 2:
            for (int i = 0; i < n; i++) {
                for (int j = 0; j < m; j++) {
                    mass[i][j] = dist(gen);
                }
            }
            break;
        default:
            cout << "Неправильный ввод! Выбрано случайное заполнение.";
            for (int i = 0; i < n; i++) {
                for (int j = 0; j < m; j++) {
                    mass[i][j] = dist(gen);
                }
            }
    }
    cout << endl;

    cout << "Заданная матрица: ";
    for (int i = 0; i < n; i++) {
        cout << endl;
        for (int j = 0; j < m; j++)
            cout << setw(5) << mass[i][j] << " ";
    }
    cout << endl;

     int count = 0;
     for (int i = 0; i < n; i++)
      for (int j = 1; j < m - 1; j++)
          if (mass[i][j-1] < mass[i][j] && mass[i][j] < mass[i][j+1]) {
              count ++;
              cout << mass[i][j] << "(i = " << i << ", j = " << j << ") ";
          }
     cout << endl << "Количество элементов, удовлетворяющих условию: " << count;

    for (int i = 0; i < n; i++)
        delete [] mass[i];
    delete []mass;
}