#include <iostream>
#include <variant>
#include <string>
#include <set>
#include <map>
#include <cctype>
#include <stack>
#include <functional>
#include <utility>
#include <sstream>

using namespace std;
using UType = variant<int, double, string, char>;
using Pair = pair<UType, UType>;
using Graph = set<Pair>;
using Set = set<UType>;

map<string, Graph> NameGraph;
set<UType> UniversalSet;

bool operator<(const Pair& a, const Pair& b) {
    if (a.first != b.first) return a.first < b.first;
    return a.second < b.second;
}

bool operator==(const Pair& a, const Pair& b) {
    return a.first == b.first && a.second == b.second;
}

UType fromString(const string& str) {
    try {
        size_t pos;
        int intValue = stoi(str, &pos);
        if (pos == str.length()) return intValue;
    } catch (...) {}

    try {
        size_t pos;
        double doubleValue = stod(str, &pos);
        if (pos == str.length()) return doubleValue;
    } catch (...) {}

    if (str.length() == 1) return str[0];
    return str;
}

UType TYPE() {
    string input;
    cin >> input;
    return fromString(input);
}

Pair INPUT_PAIR() {
    cout << "Введите пару (элемент1 элемент2): ";
    UType first = TYPE();
    UType second = TYPE();
    return make_pair(first, second);
}

Graph SET_TO_GRAPH(const Set& s) {
    Graph result;
    for (const auto& elem : s) {
        result.insert(make_pair(elem, elem));
    }
    return result;
}

void Universal() {
    UniversalSet.clear();
    for (const auto& [graphName, currentGraph] : NameGraph) {
        for (const auto& pair : currentGraph) {
            UniversalSet.insert(pair.first);
            UniversalSet.insert(pair.second);
        }
    }
}

void ADD() {
    cout << "Введите название графика: ";
    string name;
    cin >> name;

    if (name == "Universal") {
        cout << "Это имя уже использует универсальное множество." << endl;
        return;
    }

    if (NameGraph.find(name) != NameGraph.end()) {
        cout << "График с таким именем уже существует!" << endl;
        return;
    }

    NameGraph[name] = Graph{};

    cout << "Введите сколько пар хотите добавить в график: ";
    int count;
    cin >> count;

    if (count == 0) {
        cout << "Создан пустой график " << name << ": ∅" << endl;
        Universal();
        return;
    }

    cout << "Введите пары: " << endl;
    for (int i = 0; i < count; i++) {
        cout << "Пара " << i + 1 << ": ";
        Pair p = INPUT_PAIR();
        NameGraph[name].insert(p);
    }

    cout << "Созданный график " << name << ": { ";
    for (const auto& pair : NameGraph[name]) {
        cout << "(";
        visit([](const auto& arg) { cout << arg; }, pair.first);
        cout << ",";
        visit([](const auto& arg) { cout << arg; }, pair.second);
        cout << ") ";
    }
    cout << "}" << endl;

    Universal();
}

void DELETE() {
    cout << "Удалить график: ";
    string name;
    cin >> name;

    if (name == "Universal") {
        cout << "Универсальное множество удалить НЕЛЬЗЯ!" << endl;
        return;
    }

    if (NameGraph.erase(name)) {
        cout << "График " << name << " удален." << endl;
        Universal();
    }
    else {
        cout << "Такого графика " << name << " не найдено." << endl;
    }
}

void SHOW() {
    cout << "Все созданные графики: ";
    if (NameGraph.empty()) {
        cout << "Нет созданных графиков. " << endl;
        return;
    }

    for (const auto& [name, graph] : NameGraph) {
        cout << endl << name << " = ";
        if (graph.empty()) {
            cout << "∅";
        }
        else {
            cout << "{ ";
            for (const auto& pair : graph) {
                cout << "(";
                visit([](const auto& arg) { cout << arg; }, pair.first);
                cout << ",";
                visit([](const auto& arg) { cout << arg; }, pair.second);
                cout << ") ";
            }
            cout << "}";
        }
    }
    cout << endl;
}

Graph UNION(const Graph& a, const Graph& b) {
    Graph result = a;
    result.insert(b.begin(), b.end());
    return result;
}

Graph INTERS(const Graph& a, const Graph& b) {
    Graph result;
    for (const auto& pair : a) {
        if (b.find(pair) != b.end()) {
            result.insert(pair);
        }
    }
    return result;
}

Graph DIFF(const Graph& a, const Graph& b) {
    Graph result = a;
    for (const auto& pair : b) {
        result.erase(pair);
    }
    return result;
}

Graph SYMDIFF(const Graph& a, const Graph& b) {
    return UNION(DIFF(a, b), DIFF(b, a));
}

Graph COMPLEMENT(const Graph& a) {
    Graph result;
    for (const auto& x : UniversalSet) {
        for (const auto& y : UniversalSet) {
            Pair p = make_pair(x, y);
            if (a.find(p) == a.end()) {
                result.insert(p);
            }
        }
    }
    return result;
}

Graph INVERSE(const Graph& a) {
    Graph result;
    for (const auto& pair : a) {
        result.insert(make_pair(pair.second, pair.first));
    }
    return result;
}

Graph COMPOSITION(const Graph& a, const Graph& b) {
    Graph result;
    for (const auto& pair1 : a) {
        for (const auto& pair2 : b) {
            if (pair1.second == pair2.first) {
                result.insert(make_pair(pair1.first, pair2.second));
            }
        }
    }
    return result;
}

Set PROJECTION1(const Graph& a) {
    Set result;
    if (a.empty()) return result;
    for (const auto& pair : a) {
        result.insert(pair.first);
    }
    return result;
}

Set PROJECTION2(const Graph& a) {
    Set result;
    if (a.empty()) return result;
    for (const auto& pair : a) {
        result.insert(pair.second);
    }
    return result;
}

void POWER() {
    cout << "Введите имя графика: ";
    string name;
    cin >> name;
    if (NameGraph.find(name) == NameGraph.end()) {
        cout << "Такой график не найден." << endl;
        return;
    }
    cout << "Мощность графика " << name << ": " << NameGraph[name].size() << " пар" << endl;
}

int PRIORITY(char symbol) {
    if (symbol == '!' || symbol == '~') return 6;
    if (symbol == '@') return 5;
    if (symbol == '&') return 4;
    if (symbol == '|') return 3;
    if (symbol == '-') return 2;
    if (symbol == '+') return 1;
    return 0;
}

bool is_unary_operator(char op) {
    return op == '!' || op == '~';
}

Graph APPLY_OPERATOR(char symbol, const Graph& a, const Graph& b = Graph{}) {
    switch (symbol) {
        case '!': return COMPLEMENT(a);
        case '~': return INVERSE(a);
        case '@': return COMPOSITION(a, b);
        case '|': return UNION(a, b);
        case '&': return INTERS(a, b);
        case '-': return DIFF(a, b);
        case '+': return SYMDIFF(a, b);
        default: return Graph{};
    }
}

Graph EXP(const string& exp) {
    stack<Graph> value;
    stack<char> symbol;
    stack<char> projection_stack;

    auto apply_symbols = [&](const function<bool(char)>& condition) {
        while (!symbol.empty() && condition(symbol.top())) {
            char op = symbol.top();
            symbol.pop();

            if (is_unary_operator(op)) {
                if (value.empty()) throw runtime_error("Недостаточно операндов для унарной операции");
                Graph val = value.top();
                value.pop();
                Graph result = APPLY_OPERATOR(op, val);
                value.push(result);
            } else {
                if (value.size() < 2) throw runtime_error("Недостаточно операндов для бинарной операции");
                Graph val2 = value.top();
                value.pop();
                Graph val1 = value.top();
                value.pop();
                Graph result = APPLY_OPERATOR(op, val1, val2);
                value.push(result);
            }
        }
    };

    for (size_t i = 0; i < exp.length(); i++) {
        if (exp[i] == ' ') continue;

        if (exp[i] == '(') {
            symbol.push('(');
        }
        else if (exp[i] == 'p' && i + 1 < exp.length() && isdigit(exp[i + 1])) {
            i++;
            char proj_num = exp[i];

            while (i + 1 < exp.length() && exp[i + 1] == ' ') {
                i++;
            }

            if (i + 1 < exp.length() && exp[i + 1] == '(') {
                i++;
                symbol.push('(');
                projection_stack.push(proj_num);
            } else {
                i++;

                string name;
                while (i < exp.length() && (isalnum(exp[i]) || exp[i] == '_')) {
                    name += exp[i++];
                }
                i--;

                if (name.empty()) {
                    throw runtime_error("Ожидалось имя графика после p" + string(1, proj_num));
                }

                if (NameGraph.find(name) == NameGraph.end()) {
                    throw runtime_error("График '" + name + "' не найден.");
                }

                Set projection_set;
                if (proj_num == '1') {
                    projection_set = PROJECTION1(NameGraph[name]);
                } else if (proj_num == '2') {
                    projection_set = PROJECTION2(NameGraph[name]);
                } else {
                    throw runtime_error("Неверный номер проекции");
                }

                value.push(SET_TO_GRAPH(projection_set));
            }
        }
        else if (isalpha(exp[i]) || exp[i] == '_') {
            string name;
            while (i < exp.length() && (isalnum(exp[i]) || exp[i] == '_')) {
                name += exp[i++];
            }
            i--;

            if (NameGraph.find(name) == NameGraph.end()) {
                throw runtime_error("График '" + name + "' не найден.");
            }
            value.push(NameGraph[name]);
        }
        else if (exp[i] == ')') {
            function<bool(char)> condition = [](char op) { return op != '('; };
            apply_symbols(condition);

            if (symbol.empty() || symbol.top() != '(') {
                throw runtime_error("Непарная закрывающая скобка");
            }
            symbol.pop();

            if (!projection_stack.empty()) {
                char proj_num = projection_stack.top();
                projection_stack.pop();

                if (value.empty()) {
                    throw runtime_error("Нет результата для проекции");
                }

                Graph result_in_brackets = value.top();
                value.pop();

                Set projection_set;
                if (proj_num == '1') {
                    projection_set = PROJECTION1(result_in_brackets);
                } else {
                    projection_set = PROJECTION2(result_in_brackets);
                }

                value.push(SET_TO_GRAPH(projection_set));
            }
        }
        else {
            char current_op = exp[i];

            if (!(current_op == '!' || current_op == '~' || current_op == '@' ||
                  current_op == '&' || current_op == '|' || current_op == '-' || current_op == '+')) {
                throw runtime_error("Неизвестный оператор: '" + string(1, current_op) + "'");
            }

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
        stringstream ss;
        ss << "Некорректное выражение. Ожидался 1 результат, но в стеке " << value.size() << " значений.";
        throw runtime_error(ss.str());
    }

    if (!symbol.empty()) {
        throw runtime_error("Некорректное выражение. Остались необработанные операторы.");
    }

    return value.top();
}

void CALL() {
    cout << "Введите выражение: ";
    string exp;
    cin.ignore();
    getline(cin, exp);

    if (exp.empty()) {
        cout << "Пустое выражение!" << endl;
        return;
    }

    try {
        Graph result = EXP(exp);
        if (result.empty()) {
            cout << "Результат: ∅" << endl;
        }
        else {
            bool is_projection = true;
            for (const auto& pair : result) {
                if (pair.first != pair.second) {
                    is_projection = false;
                    break;
                }
            }

            if (is_projection) {
                cout << "Результат: { ";
                Set elements;
                for (const auto& pair : result) {
                    elements.insert(pair.first);
                }
                for (const auto& elem : elements) {
                    visit([](const auto& arg) { cout << arg << " "; }, elem);
                }
                cout << "}" << endl;
            } else {
                cout << "Результат: { ";
                for (const auto& pair : result) {
                    cout << "(";
                    visit([](const auto& arg) { cout << arg; }, pair.first);
                    cout << ",";
                    visit([](const auto& arg) { cout << arg; }, pair.second);
                    cout << ") ";
                }
                cout << "}" << endl;
            }
        }
    }
    catch (const exception &e) {
        cout << "Ошибка: " << e.what() << endl;
        cout << "Примеры:" << endl;
        cout << "  p1A            - проекция 1 графика A" << endl;
        cout << "  p2B            - проекция 2 графика B" << endl;
        cout << "  p1(A&B)        - проекция от пересечения" << endl;
        cout << "  p2(A|B)        - проекция от объединения" << endl;
    }
}

int main() {
    setlocale(LC_ALL, "ru");
    int n;
    do {
        cout << "--------------------------" << endl;
        cout << "1. Добавление графика." << endl
             << "2. Удалить график." << endl
             << "3. Показать все созданные графики." << endl
             << "4. Мощность графика." << endl
             << "5. Выполнить операции над графиками." << endl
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
            case 6:
                cout << "ОПЕРАЦИИ:" << endl
                     << "'!' - дополнение" << endl
                     << "'~' - обратное" << endl
                     << "'@' - композиция" << endl
                     << "'&' - пересечение" << endl
                     << "'|' - объединение" << endl
                     << "'-' - разность" << endl
                     << "'+' - симметрическая разность" << endl
                     << "'p1A' - проекция 1" << endl
                     << "'p2A' - проекция 2" << endl
                     << "'p1(...)' - проекция от выражения" << endl
                     << endl << "ПРИМЕРЫ:" << endl
                     << "A | B           - объединение" << endl
                     << "A & B           - пересечение" << endl
                     << "p1A & p1B       - пересечение проекций" << endl
                     << "p1(A & B)       - проекция от пересечения" << endl
                     << "p2(A | B)       - проекция от объединения" << endl
                     << "!(p1A | p2B)    - дополнение" << endl;
                break;
            default: n = 7;
        }
    } while (n != 7);
    return 0;
}