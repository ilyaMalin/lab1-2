#include <iostream>
#include <variant>
#include <string>
#include <set>
#include <map>
#include <cctype>
#include <vector>
#include <algorithm>
#include <sstream>

using namespace std;

using Element = variant<int, double, string, char>;
using Pair = pair<Element, Element>;
using Graph = set<Pair>;

// Вспомогательная функция для сравнения variant
bool variantEqual(const Element& a, const Element& b) {
    return visit([&b](const auto& arg_a) {
        return visit([&arg_a](const auto& arg_b) {
            using T1 = decay_t<decltype(arg_a)>;
            using T2 = decay_t<decltype(arg_b)>;
            if constexpr (is_same_v<T1, T2>) {
                return arg_a == arg_b;
            }
            return false;
        }, b);
    }, a);
}

struct Correspondence {
    set<Element> A;
    set<Element> B;
    Graph G;

    Correspondence() = default;

    Correspondence(set<Element> a, set<Element> b, Graph g)
            : A(std::move(a)), B(std::move(b)), G(std::move(g)) {}

    // Проверка корректности: все элементы графика должны быть в A × B
    [[nodiscard]] bool isValid() const {
        for (const auto& [x, y] : G) {
            bool found_x = false, found_y = false;
            for (const auto& elem_a : A) {
                if (variantEqual(elem_a, x)) {
                    found_x = true;
                    break;
                }
            }
            for (const auto& elem_b : B) {
                if (variantEqual(elem_b, y)) {
                    found_y = true;
                    break;
                }
            }
            if (!found_x || !found_y) return false;
        }
        return true;
    }
};

// Для хранения соответствий по именам
map<string, Correspondence> correspondences;

string elementToString(const Element& elem) {
    return visit([](const auto& arg) -> string {
        using T = decay_t<decltype(arg)>;
        if constexpr (is_same_v<T, string>) {
            return arg;
        } else if constexpr (is_same_v<T, char>) {
            return string(1, arg);
        } else if constexpr (is_same_v<T, int> || is_same_v<T, double>) {
            return to_string(arg);
        } else {
            return string("unknown");
        }
    }, elem);
}

//Функция для пересечения множеств Element
set<Element> setIntersection(const set<Element>& a, const set<Element>& b) {
    set<Element> result;
    for (const auto& elem_a : a) {
        for (const auto& elem_b : b) {
            if (variantEqual(elem_a, elem_b)) {
                result.insert(elem_a);
                break;
            }
        }
    }
    return result;
}

//Функция для объединения множеств
set<Element> setUnion(const set<Element>& a, const set<Element>& b) {
    set<Element> result = a;
    for (const auto& elem_b : b) {
        bool exists = false;
        for (const auto& elem_r : result) {
            if (variantEqual(elem_r, elem_b)) {
                exists = true;
                break;
            }
        }
        if (!exists) {
            result.insert(elem_b);
        }
    }
    return result;
}

// Функция для ввода элемента
[[maybe_unused]] Element TYPE() {
    string input;
    cin >> input;

    // Попробуем как int
    try {
        size_t pos = 0;
        int intValue = stoi(input, &pos);
        if (pos == input.length()) return intValue;
    } catch (...) {}

    // Попробуем как double
    try {
        size_t pos = 0;
        double doubleValue = stod(input, &pos);
        if (pos == input.length()) return doubleValue;
    } catch (...) {}

    // Если один символ ASCII - возвращаем как char
    if (input.length() == 1 && static_cast<unsigned char>(input[0]) < 128) {
        return input[0];
    }

    // Иначе как string
    return input;
}

set<Element> DOMAIN(const Correspondence& corr) {
    set<Element> result;
    for (const auto& [x, _] : corr.G) {
        // Проверяем, нет ли уже такого элемента
        bool exists = false;
        for (const auto& elem : result) {
            if (variantEqual(elem, x)) {
                exists = true;
                break;
            }
        }
        if (!exists) {
            result.insert(x);
        }
    }
    return result;
}

set<Element> RANGE(const Correspondence& corr) {
    set<Element> result;
    for (const auto& [_, y] : corr.G) {
        bool exists = false;
        for (const auto& elem : result) {
            if (variantEqual(elem, y)) {
                exists = true;
                break;
            }
        }
        if (!exists) {
            result.insert(y);
        }
    }
    return result;
}

[[maybe_unused]] set<Element> PROJ1(const Correspondence& corr) {
    return DOMAIN(corr);
}

[[maybe_unused]] set<Element> PROJ2(const Correspondence& corr) {
    return RANGE(corr);
}

set<Element> IMAGE(const Correspondence& corr, const set<Element>& X) {
    set<Element> result;

    for (const auto& x_elem : X) {
        for (const auto& [g_x, g_y] : corr.G) {
            if (variantEqual(g_x, x_elem)) {
                // Проверяем, нет ли уже такого элемента в результате
                bool exists = false;
                for (const auto& elem : result) {
                    if (variantEqual(elem, g_y)) {
                        exists = true;
                        break;
                    }
                }
                if (!exists) {
                    result.insert(g_y);
                }
            }
        }
    }

    return result;
}

set<Element> PREIMAGE(const Correspondence& corr, const set<Element>& Y) {
    set<Element> result;

    for (const auto& y_elem : Y) {
        for (const auto& [g_x, g_y] : corr.G) {
            if (variantEqual(g_y, y_elem)) {
                bool exists = false;
                for (const auto& elem : result) {
                    if (variantEqual(elem, g_x)) {
                        exists = true;
                        break;
                    }
                }
                if (!exists) {
                    result.insert(g_x);
                }
            }
        }
    }

    return result;
}

Correspondence UNION(const Correspondence& a, const Correspondence& b) {
    // Объединяем области отправления и прибытия
    set<Element> unionA = setUnion(a.A, b.A);
    set<Element> unionB = setUnion(a.B, b.B);

    // Объединяем графики
    Graph unionG = a.G;
    for (const auto& pair : b.G) {
        bool exists = false;
        for (const auto& p : unionG) {
            if (variantEqual(p.first, pair.first) && variantEqual(p.second, pair.second)) {
                exists = true;
                break;
            }
        }
        if (!exists) {
            unionG.insert(pair);
        }
    }

    // Фильтруем только пары, принадлежащие (A∪B) × (B∪B)
    Graph validG;
    for (const auto& [x, y] : unionG) {
        bool inA = false, inB = false;
        for (const auto& elem_a : unionA) {
            if (variantEqual(elem_a, x)) {
                inA = true;
                break;
            }
        }
        for (const auto& elem_b : unionB) {
            if (variantEqual(elem_b, y)) {
                inB = true;
                break;
            }
        }
        if (inA && inB) {
            validG.insert({x, y});
        }
    }

    return {unionA, unionB, validG};
}

Correspondence INTERSECTION(const Correspondence& a, const Correspondence& b) {
    // Пересечение областей отправления и прибытия
    set<Element> intersectA = setIntersection(a.A, b.A);
    set<Element> intersectB = setIntersection(a.B, b.B);

    // Пересечение графиков
    Graph intersectG;
    for (const auto& [x_a, y_a] : a.G) {
        for (const auto& [x_b, y_b] : b.G) {
            if (variantEqual(x_a, x_b) && variantEqual(y_a, y_b)) {
                // Проверяем, что пара принадлежит пересечению областей
                bool inA = false, inB = false;
                for (const auto& elem_a : intersectA) {
                    if (variantEqual(elem_a, x_a)) {
                        inA = true;
                        break;
                    }
                }
                for (const auto& elem_b : intersectB) {
                    if (variantEqual(elem_b, y_a)) {
                        inB = true;
                        break;
                    }
                }
                if (inA && inB) {
                    intersectG.insert({x_a, y_a});
                }
            }
        }
    }

    return {intersectA, intersectB, intersectG};
}

Correspondence DIFFERENCE(const Correspondence& a, const Correspondence& b) {
    // Области остаются как у первого соответствия
    set<Element> diffA = a.A;
    set<Element> diffB = a.B;

    // Разность графиков
    Graph diffG;
    for (const auto& [x_a, y_a] : a.G) {
        bool found = false;
        for (const auto& [x_b, y_b] : b.G) {
            if (variantEqual(x_a, x_b) && variantEqual(y_a, y_b)) {
                found = true;
                break;
            }
        }
        if (!found) {
            diffG.insert({x_a, y_a});
        }
    }

    return {diffA, diffB, diffG};
}

Correspondence SYMMETRIC_DIFFERENCE(const Correspondence& a, const Correspondence& b) {
    // Объединяем области
    set<Element> unionA = setUnion(a.A, b.A);
    set<Element> unionB = setUnion(a.B, b.B);

    // (G₁ ∪ G₂)
    Graph unionG = a.G;
    for (const auto& pair : b.G) {
        bool exists = false;
        for (const auto& p : unionG) {
            if (variantEqual(p.first, pair.first) && variantEqual(p.second, pair.second)) {
                exists = true;
                break;
            }
        }
        if (!exists) {
            unionG.insert(pair);
        }
    }

    // (G₁ ∩ G₂)
    Graph intersectG;
    for (const auto& [x_a, y_a] : a.G) {
        for (const auto& [x_b, y_b] : b.G) {
            if (variantEqual(x_a, x_b) && variantEqual(y_a, y_b)) {
                intersectG.insert({x_a, y_a});
            }
        }
    }

    // (G₁ ∪ G₂) \ (G₁ ∩ G₂)
    Graph resultG;
    for (const auto& [x, y] : unionG) {
        bool inIntersect = false;
        for (const auto& [xi, yi] : intersectG) {
            if (variantEqual(x, xi) && variantEqual(y, yi)) {
                inIntersect = true;
                break;
            }
        }
        if (!inIntersect) {
            // Проверяем принадлежность объединенным областям
            bool inA = false, inB = false;
            for (const auto& elem_a : unionA) {
                if (variantEqual(elem_a, x)) {
                    inA = true;
                    break;
                }
            }
            for (const auto& elem_b : unionB) {
                if (variantEqual(elem_b, y)) {
                    inB = true;
                    break;
                }
            }
            if (inA && inB) {
                resultG.insert({x, y});
            }
        }
    }

    return {unionA, unionB, resultG};
}

Correspondence COMPLEMENT(const Correspondence& a) {
    Graph complementG;

    // Строим полное отношение A × B
    for (const auto& x : a.A) {
        for (const auto& y : a.B) {
            bool inG = false;
            for (const auto& [gx, gy] : a.G) {
                if (variantEqual(gx, x) && variantEqual(gy, y)) {
                    inG = true;
                    break;
                }
            }
            if (!inG) {
                complementG.insert({x, y});
            }
        }
    }

    return {a.A, a.B, complementG};
}

Correspondence INVERSE(const Correspondence& a) {
    Graph inverseG;
    for (const auto& [x, y] : a.G) {
        inverseG.insert({y, x});
    }

    return {a.B, a.A, inverseG};
}

Correspondence COMPOSITION(const Correspondence& a, const Correspondence& b) {
    // Проверка необходимого условия: Y1 ∩ X2 ≠ ∅
    set<Element> intersect = setIntersection(a.B, b.A);
    if (intersect.empty()) {
        throw runtime_error("Композиция невозможна: Y первого соответствия не пересекается с X второго");
    }

    // Проверка достаточного условия: pr₂G₁ ∩ pr₁G₂ ≠ ∅
    set<Element> rangeA = RANGE(a);
    set<Element> domainB = DOMAIN(b);
    set<Element> sufficientIntersect = setIntersection(rangeA, domainB);

    if (sufficientIntersect.empty()) {
        // Возвращаем пустое соответствие
        return {a.A, b.B, {}};
    }

    Graph compositionG;
    for (const auto& [x1, y1] : a.G) {
        for (const auto& [x2, y2] : b.G) {
            if (variantEqual(y1, x2)) {
                compositionG.insert({x1, y2});
            }
        }
    }

    return {a.A, b.B, compositionG};
}

Correspondence CARTESIAN_PRODUCT(const set<Element>& X, const set<Element>& Y) {
    Graph productG;
    for (const auto& x : X) {
        for (const auto& y : Y) {
            productG.insert({x, y});
        }
    }

    return {X, Y, productG};
}

// Обработчик выражений
enum TokenType {
    OPERATOR,
    CORRESPONDENCE_TOKEN,
    SET_TOKEN,
    FUNCTION,
    LPAREN,
    RPAREN,
    COMMA,
    END
};

struct Token {
    TokenType type;
    string value;
    Correspondence corr;
    set<Element> set_value;
    bool is_set;

    explicit Token(TokenType t, string v = "")
            : type(t), value(std::move(v)), is_set(false) {}
    explicit Token(Correspondence c)
            : type(CORRESPONDENCE_TOKEN), corr(std::move(c)), is_set(false) {}
    explicit Token(set<Element> s)
            : type(SET_TOKEN), set_value(std::move(s)), is_set(true) {}
};

// Функция для обработки элемента из строки
Element parseElementFromString(const string& str) {
    // Пробуем как int
    try {
        size_t pos = 0;
        int intValue = stoi(str, &pos);
        if (pos == str.length()) return intValue;
    } catch (...) {}

    // Пробуем как double
    try {
        size_t pos = 0;
        double doubleValue = stod(str, &pos);
        if (pos == str.length()) return doubleValue;
    } catch (...) {}

    // Если один символ ASCII
    if (str.length() == 1 && static_cast<unsigned char>(str[0]) < 128) {
        return str[0];
    }

    // Иначе как string
    return str;
}

// Токенизация
vector<Token> tokenize(const string& expr) {
    vector<Token> tokens;

    for (size_t i = 0; i < expr.size(); i++) {
        if (expr[i] == ' ') continue;

        if (expr[i] == '(') {
            tokens.emplace_back(LPAREN, "(");
        }
        else if (expr[i] == ')') {
            tokens.emplace_back(RPAREN, ")");
        }
        else if (expr[i] == ',') {
            tokens.emplace_back(COMMA, ",");
        }
        else if (expr[i] == '{') {
            i++;
            set<Element> s;
            string current;

            while (i < expr.size() && expr[i] != '}') {
                if (expr[i] == ' ' || expr[i] == ',') {
                    if (!current.empty()) {
                        s.insert(parseElementFromString(current));
                        current.clear();
                    }
                } else {
                    current += expr[i];
                }
                i++;
            }
            if (!current.empty()) {
                s.insert(parseElementFromString(current));
            }

            if (i >= expr.size()) {
                throw runtime_error("Незакрытая фигурная скобка");
            }

            tokens.emplace_back(s);
        }
        else if (expr[i] == '<') {
            // Обработка соответствия в формате <A, B, G>
            i++;

            //множество A
            if (i >= expr.size() || expr[i] != '{') throw runtime_error("Ожидается '{' для множества A");
            i++;
            set<Element> A;
            string current;
            while (i < expr.size() && expr[i] != '}') {
                if (expr[i] == ' ' || expr[i] == ',') {
                    if (!current.empty()) {
                        A.insert(parseElementFromString(current));
                        current.clear();
                    }
                } else {
                    current += expr[i];
                }
                i++;
            }
            if (!current.empty()) {
                A.insert(parseElementFromString(current));
                current.clear();
            }
            if (i >= expr.size()) throw runtime_error("Незакрытая фигурная скобка для A");
            i++; // пропускаем '}'

            // Пропускаем запятую
            while (i < expr.size() && (expr[i] == ' ' || expr[i] == ',')) i++;

            //множество B
            if (i >= expr.size() || expr[i] != '{') throw runtime_error("Ожидается '{' для множества B");
            i++;
            set<Element> B;
            while (i < expr.size() && expr[i] != '}') {
                if (expr[i] == ' ' || expr[i] == ',') {
                    if (!current.empty()) {
                        B.insert(parseElementFromString(current));
                        current.clear();
                    }
                } else {
                    current += expr[i];
                }
                i++;
            }
            if (!current.empty()) {
                B.insert(parseElementFromString(current));
                current.clear();
            }
            if (i >= expr.size()) throw runtime_error("Незакрытая фигурная скобка для B");
            i++; // пропускаем '}'

            // Пропускаем запятую
            while (i < expr.size() && (expr[i] == ' ' || expr[i] == ',')) i++;

            //график G
            if (i >= expr.size() || expr[i] != '{') throw runtime_error("Ожидается '{' для графика G");
            i++;
            Graph G;
            string first, second;
            bool readingFirst = true;
            bool inPair = false;

            while (i < expr.size() && expr[i] != '}') {
                if (expr[i] == '(') {
                    inPair = true;
                    first.clear();
                    second.clear();
                    readingFirst = true;
                    i++;
                }
                else if (expr[i] == ',') {
                    if (inPair) {
                        readingFirst = false;
                    }
                    i++;
                }
                else if (expr[i] == ')') {
                    if (inPair && !first.empty() && !second.empty()) {
                        Element elem1 = parseElementFromString(first);
                        Element elem2 = parseElementFromString(second);
                        G.insert(make_pair(elem1, elem2));
                    }
                    inPair = false;
                    i++;
                }
                else if (expr[i] != ' ') {
                    if (inPair) {
                        if (readingFirst) first += expr[i];
                        else second += expr[i];
                    }
                    i++;
                }
                else {
                    i++;
                }
            }
            if (i >= expr.size()) throw runtime_error("Незакрытая фигурная скобка для G");
            i++; // пропускаем '}'

            // Пропускаем '>'
            if (i >= expr.size() || expr[i] != '>') throw runtime_error("Ожидается '>'");

            // Создаем соответствие
            Correspondence corr(A, B, G);
            if (!corr.isValid()) {
                throw runtime_error("Некорректное соответствие: график содержит элементы вне AxB");
            }

            tokens.emplace_back(corr);
        }
        else if (isalpha(expr[i]) || expr[i] == '_') {
            string name;
            while (i < expr.size() && (isalnum(expr[i]) || expr[i] == '_')) {
                name += expr[i++];
            }
            i--;

            // Проверяем, функция ли это
            if (name == "dom" || name == "ran" || name == "im" || name == "pre" ||
                name == "proj1" || name == "proj2" || name == "cart") {
                tokens.emplace_back(FUNCTION, name);
            }
            else if (correspondences.find(name) != correspondences.end()) {
                tokens.emplace_back(correspondences[name]);
            }
            else {
                throw runtime_error("Неизвестный идентификатор: " + name);
            }
        }
        else if (expr[i] == '!' || expr[i] == '~' || expr[i] == '@' ||
                 expr[i] == '&' || expr[i] == '|' || expr[i] == '-' ||
                 expr[i] == '+' || expr[i] == '*') {
            string op(1, expr[i]);
            tokens.emplace_back(OPERATOR, op);
        }
        else {
            throw runtime_error(string("Неизвестный символ: ") + expr[i]);
        }
    }

    tokens.emplace_back(END);
    return tokens;
}

class Parser {
private:
    vector<Token> tokens;
    size_t pos;

    [[nodiscard]] Token peek() const {
        return pos < tokens.size() ? tokens[pos] : Token(END);
    }

    Token consume() {
        return tokens[pos++];
    }

    [[nodiscard]] bool match(TokenType type, const string& val = "") const {
        if (pos >= tokens.size()) return false;
        Token t = tokens[pos];
        if (t.type != type) return false;
        if (!val.empty() && t.value != val) return false;
        return true;
    }

    Token parse_factor() {
        if (match(FUNCTION)) {
            Token func = consume();
            if (!match(LPAREN)) throw runtime_error("Ожидается '(' после функции " + func.value);
            consume(); // '('

            if (func.value == "dom" || func.value == "ran" ||
                func.value == "proj1" || func.value == "proj2") {
                Token arg = parse_expression();
                if (!match(RPAREN)) throw runtime_error("Ожидается ')'");
                consume(); // ')'

                if (arg.is_set) throw runtime_error(func.value + "() применяется к соответствию");

                set<Element> result;
                if (func.value == "dom" || func.value == "proj1") {
                    result = DOMAIN(arg.corr);
                } else { // ran или proj2
                    result = RANGE(arg.corr);
                }

                return Token(result);
            }
            else if (func.value == "im" || func.value == "pre") {
                Token arg1 = parse_expression();
                if (!match(COMMA)) throw runtime_error("Ожидается ','");
                consume(); // ','
                Token arg2 = parse_expression();
                if (!match(RPAREN)) throw runtime_error("Ожидается ')'");
                consume(); // ')';

                if (arg1.is_set) throw runtime_error("Первый аргумент должен быть соответствием");
                if (!arg2.is_set) throw runtime_error("Второй аргумент должен быть множеством");

                set<Element> result;
                if (func.value == "im") {
                    result = IMAGE(arg1.corr, arg2.set_value);
                } else { // pre
                    result = PREIMAGE(arg1.corr, arg2.set_value);
                }

                return Token(result);
            }
            else if (func.value == "cart") {
                Token arg1 = parse_expression();
                if (!match(COMMA)) throw runtime_error("Ожидается ','");
                consume(); // ','
                Token arg2 = parse_expression();
                if (!match(RPAREN)) throw runtime_error("Ожидается ')'");
                consume(); // ')'

                if (!arg1.is_set || !arg2.is_set) {
                    throw runtime_error("Аргументы cart() должны быть множествами");
                }
                Correspondence result = CARTESIAN_PRODUCT(arg1.set_value, arg2.set_value);
                return Token(result);
            }
        }
        else if (match(LPAREN)) {
            consume(); // '('
            Token expr = parse_expression();
            if (!match(RPAREN)) throw runtime_error("Ожидается ')'");
            consume(); // ')'
            return expr;
        }
        else if (match(SET_TOKEN)) {
            return consume();
        }
        else if (match(CORRESPONDENCE_TOKEN)) {
            return consume();
        }
        else if (match(OPERATOR, "!")) {
            consume(); // '!'
            Token arg = parse_factor();
            if (arg.is_set) throw runtime_error("Дополнение применяется к соответствию");
            Correspondence result = COMPLEMENT(arg.corr);
            return Token(result);
        }
        else if (match(OPERATOR, "~")) {
            consume(); // '~'
            Token arg = parse_factor();
            if (arg.is_set) throw runtime_error("Инверсия применяется к соответствию");
            Correspondence result = INVERSE(arg.corr);
            return Token(result);
        }

        throw runtime_error("Некорректный фактор");
    }

    static int get_priority(const string& op) {
        if (op == "*") return 6;  // Декартово произведение
        if (op == "@") return 5;  // Композиция
        if (op == "&") return 4;  // Пересечение
        if (op == "|") return 3;  // Объединение
        if (op == "-") return 2;  // Разность
        if (op == "+") return 1;  // Симметрическая разность
        return 0;
    }

    Token parse_expression(int priority = 0) {
        Token left = parse_factor();

        while (true) {
            Token op_token = peek();
            if (op_token.type != OPERATOR) break;

            int op_priority = get_priority(op_token.value);
            if (op_priority <= priority) break;

            consume(); // оператор
            Token right = parse_expression(op_priority);

            // Декартово произведение работает с множествами
            if (op_token.value == "*") {
                if (!left.is_set || !right.is_set) {
                    throw runtime_error("Декартово произведение применяется к множествам");
                }
                Correspondence result = CARTESIAN_PRODUCT(left.set_value, right.set_value);
                left = Token(result);
                continue;
            }

            // Остальные операции работают с соответствиями
            if (left.is_set || right.is_set) {
                throw runtime_error("Бинарные операции применяются только к соответствиям");
            }

            Correspondence result;
            if (op_token.value == "|") {
                result = UNION(left.corr, right.corr);
            }
            else if (op_token.value == "&") {
                result = INTERSECTION(left.corr, right.corr);
            }
            else if (op_token.value == "-") {
                result = DIFFERENCE(left.corr, right.corr);
            }
            else if (op_token.value == "+") {
                result = SYMMETRIC_DIFFERENCE(left.corr, right.corr);
            }
            else if (op_token.value == "@") {
                result = COMPOSITION(left.corr, right.corr);
            }

            left = Token(result);
        }

        return left;
    }

public:
    explicit Parser(vector<Token> t)
            : tokens(std::move(t)), pos(0) {}

    Token parse() {
        return parse_expression();
    }
};

void ADD() {
    cout << "Введите название соответствия: ";
    string name;
    cin >> name;

    if (correspondences.find(name) != correspondences.end()) {
        cout << "Соответствие с таким именем уже существует!" << endl;
        return;
    }

    cin.ignore(); // Очищаем буфер

    // Ввод множества A
    cout << "Введите элементы множества A (через пробел, . для окончания): ";
    set<Element> A;
    string line;
    getline(cin, line);
    stringstream ssA(line);
    string input;

    while (ssA >> input) {
        if (input == ".") break;

        try {
            size_t pos = 0;
            int intValue = stoi(input, &pos);
            if (pos == input.length()) {
                A.insert(intValue);
                continue;
            }
        } catch (...) {}

        try {
            size_t pos = 0;
            double doubleValue = stod(input, &pos);
            if (pos == input.length()) {
                A.insert(doubleValue);
                continue;
            }
        } catch (...) {}

        if (input.length() == 1 && static_cast<unsigned char>(input[0]) < 128) {
            A.insert(input[0]);
        } else {
            A.insert(input);
        }
    }

    // Ввод множества B
    cout << "Введите элементы множества B (через пробел, . для окончания): ";
    set<Element> B;
    getline(cin, line);
    stringstream ssB(line);

    while (ssB >> input) {
        if (input == ".") break;

        try {
            size_t pos = 0;
            int intValue = stoi(input, &pos);
            if (pos == input.length()) {
                B.insert(intValue);
                continue;
            }
        } catch (...) {}

        try {
            size_t pos = 0;
            double doubleValue = stod(input, &pos);
            if (pos == input.length()) {
                B.insert(doubleValue);
                continue;
            }
        } catch (...) {}

        if (input.length() == 1 && static_cast<unsigned char>(input[0]) < 128) {
            B.insert(input[0]);
        } else {
            B.insert(input);
        }
    }

    // Ввод графика G
    cout << "Введите пары графика G (в формате 'элемент1 элемент2', . для окончания):" << endl;
    Graph G;

    while (true) {
        cout << "Пара: ";
        getline(cin, line);
        if (line == ".") break;

        stringstream ssPair(line);
        string first, second;
        if (!(ssPair >> first >> second)) {
            cout << "Некорректный формат пары. Используйте: элемент1 элемент2" << endl;
            continue;
        }

        Element elem1, elem2;

        // Обработка первого элемента
        try {
            size_t pos = 0;
            int intValue = stoi(first, &pos);
            if (pos == first.length()) {
                elem1 = intValue;
            } else {
                if (first.length() == 1 && static_cast<unsigned char>(first[0]) < 128) {
                    elem1 = first[0];
                } else {
                    elem1 = first;
                }
            }
        } catch (...) {
            if (first.length() == 1 && static_cast<unsigned char>(first[0]) < 128) {
                elem1 = first[0];
            } else {
                elem1 = first;
            }
        }

        // Обработка второго элемента
        try {
            size_t pos = 0;
            int intValue = stoi(second, &pos);
            if (pos == second.length()) {
                elem2 = intValue;
            } else {
                if (second.length() == 1 && static_cast<unsigned char>(second[0]) < 128) {
                    elem2 = second[0];
                } else {
                    elem2 = second;
                }
            }
        } catch (...) {
            if (second.length() == 1 && static_cast<unsigned char>(second[0]) < 128) {
                elem2 = second[0];
            } else {
                elem2 = second;
            }
        }

        G.insert(make_pair(elem1, elem2));
    }

    Correspondence corr(A, B, G);
    if (!corr.isValid()) {
        cout << "Ошибка: график содержит элементы вне AxB!" << endl;
        return;
    }

    correspondences[name] = corr;

    cout << "Созданное соответствие " << name << " = <A, B, G>:" << endl;
    cout << "A = { ";
    for (const auto& e : A) cout << elementToString(e) << " ";
    cout << "}" << endl;
    cout << "B = { ";
    for (const auto& e : B) cout << elementToString(e) << " ";
    cout << "}" << endl;
    cout << "G = { ";
    for (const auto& p : G) {
        cout << "(" << elementToString(p.first) << ","
             << elementToString(p.second) << ") ";
    }
    cout << "}" << endl;
}

void DELETE() {
    cout << "Введите имя соответствия для удаления: ";
    string name;
    cin >> name;

    if (correspondences.erase(name)) {
        cout << "Соответствие " << name << " удалено." << endl;
    } else {
        cout << "Соответствие " << name << " не найдено." << endl;
    }
}

void SHOW() {
    cout << "Все созданные соответствия: ";
    if (correspondences.empty()) {
        cout << "Нет созданных соответствий." << endl;
        return;
    }

    for (const auto& [name, corr] : correspondences) {
        cout << endl << name << " = <" << endl;
        cout << "  A = { ";
        for (const auto& e : corr.A) cout << elementToString(e) << " ";
        cout << "}" << endl;
        cout << "  B = { ";
        for (const auto& e : corr.B) cout << elementToString(e) << " ";
        cout << "}" << endl;
        cout << "  G = { ";
        for (const auto& p : corr.G) {
            cout << "(" << elementToString(p.first) << ","
                 << elementToString(p.second) << ") ";
        }
        cout << "}" << endl << ">" << endl;
    }
}

void POWER() {
    cout << "Введите имя соответствия: ";
    string name;
    cin >> name;
    if (correspondences.find(name) == correspondences.end()) {
        cout << "Такое соответствие не найдено." << endl;
        return;
    }
    const auto& corr = correspondences[name];
    cout << "Мощность соответствия " << name << ":" << endl;
    cout << "  |A| = " << corr.A.size() << " элементов" << endl;
    cout << "  |B| = " << corr.B.size() << " элементов" << endl;
    cout << "  |G| = " << corr.G.size() << " пар" << endl;
}

void CALL() {
    cout << "Введите выражение: ";
    string expr;
    cin.ignore();
    getline(cin, expr);

    if (expr.empty()) {
        cout << "Пустое выражение!" << endl;
        return;
    }

    try {
        vector<Token> tokens = tokenize(expr);
        Parser parser(tokens);
        Token result = parser.parse();

        if (result.is_set) {
            cout << "Результат (множество): { ";
            for (const auto& elem : result.set_value) {
                cout << elementToString(elem) << " ";
            }
            cout << "}" << endl;
        } else {
            const auto& corr = result.corr;
            cout << "Результат (соответствие): <" << endl;
            cout << "  A = { ";
            for (const auto& e : corr.A) cout << elementToString(e) << " ";
            cout << "}" << endl;
            cout << "  B = { ";
            for (const auto& e : corr.B) cout << elementToString(e) << " ";
            cout << "}" << endl;
            cout << "  G = { ";
            for (const auto& p : corr.G) {
                cout << "(" << elementToString(p.first) << ","
                     << elementToString(p.second) << ") ";
            }
            cout << "}" << endl << ">" << endl;
        }
    } catch (const exception& e) {
        cout << "Ошибка: " << e.what() << endl;
    }
}

int main() {
    setlocale(LC_ALL, "ru_RU.UTF-8");
    int n;
    do {
        cout << "\n=== СИСТЕМА РАБОТЫ С СООТВЕТСТВИЯМИ (A, B, G) ===" << endl;
        cout << "1. Добавление соответствия" << endl
             << "2. Удалить соответствие" << endl
             << "3. Показать все соответствия" << endl
             << "4. Мощность соответствия" << endl
             << "5. Выполнить операции" << endl
             << "6. Список операций" << endl
             << "7. Выход из программы" << endl
             << "Действие: ";
        cin >> n;
        switch(n) {
            case 1: ADD(); break;
            case 2: DELETE(); break;
            case 3: SHOW(); break;
            case 4: POWER(); break;
            case 5: CALL(); break;
            case 6:
                cout << "\nОПЕРАЦИИ:" << endl
                     << "  A | B           - объединение соответствий" << endl
                     << "  A & B           - пересечение соответствий" << endl
                     << "  A - B           - разность соответствий" << endl
                     << "  A + B           - симметрическая разность" << endl
                     << "  !A              - дополнение соответствия" << endl
                     << "  ~A              - инверсия (обратное соответствие)" << endl
                     << "  A @ B           - композиция соответствий" << endl
                     << "  X * Y           - декартово произведение множеств" << endl
                     << "  dom(A)          - область определения" << endl
                     << "  ran(A)          - область значений" << endl
                     << "  proj1(A)        - проекция на первую координату" << endl
                     << "  proj2(A)        - проекция на вторую координату" << endl
                     << "  im(A, X)        - образ множества X" << endl
                     << "  pre(A, Y)       - прообраз множества Y" << endl
                     << "  cart(X, Y)      - декартово произведение (функция)" << endl
                     << "\nПРИОРИТЕТ:" << endl
                     << "  1. ! ~ (унарные)" << endl
                     << "  2. * (декартово произведение)" << endl
                     << "  3. @ (композиция)" << endl
                     << "  4. & (пересечение)" << endl
                     << "  5. | (объединение)" << endl
                     << "  6. - + (разность)" << endl
                     << "\nПРИМЕРЫ:" << endl
                     << "  R = <{a b}, {1 2}, {(a,1) (b,2)}>" << endl
                     << "  S = <{1 2}, {x y}, {(1,x) (2,y)}>" << endl
                     << "  dom(R) = {a b}" << endl
                     << "  R @ S = <{a b}, {x y}, {(a,x) (b,y)}>" << endl
                     << "  {a b} * {1 2} = декартово произведение" << endl;
                break;
            default: n = 7;
        }
    } while (n != 7);

    return 0;
}