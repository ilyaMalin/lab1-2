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

    Student() { Reset(); }

    void Reset() {
        FIO[0] = 0; Group = 0; Aver = 0.0;
        for (int i = 0; i < 30; i++) Fiz[i] = Math[i] = Inf[i] = -1;
    }

    int IsEmpty() const { return FIO[0] == 0; }

    void CalcAvg() {
        double sum = 0.0; int count = 0;
        for (int i = 0; i < 30; i++) {
            if (Fiz[i] != -1) { sum += Fiz[i]; count++; }
            if (Math[i] != -1) { sum += Math[i]; count++; }
            if (Inf[i] != -1) { sum += Inf[i]; count++; }
        }
        Aver = count > 0 ? sum / count : 0.0;
    }
};

int CountGrades(const int grades[]) {
    int count = 0;
    for (int i = 0; i < 30 && grades[i] != -1; i++) count++;
    return count;
}

void GetGradesString(const int grades[], char* buffer) {
    int pos = 0; int isFirst = 1;
    for (int i = 0; i < 30; i++) {
        if (grades[i] != -1) {
            if (!isFirst) buffer[pos++] = ' ';
            pos += sprintf_s(buffer + pos, 50 - pos, "%d", grades[i]);
            isFirst = 0;
        }
    }
    if (isFirst) buffer[pos++] = '-';
    buffer[pos] = 0;
}

void ShowGrades(const int grades[], const char* subject) {
    int count = CountGrades(grades);
    if (count == 0) { cout << "Нет оценок по " << subject << "\n"; return; }
    cout << "\nОценки по " << subject << ":\n";
    int number = 1;
    for (int i = 0; i < 30; i++) {
        if (grades[i] != -1) cout << number++ << ". " << grades[i] << "\n";
    }
}

void ManageGrade(int grades[], const char* action) {
    ShowGrades(grades, "предмету");
    int count = CountGrades(grades);
    if (count == 0) return;
    cout << "\nВведите номер оценки (1-" << count << "): ";
    int number;
    if (scanf_s("%d", &number) != 1 || number < 1 || number > count) {
        cout << "Неверный номер!\n"; while (getchar() != '\n'); return;
    }
    int found = 0;
    for (int i = 0; i < 30; i++) {
        if (grades[i] != -1) {
            found++;
            if (found == number) {
                if (strcmp(action, "delete") == 0) {
                    for (int j = i; j < 29; j++) grades[j] = grades[j + 1];
                    grades[29] = -1; cout << "Оценка удалена.\n";
                }
                else if (strcmp(action, "replace") == 0) {
                    cout << "Введите новую оценку (1-10): ";
                    int newGrade;
                    if (scanf_s("%d", &newGrade) == 1 && newGrade >= 1 && newGrade <= 10) {
                        grades[i] = newGrade; cout << "Оценка заменена.\n";
                    }
                    else cout << "Неверная оценка!\n";
                }
                break;
            }
        }
    }
    while (getchar() != '\n');
}

int SaveStudents(Student students[], int count) {
    FILE* file;
    fopen_s(&file, "students.dat", "wb");
    if (!file) return 0;
    fwrite(&count, sizeof(int), 1, file);
    for (int i = 0; i < count; i++) fwrite(&students[i], sizeof(Student), 1, file);
    fclose(file); return 1;
}

int LoadStudents(Student students[], int* count) {
    FILE* file;
    fopen_s(&file, "students.dat", "rb");
    if (!file) return 0;
    int loadedCount;
    if (fread(&loadedCount, sizeof(int), 1, file) != 1) { fclose(file); return 0; }
    *count = 0;
    for (int i = 0; i < loadedCount && i < 100; i++) {
        if (fread(&students[i], sizeof(Student), 1, file) == 1) (*count)++;
    }
    fclose(file); return 1;
}

int CompareStrings(const char* str1, const char* str2) {
    int i = 0;
    while (str1[i] != 0 && str2[i] != 0) {
        if (str1[i] < str2[i]) return -1;
        if (str1[i] > str2[i]) return 1;
        i++;
    }
    if (str1[i] == 0 && str2[i] == 0) return 0;
    if (str1[i] == 0) return -1;
    return 1;
}

void SortByName(Student students[], int count) {
    for (int i = 0; i < count - 1; i++) {
        for (int j = 0; j < count - i - 1; j++) {
            if (CompareStrings(students[j].FIO, students[j + 1].FIO) > 0) {
                Student temp = students[j];
                students[j] = students[j + 1];
                students[j + 1] = temp;
            }
        }
    }
}

void SortByAverage(Student students[], int count) {
    for (int i = 0; i < count - 1; i++) {
        for (int j = 0; j < count - i - 1; j++) {
            if (students[j].Aver < students[j + 1].Aver) {
                Student temp = students[j];
                students[j] = students[j + 1];
                students[j + 1] = temp;
            }
        }
    }
}

void ExportToText(Student students[], int count, int sortType = 0) {
    FILE* file;
    fopen_s(&file, "rez.txt", "w");
    if (!file) { cout << "Ошибка создания файла!\n"; return; }
    Student tempStudents[100]; int tempCount = 0;
    for (int i = 0; i < count; i++) {
        if (!students[i].IsEmpty()) tempStudents[tempCount++] = students[i];
    }
    if (sortType == 1) { SortByName(tempStudents, tempCount); fprintf(file, "ТАБЛИЦА (ПО АЛФАВИТУ)\n"); }
    else if (sortType == 2) { SortByAverage(tempStudents, tempCount); fprintf(file, "ТАБЛИЦА (ПО СРЕДНЕМУ БАЛЛУ)\n"); }
    else fprintf(file, "ТАБЛИЦА СТУДЕНТОВ\n");
    fprintf(file, "====================================================================================\n");
    fprintf(file, "| ФИО                     | Группа | Физика   | Математика | Информатика | Средний |\n");
    fprintf(file, "====================================================================================\n");
    char fizStr[50], mathStr[50], infStr[50];
    for (int i = 0; i < tempCount; i++) {
        GetGradesString(tempStudents[i].Fiz, fizStr);
        GetGradesString(tempStudents[i].Math, mathStr);
        GetGradesString(tempStudents[i].Inf, infStr);
        fprintf(file, "| %-23.23s | %6d | %-8.8s | %-10.10s | %-11.11s | %7.2f |\n",
            tempStudents[i].FIO, tempStudents[i].Group, fizStr, mathStr, infStr, tempStudents[i].Aver);
    }
    fprintf(file, "====================================================================================\n");
    fprintf(file, "Всего студентов: %d\n", tempCount);
    fclose(file);
    cout << "Данные экспортированы в rez.txt\n";
}

void AddGrades(int marks[], const char* subject) {
    cout << "\nДобавить оценки по " << subject << " (1-10, 0 для завершения):\n";
    int position = CountGrades(marks);
    while (position < 30) {
        cout << "Оценка " << (position + 1) << ": ";
        int mark;
        if (scanf_s("%d", &mark) != 1) { while (getchar() != '\n'); continue; }
        if (mark == 0) break;
        if (mark < 1 || mark > 10) { cout << "Ошибка! Оценка 1-10\n"; continue; }
        marks[position++] = mark;
    }
    while (getchar() != '\n');
}

void CreateStudent(Student students[], int* count) {
    if (*count >= 100) { cout << "Лимит студентов!\n"; return; }
    cout << "\n=== СОЗДАНИЕ СТУДЕНТА ===\n";
    while (getchar() != '\n');
    cout << "ФИО: "; cin.getline(students[*count].FIO, 51);
    if (students[*count].FIO[0] == 0) { cout << "ФИО не может быть пустым!\n"; return; }
    cout << "Группа: ";
    while (scanf_s("%d", &students[*count].Group) != 1 || students[*count].Group <= 0) {
        cout << "Ошибка! Введите положительное число: "; while (getchar() != '\n');
    }
    AddGrades(students[*count].Fiz, "физике");
    AddGrades(students[*count].Math, "математике");
    AddGrades(students[*count].Inf, "информатике");
    students[*count].CalcAvg(); (*count)++;
    if (SaveStudents(students, *count)) { cout << "Студент добавлен!\n"; ExportToText(students, *count, 0); }
    else cout << "Ошибка сохранения!\n";
}

void ViewStudents(Student students[], int count, int sortType = 0) {
    Student tempStudents[100]; int tempCount = 0;
    for (int i = 0; i < count; i++) {
        if (!students[i].IsEmpty()) tempStudents[tempCount++] = students[i];
    }
    if (tempCount == 0) { cout << "Студентов нет\n"; return; }
    if (sortType == 1) { SortByName(tempStudents, tempCount); cout << "\n=== (ПО АЛФАВИТУ) ===\n"; }
    else if (sortType == 2) { SortByAverage(tempStudents, tempCount); cout << "\n=== (ПО СРЕДНЕМУ БАЛЛУ) ===\n"; }
    else cout << "\n=== ТАБЛИЦА СТУДЕНТОВ ===\n";
    cout << "====================================================================================\n";
    cout << "| ФИО                     | Группа | Физика   | Математика | Информатика | Средний |\n";
    cout << "====================================================================================\n";
    char fizStr[50], mathStr[50], infStr[50];
    for (int i = 0; i < tempCount; i++) {
        GetGradesString(tempStudents[i].Fiz, fizStr);
        GetGradesString(tempStudents[i].Math, mathStr);
        GetGradesString(tempStudents[i].Inf, infStr);
        printf("| %-23.23s | %6d | %-8.8s | %-10.10s | %-11.11s | %7.2f |\n",
            tempStudents[i].FIO, tempStudents[i].Group, fizStr, mathStr, infStr, tempStudents[i].Aver);
    }
    cout << "====================================================================================\n";
    cout << "Всего студентов: " << tempCount << "\n";
}

void DeleteStudent(Student students[], int index, int* count) {
    cout << "Удалить студента \"" << students[index].FIO << "\"? (1 - да, 0 - нет): ";
    int confirm;
    if (scanf_s("%d", &confirm) != 1 || confirm != 1) {
        cout << "Удаление отменено.\n"; while (getchar() != '\n'); return;
    }
    while (getchar() != '\n');
    for (int i = index; i < *count - 1; i++) students[i] = students[i + 1];
    students[*count - 1].Reset(); (*count)--;
    cout << "Студент удален.\n";
}

void EditStudent(Student students[], int index, int* count) {
    int choice;
    do {
        cout << "\n=== РЕДАКТИРОВАНИЕ: " << students[index].FIO << " ===\n";
        cout << "1. ФИО\n2. Группа\n3. Добавить физ\n4. Добавить мат\n5. Добавить инф\n";
        cout << "6. Удалить физ\n7. Удалить мат\n8. Удалить инф\n";
        cout << "9. Заменить физ\n10. Заменить мат\n11. Заменить инф\n";
        cout << "12. Удалить студента\n0. Назад\nВыбор: ";
        if (scanf_s("%d", &choice) != 1) choice = -1;
        while (getchar() != '\n');
        switch (choice) {
        case 1: cout << "Новое ФИО: "; cin.getline(students[index].FIO, 51); break;
        case 2: cout << "Новая группа: "; cin >> students[index].Group; break;
        case 3: AddGrades(students[index].Fiz, "физике"); break;
        case 4: AddGrades(students[index].Math, "математике"); break;
        case 5: AddGrades(students[index].Inf, "информатике"); break;
        case 6: ManageGrade(students[index].Fiz, "delete"); break;
        case 7: ManageGrade(students[index].Math, "delete"); break;
        case 8: ManageGrade(students[index].Inf, "delete"); break;
        case 9: ManageGrade(students[index].Fiz, "replace"); break;
        case 10: ManageGrade(students[index].Math, "replace"); break;
        case 11: ManageGrade(students[index].Inf, "replace"); break;
        case 12: DeleteStudent(students, index, count); SaveStudents(students, *count); return;
        case 0: break;
        default: cout << "Неверный выбор!\n";
        }
        if (choice >= 1 && choice <= 11) { students[index].CalcAvg(); SaveStudents(students, *count); }
    } while (choice != 0);
}

void IndividualTask(Student students[], int count) {
    int actual = 0;
    for (int i = 0; i < count; i++) if (!students[i].IsEmpty()) actual++;
    if (actual == 0) { cout << "Студентов нет\n"; return; }
    cout << "\n=== ПОИСК СТУДЕНТОВ С 9 ИЛИ 10 ПО ИНФОРМАТИКЕ ===\n";
    cout << "Введите номер группы: ";
    int group;
    if (scanf_s("%d", &group) != 1 || group <= 0) {
        cout << "Ошибка ввода группы\n"; while (getchar() != '\n'); return;
    }
    while (getchar() != '\n');
    cout << "\n=== РЕЗУЛЬТАТЫ ПОИСКА ===\n";
    int found = 0;
    for (int i = 0; i < count; i++) {
        if (students[i].IsEmpty() || students[i].Group != group) continue;
        int hasHighMarks = 0;
        for (int j = 0; j < 30; j++) {
            if (students[i].Inf[j] == 9 || students[i].Inf[j] == 10) { hasHighMarks = 1; break; }
        }
        if (hasHighMarks) {
            found++;
            cout << "\n" << found << ". " << students[i].FIO << "\n";
            cout << "   Группа: " << students[i].Group << "\n";
            cout << "   Информатика: ";
            int hasAny = 0;
            for (int j = 0; j < 30; j++) {
                if (students[i].Inf[j] != -1) { cout << students[i].Inf[j] << " "; hasAny = 1; }
            }
            if (!hasAny) cout << "нет оценок";
            if (students[i].Aver > 0) cout << "\n   Средний: " << students[i].Aver;
            cout << "\n";
        }
    }
    cout << "\n====================================\n";
    cout << "Найдено: " << found << " студент(ов)\n";
}

void ClearDataFile() {
    FILE* file;
    fopen_s(&file, "students.dat", "wb");
    if (file) {
        int zero = 0;
        fwrite(&zero, sizeof(int), 1, file);
        fclose(file);
        cout << "Файл данных очищен\n";
    }
    else {
        cout << "Ошибка очистки файла\n";
    }
}

int main() {
    setlocale(LC_ALL, "RU");
    Student students[100];
    int count = 0, choice;
    if (LoadStudents(students, &count)) cout << "Данные загружены (" << count << ")\n";
    else cout << "Файл не найден, новая база\n";
    do {
        cout << "\n=== МЕНЮ ===\n";
        cout << "1. Создать студента\n2. Просмотр студентов\n3. Редактировать студента\n";
        cout << "4. Индивидуальное задание\n5. Экспорт в текстовый файл\n";
        cout << "6. Сохранить данные\n7. Очистить файл данных\n8. Выход\nВыбор: ";
        if (scanf_s("%d", &choice) != 1) choice = -1;
        while (getchar() != '\n');
        switch (choice) {
        case 1: CreateStudent(students, &count); break;
        case 2: {
            cout << "\nСортировка: 1-по алфавиту, 2-по среднему, 3-нет: ";
            int sortChoice;
            if (scanf_s("%d", &sortChoice) == 1 && sortChoice >= 1 && sortChoice <= 3) {
                ViewStudents(students, count, sortChoice);
            }
            else ViewStudents(students, count, 0);
            while (getchar() != '\n');
            break;
        }
        case 3: {
            int actual = 0, validIndices[100];
            for (int i = 0; i < count; i++) {
                if (!students[i].IsEmpty()) validIndices[actual++] = i;
            }
            if (actual == 0) { cout << "Студентов нет\n"; break; }
            cout << "\nСписок студентов:\n";
            for (int i = 0; i < actual; i++) {
                cout << (i + 1) << ". " << students[validIndices[i]].FIO << "\n";
            }
            cout << "Выберите студента (1-" << actual << "): ";
            int number;
            if (scanf_s("%d", &number) == 1 && number >= 1 && number <= actual) {
                EditStudent(students, validIndices[number - 1], &count);
            }
            else cout << "Ошибка!\n";
            while (getchar() != '\n');
            break;
        }
        case 4: IndividualTask(students, count); break;
        case 5: {
            cout << "\nСортировка для экспорта: 1-по алфавиту, 2-по среднему, 3-нет: ";
            int sortChoice;
            if (scanf_s("%d", &sortChoice) == 1 && sortChoice >= 1 && sortChoice <= 3) {
                ExportToText(students, count, sortChoice);
            }
            else ExportToText(students, count, 0);
            while (getchar() != '\n');
            break;
        }
        case 6: cout << (SaveStudents(students, count) ? "Сохранено\n" : "Ошибка\n"); break;
        case 7: ClearDataFile(); count = 0; break;
        case 8:
            SaveStudents(students, count);
            cout << "Создать отчет при выходе? (1 - да): ";
            int report;
            if (scanf_s("%d", &report) == 1 && report == 1) ExportToText(students, count, 0);
            cout << "Выход.\n";
            break;
        default: cout << "Неверный выбор!\n";
        }
    } while (choice != 8);
    return 0;
}