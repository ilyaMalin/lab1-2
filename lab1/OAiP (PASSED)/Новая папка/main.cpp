#include <iostream>
#include <stdio.h>
#include <io.h>

using namespace std;

struct Student {
    char FIO[51]{};
    int Group;
    int Fiz[30];
    int Math[30];
    int Inf[30];
    double Aver;

    Student() {
        for (int i = 0; i < 30; i++) {
            Fiz[i] = -1;
            Math[i] = -1;
            Inf[i] = -1;
        }
    }
};

static Student* Group(Student* student) {
    cout << "Введите номер группы: ";
    int num;
    cin >> num;
    student->Group = num;
    return student;
}

static int CountFiz(const Student* student) {
    int count = 0;
    for (int i = 0; i < 30; i++) {
        if (student->Fiz[i] != -1) count++;
    }
    return count;
}

static Student* SetFiz(Student* student) {
    if (30 - CountFiz(student) == 0) {
        cout << "Все места под оценки заполнены. Выход...";
        return student;
    }
    cout << "Введите количество оценок, которое хотите ввести: ";
    int* pfiz = nullptr, n;
    cin >> n;
    if (30 - CountFiz(student) < n) {
        cout << "Не хватает места под " << n << " оценок."
             << "Будет заполнено всего " << 30 - CountFiz(student) << " оценок. ";
        pfiz = new int[30 - CountFiz(student)];
        cout << "Введите оценки: ";
        for (int i = 0; i < 30 - CountFiz(student); i++) {
            cin >> pfiz[i];
            while (pfiz[i] < 0 || pfiz[i] > 10) {
                cout << "Ошибка! Оценка должна быть от 0 до 10. Введите снова: ";
                cin >> pfiz[i];
            }
        }
        for (int i = 0; i < 30 - CountFiz(student); i++) {
            for (int j = 0; j < 30; j++) {
                if (student->Fiz[j] == -1) {
                    student->Fiz[j] = pfiz[i];
                    break;
                }
            }
        }
    }
    else {
        pfiz = new int[n];
        cout << "Введите оценки: ";
        for (int i = 0; i < n; i++) {
            cin >> pfiz[i];
            while (pfiz[i] < 0 || pfiz[i] > 10) {
                cout << "Ошибка! Оценка должна быть от 0 до 10. Введите снова: ";
                cin >> pfiz[i];
            }
        }
        for (int i = 0; i < n; i++) {
            for (int j = 0; j < 30; j++) {
                if (student->Fiz[j] == -1) {
                    student->Fiz[j] = pfiz[i];
                    break;
                }
            }
        }
    }
    if (pfiz != nullptr) {
        delete[] pfiz;
    }
    return student;
}

int main() {

}