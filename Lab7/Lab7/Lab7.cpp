#include <iostream>
#include <vector>
#include <algorithm>

using namespace std;

// Функция для нахождения максимальной возрастающей подпоследовательности
pair<int, vector<int>> findLongestIncreasingSubsequence(const vector<int>& sequence) {
    int n = sequence.size();

    // dp[i] хранит длину НВП, заканчивающейся на i-м элементе
    vector<int> dp(n, 1);

    // prev[i] хранит индекс предыдущего элемента в НВП
    vector<int> prev(n, -1);

    // Заполняем массивы dp и prev
    for (int i = 0; i < n; i++) {
        for (int j = 0; j < i; j++) {
            if (sequence[j] < sequence[i] && dp[j] + 1 > dp[i]) {
                dp[i] = dp[j] + 1;
                prev[i] = j;
            }
        }
    }

    // Находим максимальную длину и её позицию
    int maxLength = 0;
    int maxIndex = -1;

    for (int i = 0; i < n; i++) {
        if (dp[i] > maxLength) {
            maxLength = dp[i];
            maxIndex = i;
        }
    }

    // Восстанавливаем подпоследовательность
    vector<int> subsequence;
    int currentIndex = maxIndex;

    while (currentIndex != -1) {
        subsequence.push_back(sequence[currentIndex]);
        currentIndex = prev[currentIndex];
    }

    // Переворачиваем, так как восстанавливали с конца
    reverse(subsequence.begin(), subsequence.end());

    return make_pair(maxLength, subsequence);
}

// Функция для ввода последовательности
vector<int> inputSequence() {
    int n;
    cout << "Введите число элементов последовательности: ";
    cin >> n;

    if (n <= 0) {
        cout << "Число элементов должно быть положительным." << endl;
        return vector<int>();
    }

    vector<int> sequence(n);
    cout << "Введите " << n << " элементов последовательности:" << endl;

    for (int i = 0; i < n; i++) {
        cout << "Элемент " << i + 1 << ": ";
        cin >> sequence[i];
    }

    return sequence;
}

// Функция для вывода результата
void printResult(int length, const vector<int>& subsequence) {
    cout << "\nДлина максимальной возрастающей подпоследовательности: " << length << endl;
    cout << "Максимальная возрастающая подпоследовательность:" << endl;

    for (size_t i = 0; i < subsequence.size(); i++) {
        cout << subsequence[i];
        if (i != subsequence.size() - 1) {
            cout << ", ";
        }
    }
    cout << endl;
}

// Пример из задания
void runExample() {
    vector<int> sequence = { 5, 10, 6, 12, 3, 24, 7, 8 };

    cout << "Пример последовательности: ";
    for (size_t i = 0; i < sequence.size(); i++) {
        cout << sequence[i];
        if (i != sequence.size() - 1) {
            cout << ", ";
        }
    }
    cout << endl;

    auto result = findLongestIncreasingSubsequence(sequence);
    printResult(result.first, result.second);
}


void runUserInput() {
    vector<int> sequence = inputSequence();

    if (sequence.empty()) {
        return;
    }

    auto result = findLongestIncreasingSubsequence(sequence);
    printResult(result.first, result.second);
}

int main() {
    setlocale(LC_ALL, "rus");

    cout << "Программа для нахождения максимальной возрастающей подпоследовательности" << endl;
    cout << "1 - Запустить пример из задания" << endl;
    cout << "2 - Ввести свою последовательность" << endl;

    int choice;
    cout << "Выберите опцию (1 или 2): ";
    cin >> choice;

    switch (choice) {
    case 1:
        runExample();
        break;
    case 2:
        runUserInput();
        break;
    default:
        cout << "Неверный выбор. Запускаю пример." << endl;
        runExample();
        break;
    }

    return 0;
}