#include <iostream>
#include <string>
#include <map>
#include <queue>
#include <vector>
#include <iomanip>
#include <algorithm>
#include<Windows.h>
using namespace std;

// Структура узла дерева Хаффмана
struct HuffmanNode {
    char character;
    int frequency;
    HuffmanNode* left;
    HuffmanNode* right;

    HuffmanNode(char ch, int freq) : character(ch), frequency(freq), left(nullptr), right(nullptr) {}
};

// Компаратор для приоритетной очереди (минимальная куча)
struct Compare {
    bool operator()(HuffmanNode* left, HuffmanNode* right) {
        return left->frequency > right->frequency;
    }
};


class HuffmanCoder {
private:
    map<char, int> frequencyMap;
    map<char, string> huffmanCodes;
    HuffmanNode* root;
    string encodedText;

    
    void calculateFrequency(const string& text) {
        frequencyMap.clear();
        for (char ch : text) {
            frequencyMap[ch]++;
        }
    }

    
    HuffmanNode* buildHuffmanTree() {
        priority_queue<HuffmanNode*, vector<HuffmanNode*>, Compare> minHeap;

        // Создаем узлы для каждого символа
        for (auto& pair : frequencyMap) {
            minHeap.push(new HuffmanNode(pair.first, pair.second));
        }

        // Строим дерево
        while (minHeap.size() > 1) {
            HuffmanNode* left = minHeap.top();
            minHeap.pop();

            HuffmanNode* right = minHeap.top();
            minHeap.pop();

            HuffmanNode* parent = new HuffmanNode('\0', left->frequency + right->frequency);
            parent->left = left;
            parent->right = right;

            minHeap.push(parent);
        }

        return minHeap.top();
    }

    // Генерация кодов Хаффмана
    void generateCodes(HuffmanNode* node, string code) {
        if (node == nullptr) return;

        // Если это листовой узел
        if (node->left == nullptr && node->right == nullptr) {
            huffmanCodes[node->character] = code.empty() ? "0" : code;
            return;
        }

        generateCodes(node->left, code + "0");
        generateCodes(node->right, code + "1");
    }

    // Кодирование текста
    string encode(const string& text) {
        string result = "";
        for (char ch : text) {
            result += huffmanCodes[ch];
        }
        return result;
    }

    // Освобождение памяти дерева
    void deleteTree(HuffmanNode* node) {
        if (node == nullptr) return;
        deleteTree(node->left);
        deleteTree(node->right);
        delete node;
    }

public:
    HuffmanCoder() : root(nullptr) {}

    ~HuffmanCoder() {
        deleteTree(root);
    }

    // Основной метод кодирования
    void process(const string& text) {
        if (text.empty()) {
            cout << "Ошибка: текст пустой!" << endl;
            return;
        }

        calculateFrequency(text);
        root = buildHuffmanTree();
        huffmanCodes.clear();
        generateCodes(root, "");
        encodedText = encode(text);
    }

    // А) Вывод таблицы встречаемости символов
    void printFrequencyTable() {
        cout << "\n--------------------------------------------------------------------" << endl;
        cout << "|  А) ТАБЛИЦА ВСТРЕЧАЕМОСТИ СИМВОЛОВ В ТЕКСТЕ                      |" << endl;
        cout << "|==================================================================|" << endl;
        cout << "|  Символ  |  Количество  |  Процент (%)  |  Визуализация         |" << endl;
        cout << "|----------|--------------|---------------|-----------------------|" << endl;

        int totalChars = 0;
        for (auto& pair : frequencyMap) {
            totalChars += pair.second;
        }

        // Создаем вектор для сортировки по частоте
        vector<pair<char, int>> sortedFreq(frequencyMap.begin(), frequencyMap.end());
        sort(sortedFreq.begin(), sortedFreq.end(),
            [](const pair<char, int>& a, const pair<char, int>& b) {
                return a.second > b.second;
            });

        for (auto& pair : sortedFreq) {
            char ch = pair.first;
            int count = pair.second;
            double percent = (count * 100.0) / totalChars;

            string displayChar = (ch == ' ') ? "пробел" : string(1, ch);

            cout << "|    " << setw(6) << left << displayChar << "|";
            cout << "      " << setw(7) << right << count << "|";
            cout << "      " << setw(7) << fixed << setprecision(2) << percent << "|  ";

            // Визуализация (прогресс-бар)
            int barLength = static_cast<int>(percent / 5);
            for (int i = 0; i < 20; i++) {
                if (i < barLength) cout << "|";
                else cout << "/";
            }
            cout << " |" << endl;
        }

        
    }

    // Б) Вывод таблицы соответствия символов и кодов
    void printCodesTable() {
        cout << "\n--------------------------------------------------------------------" << endl;
        cout << "|  Б) ТАБЛИЦА СООТВЕТСТВИЯ СИМВОЛОВ И КОДОВЫХ ПОСЛЕДОВАТЕЛЬНОСТЕЙ  |" << endl;
        cout << "|-------------------------------------------------------------------|" << endl;
        cout << "|  Символ  |  Код Хаффмана                    |  Длина (бит)       |" << endl;
        cout << "|----------|----------------------------------|--------------------|" << endl;

        // Создаем вектор для сортировки по длине кода
        vector<pair<char, string>> sortedCodes(huffmanCodes.begin(), huffmanCodes.end());
        sort(sortedCodes.begin(), sortedCodes.end(),
            [](const pair<char, string>& a, const pair<char, string>& b) {
                return a.second.length() < b.second.length();
            });

        for (auto& pair : sortedCodes) {
            char ch = pair.first;
            string code = pair.second;

            string displayChar = (ch == ' ') ? "пробел" : string(1, ch);

            cout << "|    " << setw(6) << left << displayChar << "|  ";
            cout << setw(32) << left << code << "|";
            cout << "         " << setw(9) << right << code.length() << " |" << endl;
        }

        cout << "---------------------------------------------------------------------" << endl;
    }

    // В) Вывод выходной последовательности
    void printEncodedText(const string& originalText) {
        cout << "\n--------------------------------------------------------------------" << endl;
        cout << "|  В) ВЫХОДНАЯ КОДОВАЯ ПОСЛЕДОВАТЕЛЬНОСТЬ                          |" << endl;
        cout << "|------------------------------------------------------------------|" << endl;

        cout << "|  Исходный текст:                                                 |" << endl;
        cout << "|  " << setw(64) << left << originalText << " |" << endl;
        cout << "|-------------------------------------------------------------------|" << endl;
        cout << "|  Закодированная последовательность:                              |" << endl;

        // Выводим закодированный текст по частям (по 64 символа в строке)
        for (size_t i = 0; i < encodedText.length(); i += 64) {
            string part = encodedText.substr(i, 64);
            cout << "|  " << setw(64) << left << part << " |" << endl;
        }

        cout << "|------------------------------------------------------------------|" << endl;

        // Статистика сжатия
        int originalBits = originalText.length() * 8;
        int compressedBits = encodedText.length();
        double compressionRatio = (1.0 - (double)compressedBits / originalBits) * 100;

        cout << "|  СТАТИСТИКА СЖАТИЯ:                                              |" << endl;
        cout << "|  |- Исходный размер:       " << setw(6) << originalBits << " бит ("
            << originalText.length() << " символов x 8)        |" << endl;
        cout << "|  |- Сжатый размер:         " << setw(6) << compressedBits
            << " бит                              |" << endl;
        cout << "|  -Степень сжатия:        " << setw(6) << fixed << setprecision(2)
            << compressionRatio << " %                               |" << endl;
        cout << "--------------------------------------------------------------------" << endl;
    }

    // Вывод всей информации
    void printAllResults(const string& originalText) {
        printFrequencyTable();
        printCodesTable();
        printEncodedText(originalText);
    }
};

int main() {
    // Установка кодировки для корректного отображения русских символов
    setlocale(LC_ALL, "Russian");
    SetConsoleCP(1251);
    SetConsoleOutputCP(1251);
    cout << "          ЛАБОРАТОРНАЯ РАБОТА № 6: АЛГОРИТМ ХАФФМАНА              " << endl;
    cout << "            Кодирование текста префиксными кодами               " << endl;
    string inputText;

    cout << "\nВведите текст для кодирования: ";
    getline(cin, inputText);

    if (inputText.empty()) {
        cout << "\nОшибка: текст не может быть пустым!" << endl;
        return 1;
    }

    HuffmanCoder coder;
    coder.process(inputText);
    coder.printAllResults(inputText);

    cout << "\nНажмите Enter для завершения...";
    cin.get();

    return 0;
}