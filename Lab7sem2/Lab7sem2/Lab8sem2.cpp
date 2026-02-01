#include <iostream>
#include <vector>
#include <string>
#include <algorithm>
#include <limits>

using namespace std;

// Структура для представления предмета
struct Item {
    string name;
    int weight;
    int value;

    Item(string n, int w, int v) : name(n), weight(w), value(v) {}
};

// Функция для решения задачи о рюкзаке без повторений
pair<int, vector<Item>> knapsack_01(const vector<Item>& items, int capacity) {
    int n = items.size();

    // Создаем таблицу для динамического программирования
    vector<vector<int>> dp(n + 1, vector<int>(capacity + 1, 0));

    // Заполняем таблицу dp
    for (int i = 1; i <= n; i++) {
        for (int w = 1; w <= capacity; w++) {
            const Item& current_item = items[i - 1];

            // Если текущий предмет не помещается в рюкзак
            if (current_item.weight > w) {
                dp[i][w] = dp[i - 1][w];
            }
            else {
                // Выбираем максимум между:
                // 1. Не брать текущий предмет
                // 2. Взять текущий предмет + оптимальное заполнение оставшегося места
                dp[i][w] = max(dp[i - 1][w],
                    dp[i - 1][w - current_item.weight] + current_item.value);
            }
        }
    }

    // Восстанавливаем выбранные предметы
    vector<Item> selected_items;
    int w = capacity;
    int total_value = dp[n][capacity];

    for (int i = n; i > 0; i--) {
        if (dp[i][w] != dp[i - 1][w]) {
            // Предмет i-1 был выбран
            selected_items.push_back(items[i - 1]);
            w -= items[i - 1].weight;
        }
    }

    reverse(selected_items.begin(), selected_items.end());
    return make_pair(total_value, selected_items);
}

// Функция для безопасного ввода целого числа
int safeInputInt(const string& prompt) {
    int value;
    while (true) {
        cout << prompt;
        cin >> value;

        if (cin.fail()) {
            cin.clear();
            cin.ignore(numeric_limits<streamsize>::max(), '\n');
            cout << "Ошибка! Пожалуйста, введите целое число." << endl;
        }
        else if (value <= 0) {
            cout << "Ошибка! Число должно быть положительным." << endl;
        }
        else {
            cin.ignore(numeric_limits<streamsize>::max(), '\n');
            break;
        }
    }
    return value;
}

// Функция для ввода предметов
vector<Item> inputItems() {
    vector<Item> items;

    cout << "\nВведите информацию о предметах (для завершения введите пустое название):" << endl;

    while (true) {
        string name;
        cout << "\nНазвание предмета (или Enter для завершения): ";
        getline(cin, name);

        // Удаляем лишние пробелы
        name.erase(0, name.find_first_not_of(" "));
        name.erase(name.find_last_not_of(" ") + 1);

        if (name.empty()) {
            break;
        }

        int weight = safeInputInt("Вес предмета: ");
        int value = safeInputInt("Стоимость предмета: ");

        items.push_back(Item(name, weight, value));
        cout << "Предмет '" << name << "' добавлен!" << endl;
    }

    return items;
}

// Функция для вывода всех доступных предметов
void printAllItems(const vector<Item>& items) {
    cout << "\n" << string(50, '=') << endl;
    cout << "ВСЕ ДОСТУПНЫЕ ПРЕДМЕТЫ:" << endl;
    cout << string(50, '-') << endl;
    printf("%-3s %-15s %-8s %-10s %-12s\n", "№", "Название", "Вес", "Стоимость", "Отношение");
    cout << string(50, '-') << endl;

    for (size_t i = 0; i < items.size(); i++) {
        double ratio = static_cast<double>(items[i].value) / items[i].weight;
        printf("%-3zu %-15s %-8d %-10d %-12.2f\n",
            i + 1, items[i].name.c_str(), items[i].weight, items[i].value, ratio);
    }
}

// Главная функция
int main() {
    setlocale(LC_ALL,"rus");

    cout << "=== РЮКЗАК БЕЗ ПОВТОРЕНИЙ ===" << endl;
    cout << "Алгоритмы и структуры данных. Семестр 2. Лабораторная работа №8" << endl;
    cout << endl;

    // Ввод вместимости рюкзака
    int capacity = safeInputInt("Введите вместимость рюкзака (N): ");

    // Ввод предметов
    vector<Item> items = inputItems();

    if (items.empty()) {
        cout << "Не было добавлено ни одного предмета!" << endl;
        return 0;
    }

    // Решение задачи
    cout << "\n" << string(50, '=') << endl;
    cout << "РЕЗУЛЬТАТЫ:" << endl;
    cout << string(50, '=') << endl;

    auto result = knapsack_01(items, capacity);
    int max_value = result.first;
    vector<Item> selected_items = result.second;

    cout << "Максимальная стоимость: " << max_value << endl;
    cout << "Вместимость рюкзака: " << capacity << endl;
    cout << "Количество доступных предметов: " << items.size() << endl;

    cout << "\nВыбранные предметы:" << endl;
    cout << string(30, '-') << endl;

    int total_weight = 0;
    for (size_t i = 0; i < selected_items.size(); i++) {
        cout << i + 1 << ". " << selected_items[i].name
            << ": вес=" << selected_items[i].weight
            << ", стоимость=" << selected_items[i].value << endl;
        total_weight += selected_items[i].weight;
    }

    cout << string(30, '-') << endl;
    cout << "Общий вес: " << total_weight << endl;
    cout << "Общая стоимость: " << max_value << endl;
    cout << "Использовано места: " << total_weight << "/" << capacity << endl;

    // Вывод всех предметов для сравнения
    printAllItems(items);

    return 0;
}