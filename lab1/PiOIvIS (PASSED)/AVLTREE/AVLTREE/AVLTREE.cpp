#include <iostream>
#include <string>
#include <limits>
#include <iomanip>
#include <queue>
#include <cmath>
#include <vector>
#include <chrono>
#include <random>
#include <algorithm>

using namespace std;
using namespace chrono;

// Структура узла дерева
struct Node {
    Node* left;
    Node* right;
    int height;
    int data;
    // Конструктор узла
    Node(int value) :left(nullptr), right(nullptr), height(1), data(value) {}
};

// Класс AVL-дерева
class AVLTree {
private:
    Node* root; // Корень дерева

    // Функция получения высоты узла
    int static Height(Node* node) {
        if (node == nullptr) return 0;
        return node->height;
    }

    // Функция обновления высоты узла
    void static UpdateHeight(Node* node) {
        if (node == nullptr) return;
        node->height = 1 + max(Height(node->left), Height(node->right));
    }

    // Функция вычисления коэффициента балансировки
    int static BalanceFactor(Node* node) {
        if (node == nullptr) return 0;
        return Height(node->left) - Height(node->right);
    }

    // Функция для поворота вправо
    static Node* RightRotate(Node* y) {
        Node* x = y->left;
        Node* T2 = x->right;

        x->right = y;
        y->left = T2;

        UpdateHeight(y);
        UpdateHeight(x);

        return x;
    }

    // Функция для поворота влево
    static Node* LeftRotate(Node* x) {
        Node* y = x->right;
        Node* T2 = y->left;

        y->left = x;
        x->right = T2;

        UpdateHeight(x);
        UpdateHeight(y);

        return y;
    }

    // Функция для балансировки узла
    static Node* Balance(Node* node) {
        if (node == nullptr) return nullptr;

        int balance = BalanceFactor(node);

        // Left Left Case
        if (balance > 1 && BalanceFactor(node->left) >= 0) {
            return RightRotate(node);
        }

        // Left Right Case
        if (balance > 1 && BalanceFactor(node->left) < 0) {
            node->left = LeftRotate(node->left);
            return RightRotate(node);
        }

        // Right Right Case
        if (balance < -1 && BalanceFactor(node->right) <= 0) {
            return LeftRotate(node);
        }

        // Right Left Case
        if (balance < -1 && BalanceFactor(node->right) > 0) {
            node->right = RightRotate(node->right);
            return LeftRotate(node);
        }

        return node;
    }

    // Функция нахождения минимального узла в поддереве
    Node* MinValueNode(Node* node) {
        Node* current = node;
        while (current != nullptr && current->left != nullptr) {
            current = current->left;
        }
        return current;
    }

    // Функция нахождения максимального узла в поддереве
    Node* MaxValueNode(Node* node) {
        Node* current = node;
        while (current != nullptr && current->right != nullptr) {
            current = current->right;
        }
        return current;
    }

    // Функция рекурсивного добавления узла
    Node* Insert(Node* node, int key) {
        if (node == nullptr) return new Node(key);

        if (key < node->data) {
            node->left = Insert(node->left, key);
        }
        else if (key > node->data) {
            node->right = Insert(node->right, key);
        }
        else {
            return node; // Дубликаты не допускаются
        }

        UpdateHeight(node);
        return Balance(node);
    }

    // Функция рекурсивного удаления узла
    Node* DeleteNode(Node* root, int key) {
        if (root == nullptr) return root;

        if (key < root->data) {
            root->left = DeleteNode(root->left, key);
        }
        else if (key > root->data) {
            root->right = DeleteNode(root->right, key);
        }
        else {
            // Узел с одним или без детей
            if (root->left == nullptr || root->right == nullptr) {
                Node* temp = (root->left != nullptr) ? root->left : root->right;

                if (temp == nullptr) {
                    delete root;
                    return nullptr;
                }
                else {
                    *root = *temp;
                    delete temp;
                }
            }
            else {
                // Узел с двумя детьми
                Node* temp = MinValueNode(root->right);
                root->data = temp->data;
                root->right = DeleteNode(root->right, temp->data);
            }
        }

        if (root == nullptr) return root;

        UpdateHeight(root);
        return Balance(root);
    }

    // Функция рекурсивного поиска узла
    bool Search(Node* node, int key) {
        if (node == nullptr) return false;

        if (key == node->data) return true;

        if (key < node->data) {
            return Search(node->left, key);
        }
        else {
            return Search(node->right, key);
        }
    }

    // Функция обхода дерева в порядке "левый-корень-правый" (симметричный)
    void InOrder(Node* node) {
        if (node != nullptr) {
            InOrder(node->left);
            cout << node->data << " ";
            InOrder(node->right);
        }
    }

    // Функция обхода дерева в порядке "корень-левый-правый" (прямой)
    void PreOrder(Node* node) {
        if (node != nullptr) {
            cout << node->data << " ";
            PreOrder(node->left);
            PreOrder(node->right);
        }
    }

    // Функция обхода дерева в порядке "левый-правый-корень" (обратный)
    void PostOrder(Node* node) {
        if (node != nullptr) {
            PostOrder(node->left);
            PostOrder(node->right);
            cout << node->data << " ";
        }
    }

    // Функция удаления поддерева
    void DestroyTree(Node* node) {
        if (node != nullptr) {
            DestroyTree(node->left);
            DestroyTree(node->right);
            delete node;
        }
    }

    // Вспомогательная функция для графического вывода дерева
    void PrintTreeHelper(Node* node, int level, vector<string>& lines, int left, int right) {
        if (node == nullptr) return;

        int mid = (left + right) / 2;

        // Записываем значение узла
        string valueStr = to_string(node->data);
        int startPos = mid - valueStr.length() / 2;
        for (size_t i = 0; i < valueStr.length(); i++) {
            lines[static_cast<std::vector<std::string, std::allocator<std::string>>::size_type>(level) * 2][startPos + i] = valueStr[i];
        }

        // Добавляем связь с левым ребенком
        if (node->left != nullptr) {
            int leftMid = (left + startPos - 1) / 2;

            // Вертикальная линия
            for (int i = level * 2 + 1; i < (level + 1) * 2; i++) {
                lines[i][leftMid] = '|';
            }

            // Горизонтальная линия
            for (int i = leftMid + 1; i < startPos; i++) {
                lines[(static_cast<std::vector<std::string, std::allocator<std::string>>::size_type>(level) + 1) * 2 - 1][i] = '-';
            }

            PrintTreeHelper(node->left, level + 1, lines, left, startPos - 1);
        }

        // Добавляем связь с правым ребенкоv
        if (node->right != nullptr) {
            int rightMid = (startPos + valueStr.length() + right) / 2;

            // Вертикальная линия
            for (int i = level * 2 + 1; i < (level + 1) * 2; i++) {
                lines[i][rightMid] = '|';
            }

            // Горизонтальная линия
            for (int i = startPos + valueStr.length(); i < rightMid; i++) {
                lines[(static_cast<std::vector<std::string, std::allocator<std::string>>::size_type>(level) + 1) * 2 - 1][i] = '-';
            }

            PrintTreeHelper(node->right, level + 1, lines, startPos + valueStr.length(), right);
        }
    }

    // Вычисление ширины дерева
    int GetTreeWidth() {
        int h = height();
        return (1 << h) * 4; // 2^h * 4
    }

    // Вычисление высоты для вывода
    int GetTreeHeightForDisplay() {
        return height() * 3;
    }

public:
    // Конструктор
    AVLTree() : root(nullptr) {}

    // Деструктор
    ~AVLTree() {
        DestroyTree(root);
    }

    // Добавление данных в дерево
    void insert(int key) {
        root = Insert(root, key);
    }

    // Удаление данных из дерева
    void remove(int key) {
        root = DeleteNode(root, key);
    }

    // Поиск данных в дереве
    bool search(int key) {
        return Search(root, key);
    }

    // Вывод дерева в симметричном порядке
    void printInOrder() {
        cout << "In-order: ";
        InOrder(root);
        cout << endl;
    }

    // Вывод дерева в прямом порядке
    void printPreOrder() {
        cout << "Pre-order: ";
        PreOrder(root);
        cout << endl;
    }

    // Вывод дерева в обратном порядке
    void printPostOrder() {
        cout << "Post-order: ";
        PostOrder(root);
        cout << endl;
    }

    // Получение высоты дерева
    int height() {
        return Height(root);
    }

    // Проверка на пустоту
    bool empty() {
        return root == nullptr;
    }

    // Поиск минимального элемента
    int findMin() {
        if (root == nullptr) throw runtime_error("Tree is empty");
        return MinValueNode(root)->data;
    }

    // Поиск максимального элемента
    int findMax() {
        if (root == nullptr) throw runtime_error("Tree is empty");
        return MaxValueNode(root)->data;
    }

    // Графический вывод дерева с использованием - и |
    void printTree() {
        if (root == nullptr) {
            cout << "Дерево пустое!" << endl;
            return;
        }

        int displayHeight = GetTreeHeightForDisplay();
        int width = GetTreeWidth();

        // Создаем строки для вывода
        vector<string> lines(displayHeight, string(width, ' '));

        // Заполняем строки
        PrintTreeHelper(root, 0, lines, 0, width - 1);

        cout << "\nГрафическое представление AVL-дерева:\n";
        cout << "========================================\n";

        // Выводим строки
        bool hasContent = false;
        for (const auto& line : lines) {
            // Проверяем, есть ли в строке не пробелы
            if (line.find_first_not_of(' ') != string::npos) {
                hasContent = true;
                cout << line << endl;
            }
        }
        cout << "========================================\n";
    }

    // Очистка дерева
    void clear() {
        DestroyTree(root);
        root = nullptr;
    }
};

// Вспомогательная функция: безопасный ввод чисел
static int getInput(const string& prompt) {
    int value;
    while (true) {
        cout << prompt;
        if (cin >> value) {
            cin.ignore(numeric_limits<streamsize>::max(), '\n');
            break;
        }
        else {
            cin.clear();
            cin.ignore(numeric_limits<streamsize>::max(), '\n');
            cout << "Ошибка! Введите целое число: ";
        }
    }
    return value;
}

// Функция тестирования производительности
static void testPerformance() {
    cout << "\n=== ТЕСТИРОВАНИЕ ПРОИЗВОДИТЕЛЬНОСТИ AVL-ДЕРЕВА ===\n";
    cout << "==================================================\n\n";

    random_device rd;
    mt19937 gen(rd());
    uniform_int_distribution<> dist(1, 1000000);

    const int NUM_OPERATIONS = 10000;
    const int NUM_SEARCH_OPS = 10000;
    vector<int> testData(NUM_OPERATIONS);
    vector<int> searchData(NUM_SEARCH_OPS);
    generate(testData.begin(), testData.end(), [&]() { return dist(gen); });
    generate(searchData.begin(), searchData.end(), [&]() { return dist(gen); });

    cout << "ТАБЛИЦА 1: Время выполнения операций\n";
    cout << string(90, '=') << endl;
    cout << left << setw(25) << "ОПЕРАЦИЯ"
        << setw(15) << "КОЛ-ВО"
        << setw(20) << "ОБЩЕЕ ВРЕМЯ"
        << setw(20) << "ВРЕМЯ/ОПЕРАЦИЮ" << endl;
    cout << string(90, '=') << endl;

    AVLTree tree;

    // Прогрев для поиска
    for (int i = 0; i < 1000; i++) {
        volatile bool result = tree.search(dist(gen));
        (void)result;
    }

    // 1. Последовательная вставка
    {
        AVLTree testTree;
        auto start = high_resolution_clock::now();
        for (int i = 0; i < NUM_OPERATIONS; i++) {
            testTree.insert(i);
        }
        auto end = high_resolution_clock::now();
        auto duration = duration_cast<microseconds>(end - start);
        double perOp = duration.count() / (double)NUM_OPERATIONS;
        cout << left << setw(25) << "Последовательная вставка"
            << setw(15) << NUM_OPERATIONS
            << setw(20) << duration.count() << " мкс"
            << fixed << setprecision(3) << perOp << " мкс" << endl;
    }

    // 2. Случайная вставка
    {
        AVLTree testTree;
        auto start = high_resolution_clock::now();
        for (int value : testData) {
            testTree.insert(value);
        }
        auto end = high_resolution_clock::now();
        auto duration = duration_cast<microseconds>(end - start);
        double perOp = duration.count() / (double)NUM_OPERATIONS;
        cout << left << setw(25) << "Случайная вставка"
            << setw(15) << NUM_OPERATIONS
            << setw(20) << duration.count() << " мкс"
            << fixed << setprecision(3) << perOp << " мкс" << endl;
    }

    // 3. Поиск (успешный)
    {
        AVLTree testTree;
        for (int i = 0; i < NUM_OPERATIONS; i++) {
            testTree.insert(testData[i]);
        }

        vector<int> successfulSearchData(NUM_SEARCH_OPS);
        for (int i = 0; i < NUM_SEARCH_OPS; i++) {
            successfulSearchData[i] = testData[i % NUM_OPERATIONS];
        }

        volatile int foundCount = 0;

        auto start = high_resolution_clock::now();
        for (int i = 0; i < NUM_SEARCH_OPS; i++) {
            volatile bool result = testTree.search(successfulSearchData[i]);
            if (result) foundCount++;
        }
        auto end = high_resolution_clock::now();
        auto duration = duration_cast<microseconds>(end - start);
        double perOp = duration.count() / (double)NUM_SEARCH_OPS;
        cout << left << setw(25) << "Поиск (успешный)"
            << setw(15) << NUM_SEARCH_OPS
            << setw(20) << duration.count() << " мкс"
            << fixed << setprecision(3) << perOp << " мкс" << endl;
    }

    // 4. Поиск (неуспешный)
    {
        AVLTree testTree;
        for (int i = 0; i < NUM_OPERATIONS; i++) {
            testTree.insert(testData[i]);
        }

        volatile int notFoundCount = 0;

        auto start = high_resolution_clock::now();
        for (int i = 0; i < NUM_SEARCH_OPS; i++) {
            volatile bool result = testTree.search(searchData[i] + 2000000);
            if (!result) notFoundCount++;
        }
        auto end = high_resolution_clock::now();
        auto duration = duration_cast<microseconds>(end - start);
        double perOp = duration.count() / (double)NUM_SEARCH_OPS;
        cout << left << setw(25) << "Поиск (неуспешный)"
            << setw(15) << NUM_SEARCH_OPS
            << setw(20) << duration.count() << " мкс"
            << fixed << setprecision(3) << perOp << " мкс" << endl;
    }

    // 5. Удаление
    {
        AVLTree testTree;
        for (int value : testData) {
            testTree.insert(value);
        }

        auto start = high_resolution_clock::now();
        for (int i = 0; i < NUM_OPERATIONS; i++) {
            testTree.remove(testData[i]);
        }
        auto end = high_resolution_clock::now();
        auto duration = duration_cast<microseconds>(end - start);
        double perOp = duration.count() / (double)NUM_OPERATIONS;
        cout << left << setw(25) << "Удаление"
            << setw(15) << NUM_OPERATIONS
            << setw(20) << duration.count() << " мкс"
            << fixed << setprecision(3) << perOp << " мкс" << endl;
    }

    // 6. Смешанные операции
    {
        AVLTree testTree;
        volatile int operationCount = 0;

        auto start = high_resolution_clock::now();
        for (int i = 0; i < NUM_OPERATIONS; i++) {
            switch (i % 3) {
            case 0:
                testTree.insert(testData[i]);
                operationCount++;
                break;
            case 1:
            {
                volatile bool result = testTree.search(testData[i]);
                operationCount += result ? 1 : 0;
            }
            break;
            case 2:
                testTree.remove(testData[i]);
                operationCount++;
                break;
            }
        }
        auto end = high_resolution_clock::now();
        auto duration = duration_cast<microseconds>(end - start);
        double perOp = duration.count() / (double)NUM_OPERATIONS;
        cout << left << setw(25) << "Смешанные операции"
            << setw(15) << NUM_OPERATIONS
            << setw(20) << duration.count() << " мкс"
            << fixed << setprecision(3) << perOp << " мкс" << endl;
    }

    cout << string(90, '=') << endl;

    // 7. Зависимость времени от размера дерева
    cout << "\nТАБЛИЦА 2: Зависимость времени от размера дерева\n";
    cout << string(100, '=') << endl;
    cout << left << setw(10) << "РАЗМЕР (n)"
        << setw(15) << "ВСТАВКА, мкс"
        << setw(20) << "ПОИСК, мкс/оп"
        << setw(20) << "ВЫСОТА (пр.)"
        << setw(20) << "ВЫСОТА (теор.)"
        << setw(15) << "НАЙДЕНО" << endl;
    cout << string(100, '=') << endl;

    vector<int> sizes = { 100, 1000, 5000, 10000, 50000 };
    for (int n : sizes) {
        vector<int> data(n);
        generate(data.begin(), data.end(), [&]() { return dist(gen); });

        // Тест вставки
        AVLTree sizeTree;
        auto startInsert = high_resolution_clock::now();
        for (int i = 0; i < n; i++) {
            sizeTree.insert(data[i]);
        }
        auto endInsert = high_resolution_clock::now();
        auto insertTime = duration_cast<microseconds>(endInsert - startInsert).count();

        // Тест поиска
        const int SEARCH_OPS = 1000000;
        vector<int> searchTestData(SEARCH_OPS);
        generate(searchTestData.begin(), searchTestData.end(), [&]() { return dist(gen); });

        volatile long long totalFound = 0;

        auto startSearch = high_resolution_clock::now();
        for (int i = 0; i < SEARCH_OPS; i++) {
            volatile bool result = sizeTree.search(searchTestData[i]);
            totalFound += result ? 1 : 0;
        }
        auto endSearch = high_resolution_clock::now();
        auto searchTime = duration_cast<microseconds>(endSearch - startSearch).count();
        double searchPerOp = searchTime / (double)SEARCH_OPS;

        int practicalHeight = sizeTree.height();
        double theoreticalHeight = ceil(1.44 * log2(n + 2) - 0.328);

        cout << left << setw(10) << n
            << setw(15) << fixed << setprecision(1) << insertTime
            << setw(20) << fixed << setprecision(3) << searchPerOp
            << setw(20) << practicalHeight
            << setw(20) << fixed << setprecision(1) << theoreticalHeight
            << setw(15) << totalFound << endl;
    }
    cout << string(100, '=') << endl;
}

// Функция отображения меню
static void displayMenu() {
    cout << "\n=== AVL Tree Menu ===" << endl;
    cout << "1. Добавить элемент" << endl;
    cout << "2. Удалить элемент" << endl;
    cout << "3. Найти элемент" << endl;
    cout << "4. Вывести дерево (In-order)" << endl;
    cout << "5. Вывести дерево (Pre-order)" << endl;
    cout << "6. Вывести дерево (Post-order)" << endl;
    cout << "7. Найти минимум" << endl;
    cout << "8. Найти максимум" << endl;
    cout << "9. Вывести высоту дерева" << endl;
    cout << "10. Проверить пустоту" << endl;
    cout << "11. Графический вывод дерева" << endl;
    cout << "12. Тестирование производительности" << endl;
    cout << "0. Выход" << endl;
    cout << "Выберите действие: ";
}

// Основная функция
int main() {
    setlocale(LC_ALL, "RU");
    AVLTree tree;
    int choice;

    do {
        displayMenu();
        if (!(cin >> choice)) {
            cin.clear();
            cin.ignore(numeric_limits<streamsize>::max(), '\n');
            cout << "Неверный выбор!" << endl;
            continue;
        }
        cin.ignore(numeric_limits<streamsize>::max(), '\n');

        switch (choice) {
        case 1: {
            int value = getInput("Введите элемент для добавления: ");
            tree.insert(value);
            cout << "Элемент " << value << " добавлен." << endl;
            break;
        }
        case 2: {
            int value = getInput("Введите элемент для удаления: ");
            if (tree.search(value)) {
                tree.remove(value);
                cout << "Элемент " << value << " удален." << endl;
            }
            else {
                cout << "Элемент " << value << " не найден." << endl;
            }
            break;
        }
        case 3: {
            int value = getInput("Введите элемент для поиска: ");
            if (tree.search(value)) {
                cout << "Элемент " << value << " найден." << endl;
            }
            else {
                cout << "Элемент " << value << " не найден." << endl;
            }
            break;
        }
        case 4:
            tree.printInOrder();
            break;
        case 5:
            tree.printPreOrder();
            break;
        case 6:
            tree.printPostOrder();
            break;
        case 7:
            try {
                int minVal = tree.findMin();
                cout << "Минимальный элемент: " << minVal << endl;
            }
            catch (const exception& e) {
                cout << e.what() << endl;
            }
            break;
        case 8:
            try {
                int maxVal = tree.findMax();
                cout << "Максимальный элемент: " << maxVal << endl;
            }
            catch (const exception& e) {
                cout << e.what() << endl;
            }
            break;
        case 9:
            cout << "Высота дерева: " << tree.height() << endl;
            break;
        case 10:
            cout << "Дерево " << (tree.empty() ? "пустое" : "не пустое") << endl;
            break;
        case 11:
            tree.printTree();
            break;
        case 12:
            testPerformance();
            break;
        case 0:
            cout << "Выход..." << endl;
            break;
        default:
            cout << "Неверный выбор!" << endl;
        }
    } while (choice != 0);
    return 0;
}