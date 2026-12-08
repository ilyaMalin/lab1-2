#include <iostream>
#include <variant>
#include <string>
#include <set>
#include <map>
#include <cctype>
#include <stack>
#include <functional>

using namespace std;
using UType = variant<int, double, string, char>;

map<string , set<UType>> NameSet;

UType TYPE() {
    string input;
    cin >> input;
    try {
        size_t pos;
        int intValue = stoi(input, &pos);
        if (pos == input.length()) return intValue;
    }
    catch (...) {}

    try {
        size_t pos;
        double doubleValue = stod(input, &pos);
        if (pos == input.length()) return doubleValue;
    }
    catch (...) {}

    if (input.length() == 1) return input[0];

    return input;
}

void Universal() {
    set<UType> Universal;
    for (const auto& [setName, currentSet] : NameSet) {
        Universal.insert(currentSet.begin(), currentSet.end());
    }
    NameSet["Universal"] = Universal;
}

void ADD() {

    cout << "Введите название множества: ";
    string name;
    cin >> name;
    if (name == "Universal") {
        cout << "Это имя уже использует универсальное множество." << endl;
        return;
    }
    if (NameSet.find(name) != NameSet.end()) {
        cout << "Множество с таким именем уже существует!" << endl;
        return;
    }

    NameSet[name] = set<UType>{};
    cout << "Введите сколько элементов хотите добавить во множество: ";
    int count;
    cin >> count;
    cout << "Введите элементы: ";
    for (int i = 0; i < count; i++) {
        UType element = TYPE();
        NameSet[name].insert(element);
    }

    cout << "Созданное множество " << name << ": { ";
    for (const auto& elem: NameSet[name]) {
        visit([](const auto& arg) { cout << arg << " "; }, elem);
    }
    cout << "}" << endl;

    Universal();
}

void DELETE() {
    cout << "Удалить множество: ";
    string name;
    cin >> name;
    if (name == "Universal") {
        cout << "Универсально множество удалить НЕЛЬЗЯ!" << endl;
        return;
    }
    if (NameSet.erase(name)) cout << "Множество " << name << " удалено." << endl;
    else cout << "Такого множество " << name << " не найдено." << endl;
}


void SHOW() {
    cout << "Все созданные множества: ";
    if (NameSet.empty()) {
        cout << "Нет созданных множеств. " << endl;
        return;
    }

    for (const auto& [name, element] : NameSet) {
        cout << endl << name << " = ";
        if (element.empty()) {
            cout << "пустое множество";
        }
        else {
            cout << "{ ";
            for (const auto &elem: element)
                visit([](const auto &arg) { cout << arg << " "; }, elem);
            cout << " }" << endl;
        }
    }
}

set<UType> UNION(const set<UType>& a, const set<UType>& b ) {
    set<UType> result = a;
    result.insert(b.begin(), b.end());
    return result;
}

set<UType> INTERS(const set<UType>& a, const set<UType>& b){
    set<UType> result;
    for (const auto& element : a)
        if (b.find(element) != b.end()) result.insert(element);
    return result;
}

set<UType> DIFF(const set<UType>& a, const set<UType>& b) {
    set<UType> result = a;
    for (const auto& element : b)
       result.erase(element);
    return result;
}

set<UType> SYMDIFF(const set<UType>& a, const set<UType>& b) {
    set<UType> result = UNION(DIFF(a, b), DIFF(b, a));
    return result;
}

set<UType> ADDICTION(const set<UType>& a) {
    set<UType> result = DIFF(NameSet["Universal"], a);
    return result;
}

void POWER() {
    cout << "Введите имя множества: ";
    string name;
    cin >> name;
    if (NameSet.find(name) == NameSet.end()) {
        cout << "Такое множество не найдено." << endl;
        return;
    }
    cout << "Мощность множества " << name << ": " << NameSet[name].size() << endl;
}

int PRIORITY(char symbol) {
    if (symbol == '!') return 4;
    if (symbol == '|') return 3;
    if (symbol == '&') return 2;
    if (symbol == '+') return 1;
    if (symbol == '-') return 1;
    return 0;
}

bool is_unary_operator(char op) {
    return op == '!';
}

set<UType> APPLY_PRIORITY(char symbol, const set<UType>& a, const set<UType>& b = set<UType>{}) {
    switch (symbol) {
        case '!': return ADDICTION(a);
        case '|': return UNION(a, b);
        case '-': return DIFF(a, b);
        case '+': return SYMDIFF(a, b);
        case '&': return INTERS(a, b);
        default: return set<UType>{};
    }
}

set<UType> EXP(const string& exp) {
    stack<set<UType>> value;
    stack<char> symbol;
    auto apply_symbols = [&](const function<bool(char)>& condition) {
        while (!symbol.empty() && condition(symbol.top())) {
            char op = symbol.top();
            symbol.pop();

            if (is_unary_operator(op)) {
                if (value.empty()) throw runtime_error("Недостаточно операндов для унарной операции");
                set<UType> val = value.top();
                value.pop();
                set<UType> result = APPLY_PRIORITY(op, val);
                value.push(result);
            } else {
                if (value.size() < 2) throw runtime_error("Недостаточно операндов для бинарной операции");
                set<UType> val2 = value.top();
                value.pop();
                set<UType> val1 = value.top();
                value.pop();
                set<UType> result = APPLY_PRIORITY(op, val1, val2); // Сохраняем результат во временную переменную
                value.push(result);
            }
        }
    };

    for (int i = 0; i < exp.length(); i++) {
        if (exp[i] == ' ') continue;

        if (exp[i] == '(') {
            symbol.push(exp[i]);
        }
        else if (isalpha(exp[i])) {
            string name;
            while (i < exp.length() && isalnum(exp[i])) {
                name += exp[i++];
            }
            i--;

            if (NameSet.find(name) == NameSet.end())
                throw runtime_error("Множество '" + name + "' не найдено.");
            value.push(NameSet[name]);
        }
        else if (exp[i] == ')') {
            function<bool(char)> condition = [](char op) { return op != '('; };
            apply_symbols(condition);
            if (!symbol.empty() && symbol.top() == '(')
                symbol.pop();
        }
        else {
            char current_op = exp[i];
            if (is_unary_operator(current_op)) {
                symbol.push(current_op);
            } else {
                function<bool(char)> condition = [&](char op) {
                    return op != '(' && PRIORITY(op) >= PRIORITY(current_op);
                };
                apply_symbols(condition);
                symbol.push(current_op);
            }
        }
    }

    function<bool(char)> condition = [](char op) { return true; };
    apply_symbols(condition);

    if (value.size() != 1) {
        throw runtime_error("Некорректное выражение");
    }

    return value.top();
}

void CALL() {
    cout << "Введите выражение: ";
    string exp;
    cin.ignore();
    getline(cin, exp);
    try {
        set<UType> result = EXP(exp);
        if (result.empty()) {
            cout << "Результат: ∅ (пустое множество)" << endl;
        }
        else{
            cout << "Результат: { ";
            for (const auto &element: result) {
                visit([](const auto &arg) { cout << arg << " "; }, element);
            }
            cout << "}" << endl;
        }
    }
    catch (const exception &e) {
        cout << "Ошибка: " << e.what() << endl;
    }
}

int main() {
    setlocale(LC_ALL, "RU");
    int n;
    do {
        cout << "--------------------------" << endl;
        cout << "1. Добавление множества." << endl
             << "2. Удалить множество." << endl
             << "3. Показать все созданные множества." << endl
             << "4. Мощность множества." << endl
             << "5. Выполнить операции над множествами." << endl
             << "6. Список операций." << endl
             << "7. Выход из программы." << endl
             << "Действие: ";
        cin >> n;
        switch(n) {
            case 1: ADD(); break;
            case 2: DELETE(); break;
            case 3: SHOW(); break;
            case 4: POWER(); break;
            case 5: CALL(); break;
            case 6: cout
                    << "'!' - дополнение" << endl
                    << "'&' - пересечение" << endl
                    << "'|' - объединение" << endl
                    << "'-' - разность" << endl
                    << "'+' - симметрическая разность" << endl; break;
            default: n = 7;
        }
    } while (n != 7);
    return 0;
}