#include <iostream>
#include <stdio.h>
#include <io.h>

using namespace std;

struct Student {
    char FIO[51];
    int Group;
    int Fiz[30];
    int Math[30];
    int Inf[30];
    double Aver;

    Student() {
        Reset();
    }

    void Reset() {
        for (int i = 0; i < 51; i++) FIO[i] = 0;
        Group = 0;
        for (int i = 0; i < 30; i++) Fiz[i] = Math[i] = Inf[i] = -1;
        Aver = 0.0;
    }

    int IsEmpty() {
        return FIO[0] == 0;
    }

    void CalcAvg() {
        double sum = 0.0;
        int cnt = 0;
        for (int i = 0; i < 30; i++) {
            if (Fiz[i] != -1) { sum += Fiz[i]; cnt++; }
            if (Math[i] != -1) { sum += Math[i]; cnt++; }
            if (Inf[i] != -1) { sum += Inf[i]; cnt++; }
        }
        Aver = (cnt > 0) ? sum / cnt : 0.0;
    }
};

static int SaveData(Student students[], int count) {
    FILE* f;
    fopen_s(&f, "students.dat", "wb");
    if (!f) return 0;
    fwrite(&count, sizeof(int), 1, f);
    for (int i = 0; i < count; i++) fwrite(&students[i], sizeof(Student), 1, f);
    fclose(f);
    return 1;
}

static int LoadData(Student students[], int* count) {
    FILE* f;
    fopen_s(&f, "students.dat", "rb");
    if (!f) return 0;
    fread(count, sizeof(int), 1, f);
    if (*count > 100) { fclose(f); *count = 0; return 0; }
    for (int i = 0; i < *count; i++) fread(&students[i], sizeof(Student), 1, f);
    fclose(f);
    return 1;
}

static void ExportToTxt(Student students[], int count) {
    FILE* f;
    fopen_s(&f, "rez.txt", "w");
    if (!f) return;
    fprintf(f, "ТАБЛИЦА СТУДЕНТОВ\n");
    fprintf(f, "==========================================================\n");
    fprintf(f, "| ФИО                | Группа | Физика | Матем. | Инф. | Средн. |\n");
    fprintf(f, "==========================================================\n");

    for (int i = 0; i < count; i++) {
        if (students[i].IsEmpty()) continue;

        char fz[30], mt[30], inf[30];
        int p1 = 0, p2 = 0, p3 = 0;
        for (int j = 0; j < 30; j++) {
            if (students[i].Fiz[j] != -1) { if (p1) fz[p1++] = ' '; fz[p1++] = (char)('0' + students[i].Fiz[j]); }
            if (students[i].Math[j] != -1) { if (p2) mt[p2++] = ' '; mt[p2++] = (char)('0' + students[i].Math[j]); }
            if (students[i].Inf[j] != -1) { if (p3) inf[p3++] = ' '; inf[p3++] = (char)('0' + students[i].Inf[j]); }
        }
        if (p1 == 0) { fz[0] = '-'; fz[1] = 0; }
        else fz[p1] = 0;
        if (p2 == 0) { mt[0] = '-'; mt[1] = 0; }
        else mt[p2] = 0;
        if (p3 == 0) { inf[0] = '-'; inf[1] = 0; }
        else inf[p3] = 0;

        fprintf(f, "| %-18.18s | %6d | %-6.6s | %-6.6s | %-4.4s | %6.2f |\n",
            students[i].FIO, students[i].Group, fz, mt, inf, students[i].Aver);
    }
    fprintf(f, "==========================================================\n");
    fclose(f);
}

static void AddStudent(Student students[], int* count) {
    if (*count >= 100) { cout << "Лимит!\n"; return; }

    char ch;
    while ((ch = (char)getchar()) != '\n') {}

    cout << "ФИО: ";
    int i = 0;
    while (i < 50 && (ch = (char)getchar()) != '\n') students[*count].FIO[i++] = ch;
    students[*count].FIO[i] = 0;

    cout << "Группа: ";
    while (scanf_s("%d", &students[*count].Group) != 1 || students[*count].Group <= 0) {
        cout << "Ошибка! Группа: ";
        while ((ch = (char)getchar()) != '\n') {}
    }

    students[*count].CalcAvg();
    (*count)++;
    SaveData(students, *count);
    cout << "Студент добавлен!\n";
}

static void ShowStudents(Student students[], int count) {
    int real = 0;
    for (int i = 0; i < count; i++) if (!students[i].IsEmpty()) real++;
    if (real == 0) { cout << "Нет студентов\n"; return; }

    cout << "\nТАБЛИЦА СТУДЕНТОВ\n";
    cout << "==========================================================\n";
    cout << "| ФИО                | Группа | Физика | Матем. | Инф. | Средн. |\n";
    cout << "==========================================================\n";

    for (int i = 0; i < count; i++) {
        if (students[i].IsEmpty()) continue;

        cout << "| ";
        int j = 0;
        while (students[i].FIO[j] && j < 18) cout << students[i].FIO[j++];
        for (; j < 18; j++) cout << " ";

        printf(" | %6d | ", students[i].Group);

        j = 0;
        while (j < 30 && students[i].Fiz[j] != -1) cout << students[i].Fiz[j++] << " ";
        if (j == 0) cout << "-     ";
        else for (; j < 6; j++) cout << " ";
        cout << "| ";

        j = 0;
        while (j < 30 && students[i].Math[j] != -1) cout << students[i].Math[j++] << " ";
        if (j == 0) cout << "-    ";
        else for (; j < 6; j++) cout << " ";
        cout << "| ";

        j = 0;
        while (j < 30 && students[i].Inf[j] != -1) cout << students[i].Inf[j++] << " ";
        if (j == 0) cout << "-  ";
        else for (; j < 4; j++) cout << " ";
        cout << "| ";

        printf("%6.2f |\n", students[i].Aver);
    }
    cout << "==========================================================\n";
    cout << "Всего: " << real << "\n";
}

static void EditStudent(Student students[], int index) {
    int choice;
    do {
        cout << "\nРедактирование: " << students[index].FIO << "\n";
        cout << "1. Изменить ФИО\n2. Изменить группу\n";
        cout << "3. Добавить физику\n4. Добавить математику\n5. Добавить информатику\n";
        cout << "0. Назад\nВыбор: ";

        scanf_s("%d", &choice);
        char ch;
        while ((ch = (char)getchar()) != '\n') {}

        switch (choice) {
        case 1:
            cout << "Новое ФИО: ";
            int i = 0;
            while (i < 50 && (ch = (char)getchar()) != '\n') students[index].FIO[i++] = ch;
            students[index].FIO[i] = 0;
            break;

        case 2:
            cout << "Новая группа: ";
            while (scanf_s("%d", &students[index].Group) != 1 || students[index].Group <= 0) {
                cout << "Ошибка! Группа: ";
                while ((ch = (char)getchar()) != '\n') {}
            }
            while ((ch = (char)getchar()) != '\n') {}
            break;

        case 3: {
            cout << "Оценки по физике (1-10, 0 для завершения):\n";
            i = 0;
            while (i < 30 && students[index].Fiz[i] != -1) i++;
            while (i < 30) {
                cout << "Оценка " << (i + 1) << ": ";
                int mark;
                if (scanf_s("%d", &mark) != 1) { while ((ch = (char)getchar()) != '\n') {} continue; }
                if (mark == 0) break;
                if (mark < 1 || mark > 10) { cout << "Ошибка!\n"; continue; }
                students[index].Fiz[i++] = mark;
            }
            break;
        }

        case 4: {
            cout << "Оценки по математике (1-10, 0 для завершения):\n";
            i = 0;
            while (i < 30 && students[index].Math[i] != -1) i++;
            while (i < 30) {
                cout << "Оценка " << (i + 1) << ": ";
                int mark;
                if (scanf_s("%d", &mark) != 1) { while ((ch = (char)getchar()) != '\n') {} continue; }
                if (mark == 0) break;
                if (mark < 1 || mark > 10) { cout << "Ошибка!\n"; continue; }
                students[index].Math[i++] = mark;
            }
            break;
        }

        case 5: {
            cout << "Оценки по информатике (1-10, 0 для завершения):\n";
            i = 0;
            while (i < 30 && students[index].Inf[i] != -1) i++;
            while (i < 30) {
                cout << "Оценка " << (i + 1) << ": ";
                int mark;
                if (scanf_s("%d", &mark) != 1) { while ((ch = (char)getchar()) != '\n') {} continue; }
                if (mark == 0) break;
                if (mark < 1 || mark > 10) { cout << "Ошибка!\n"; continue; }
                students[index].Inf[i++] = mark;
            }
            break;
        }
        }

        if (choice >= 1 && choice <= 5) {
            students[index].CalcAvg();
            SaveData(students, index + 1);
        }
    } while (choice != 0);
}

static void SortStudents(Student students[], int count) {
    int real = 0;
    for (int i = 0; i < count; i++) if (!students[i].IsEmpty()) real++;
    if (real < 2) { cout << "Мало студентов для сортировки\n"; return; }

    cout << "\nСОРТИРОВКА:\n";
    cout << "1. По алфавиту (ФИО)\n";
    cout << "2. По возрастанию группы\n";
    cout << "3. По убыванию группы\n";
    cout << "4. По возрастанию среднего балла\n";
    cout << "5. По убыванию среднего балла\n";
    cout << "Выбор: ";

    int choice;
    scanf_s("%d", &choice);
    char ch;
    while ((ch = (char)getchar()) != '\n') {}

    for (int i = 0; i < real - 1; i++) {
        for (int j = 0; j < real - i - 1; j++) {
            int swap = 0;

            switch (choice) {
            case 1:
                if (strcmp(students[j].FIO, students[j + 1].FIO) > 0) swap = 1;
                break;
            case 2:
                if (students[j].Group > students[j + 1].Group) swap = 1;
                break;
            case 3:
                if (students[j].Group < students[j + 1].Group) swap = 1;
                break;
            case 4:
                if (students[j].Aver > students[j + 1].Aver) swap = 1;
                break;
            case 5:
                if (students[j].Aver < students[j + 1].Aver) swap = 1;
                break;
            default:
                cout << "Неверный выбор!\n";
                return;
            }

            if (swap) {
                Student temp = students[j];
                students[j] = students[j + 1];
                students[j + 1] = temp;
            }
        }
    }

    SaveData(students, count);
    cout << "Сортировка выполнена!\n";
}

static void DeleteStudent(Student students[], int* count) {
    int real = 0;
    for (int i = 0; i < *count; i++) if (!students[i].IsEmpty()) real++;
    if (real == 0) { cout << "Нет студентов\n"; return; }

    cout << "Введите номер студента для удаления (1-" << real << "): ";
    int num;
    if (scanf_s("%d", &num) != 1 || num < 1 || num > real) {
        cout << "Неверный номер!\n";
        char ch;
        while ((ch = (char)getchar()) != '\n') {}
        return;
    }

    int found = 0, index = -1;
    for (int i = 0; i < *count; i++) {
        if (!students[i].IsEmpty()) {
            found++;
            if (found == num) {
                index = i;
                break;
            }
        }
    }

    if (index != -1) {
        students[index].Reset();
        for (int i = index; i < *count - 1; i++) students[i] = students[i + 1];
        students[*count - 1].Reset();
        (*count)--;
        SaveData(students, *count);
        cout << "Студент удален!\n";
    }

    char ch;
    while ((ch = (char)getchar()) != '\n') {}
}

static void IndividualTask(Student students[], int count) {
    int real = 0;
    for (int i = 0; i < count; i++) if (!students[i].IsEmpty()) real++;
    if (real == 0) { cout << "Нет студентов\n"; return; }

    cout << "Введите группу для поиска: ";
    int group;
    if (scanf_s("%d", &group) != 1 || group <= 0) {
        cout << "Ошибка!\n";
        char ch;
        while ((ch = (char)getchar()) != '\n') {}
        return;
    }

    char ch;
    while ((ch = (char)getchar()) != '\n') {}

    int found = 0;
    cout << "\nСтуденты группы " << group << " с оценками 9 или 10 по информатике:\n";

    for (int i = 0; i < count; i++) {
        if (students[i].IsEmpty()) continue;
        if (students[i].Group == group) {
            int hasHigh = 0;
            for (int j = 0; j < 30; j++) {
                if (students[i].Inf[j] == 9 || students[i].Inf[j] == 10) {
                    hasHigh = 1;
                    break;
                }
            }
            if (hasHigh) {
                found++;
                cout << "\n" << found << ". " << students[i].FIO << " (Группа: " << students[i].Group << ")\n";
                cout << "   Информатика: ";
                int any = 0;
                for (int j = 0; j < 30; j++) {
                    if (students[i].Inf[j] != -1) {
                        cout << students[i].Inf[j] << " ";
                        any = 1;
                    }
                }
                if (!any) cout << "нет оценок";
                cout << "\n";
            }
        }
    }

    if (found == 0) cout << "Не найдено\n";
    else cout << "\nВсего найдено: " << found << "\n";
}

int main() {
    setlocale(LC_ALL, "RU");

    Student students[100];
    int count = 0;

    LoadData(students, &count);

    int choice;
    do {
        cout << "\n=== ГЛАВНОЕ МЕНЮ ===\n";
        cout << "1. Добавить студента\n";
        cout << "2. Показать всех студентов\n";
        cout << "3. Редактировать\n";
        cout << "4. Сортировать\n";
        cout << "5. Удаление\n";
        cout << "6. Индивидуальная задача\n";
        cout << "7. Выход\n";
        cout << "Выбор: ";

        if (scanf_s("%d", &choice) != 1) choice = -1;
        char ch;
        while ((ch = (char)getchar()) != '\n') {}

        switch (choice) {
        case 1: AddStudent(students, &count); break;
        case 2: ShowStudents(students, count); break;
        case 3: {
            int real = 0;
            for (int i = 0; i < count; i++) if (!students[i].IsEmpty()) real++;
            if (real == 0) { cout << "Нет студентов\n"; break; }
            cout << "Номер студента (1-" << real << "): ";
            int num;
            if (scanf_s("%d", &num) == 1 && num >= 1 && num <= real) {
                int found = 0, index = -1;
                for (int i = 0; i < count; i++) {
                    if (!students[i].IsEmpty()) {
                        found++;
                        if (found == num) { index = i; break; }
                    }
                }
                if (index != -1) EditStudent(students, index);
            }
            else cout << "Ошибка!\n";
            while ((ch = (char)getchar()) != '\n') {}
            break;
        }
        case 4: SortStudents(students, count); break;
        case 5: DeleteStudent(students, &count); break;
        case 6: IndividualTask(students, count); break;
        case 7:
            SaveData(students, count);
            ExportToTxt(students, count);
            cout << "Выход\n";
            break;
        default: cout << "Неверный выбор!\n";
        }
    } while (choice != 7);

    return 0;
}