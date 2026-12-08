// 11 ВАРИАНТ 2 УРОВЕНЬ СЛОЖНОСТИ

#include <iostream>
#include <random>
#include <cmath>

using namespace std;

int main(){
    setlocale(LC_ALL, "Russian");
    int n, k, S;

    random_device random;
    mt19937 gen(random());
    uniform_int_distribution<int> dist(0, 99);

    cout <<"----------------------------------" << endl;
    cout << "Введите способ заполнения массива: " << endl <<
    "1 - ввод с клавиатуры" << endl <<
    "2 - случайное заполнение" << endl <<
    "Выбранный способ: ";
    cin >> n;
    cout <<"----------------------------------" << endl;

    cout << "Введите количество элементов массива: ";
    cin >> k;
    int mass[4];

    int i;
    switch(n) {
        case 1:
            cout << "Введите " << k << " элементов массива: ";
            for (i=1; i <= k; i++) cin >> mass[i];
            cout << "----------------------------------" ;
            break;
        case 2:
            cout << "Элементы массива: ";
            for (i = 1; i <= k; i++) {
                mass[i] = dist(gen);
                cout << " "<< mass[i];
            }
            cout << endl << "----------------------------------" ;
            break;
        default:
            cout << "Выбрано случайное заполнение. " <<
            "Элементы массива:";
            for (i = 1; i <= k; i++) {
                mass[i] = dist(gen);
                cout <<" "<< mass[i];
            }
    }

    int mass_max = mass[1];
    int mass_max_ind = 1;
    for (i = 1; i <= k; i++) {
        if (mass[i] > mass_max) {
            mass_max = mass[i];
            mass_max_ind = i;
        }
    }
    cout << endl << "Максимальное значение в массиве: " << mass_max << endl;
    cout << "Позиция максимального элемента: " << mass_max_ind;
    cout << endl <<"----------------------------------" << endl;

    bool mass_null = false;
    int zero_index;
    for (i = 1; i <= k; i++) {
        if (mass[i] == 0) {
            mass_null = true;
            zero_index = i;
        }
    }
    if (!mass_null)
        cout << "Ошибка! В массиве нет нулевых элементов. " << endl;
    else {
        cout << "Позиция последнего нуля: " << zero_index << endl;
        cout << "----------------------------------" << endl;
    }


    bool neighbor = false;
    if (abs(mass_max_ind - zero_index) == 1) {
        cout << "Ошибка! Максимальный и нулевой элементы -- соседи. " << endl;
        neighbor = true;
    }

    int  s_index, e_index;
    if (mass_max_ind < zero_index) {
        s_index = mass_max_ind + 1;
        e_index = zero_index;
    }
    else {
        s_index = zero_index;
        e_index = mass_max_ind;
    }

    S = 0;
    if (mass_null && !neighbor) {
        for (i = s_index; i < e_index; i++) S += mass[i];
        cout << "Сумма элементов между максимальным и последним нулевым элементами: " << S << endl;
        cout << "----------------------------------";
    }
    else {
        cout << "Ошибка! Перезапустите программу и заполните корректно массив. " << endl;
        cout << "----------------------------------";
    }
}