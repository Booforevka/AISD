#include <iostream>
#include<string>
#include <iomanip>
#include <limits>
#include"Windows.h"
using namespace std;

struct Tree
{
    int key;
    char text[100];
    Tree* Left, * Right;
};

Tree* makeTree(Tree* Root);
Tree* list(int i, char* s);
Tree* insertElem(Tree* Root, int key, char* s);
Tree* search(Tree* n, int key);
Tree* delet(Tree* Root, int key);
void view(Tree* t, int level);
bool delAll(Tree* t);
int countBranchesAtLevel(Tree* t, int level);
void printElementsAtLevel(Tree* t, int currentLevel, int targetLevel);
int getIntInput(const string& prompt);

Tree* Root = NULL;

int main()
{
    setlocale(LC_ALL, "Russian");
    SetConsoleCP(1251);
    int key, choice, n, level;
    Tree* rc;
    char s[5];

    while (true)
    {
        cout << "\n======== МЕНЮ ========\n";
        cout << "1. Создание дерева\n";
        cout << "2. Добавление элемента\n";
        cout << "3. Поиск по ключу\n";
        cout << "4. Удаление элемента\n";
        cout << "5. Вывод дерева\n";
        cout << "6. Подсчет и вывод ветвей n-го уровня\n";
        cout << "7. Очистка дерева\n";
        cout << "8. Выход\n";
        cout << "=====================\n";

        choice = getIntInput("Ваш выбор: ");

        switch (choice)
        {
        case 1:
            Root = makeTree(Root);
            break;

        case 2:
            if (Root == NULL) {
                cout << "\nСначала создайте дерево!\n";
                break;
            }
            key = getIntInput("\nВведите ключ: ");
            cout << "Введите слово (не более 100 символов): ";
            cin >> setw(5) >> s;
            insertElem(Root, key, s);
            cout << "Элемент добавлен!\n";
            break;

        case 3:
            if (Root == NULL) {
                cout << "\nДерево пустое!\n";
                break;
            }
            key = getIntInput("\nВведите ключ: ");
            rc = search(Root, key);
            if (rc != NULL) {
                cout << "\n=======================\n";
                cout << "Найденный элемент:\n";
                cout << "Ключ: " << rc->key << "\n";
                cout << "Слово: " << rc->text << "\n";
                cout << "=======================\n";
            }
            break;

        case 4:
            if (Root == NULL) {
                cout << "\nДерево пустое!\n";
                break;
            }
            key = getIntInput("\nВведите удаляемый ключ: ");
            Root = delet(Root, key);
            break;

        case 5:
            if (Root != NULL) {
                cout << "\n=======================\n";
                cout << "Дерево (повернуто на 90° влево):\n";
                cout << "=======================\n";
                view(Root, 0);
            }
            else {
                cout << "\nДерево пустое!\n";
            }
            break;

        case 6:
            if (Root == NULL) {
                cout << "\nДерево пустое!\n";
                break;
            }
            level = getIntInput("\nВведите уровень: ");
            if (level < 0) {
                cout << "Уровень не может быть отрицательным!\n";
                break;
            }
            n = countBranchesAtLevel(Root, level);
            cout << "\n=======================\n";
            cout << "Количество ветвей на уровне " << level << ": " << n << "\n";

            if (n > 0) {
                cout << "\nЭлементы на уровне " << level << ":\n";
                cout << "-----------------------\n";
                printElementsAtLevel(Root, 0, level);
                cout << "=======================\n";
            }
            else {
                cout << "На этом уровне нет элементов.\n";
                cout << "=======================\n";
            }
            break;

        case 7:
            if (Root == NULL) {
                cout << "\nДерево уже пустое!\n";
                break;
            }
            if (delAll(Root)) {
                Root = NULL;
                cout << "\nДерево успешно очищено!\n";
            }
            break;

        case 8:
            cout << "\nПрограмма завершена.\n";
            exit(0);

        default:
            cout << "\nНеверный выбор. Попробуйте снова.\n";
        }
    }
}


int getIntInput(const string& prompt) {
    int value;
    string input;
    bool valid = false;

    cout << prompt;

    while (!valid) {
        cin.ignore(cin.rdbuf()->in_avail());
        cin >> input;

        
        valid = true;
        size_t startPos = (input[0] == '-') ? 1 : 0;  

        for (size_t i = startPos; i < input.length(); i++) {
            if (!isdigit(input[i])) {
                valid = false;
                break;
            }
        }

        
        if (input.empty() || (input.length() == 1 && input[0] == '-')) {
            valid = false;
        }

        if (!valid) {
            cout << "Ошибка! Введите целое число: ";
            cin.clear();
            cin.ignore();
        }
    }

    
    value = stoi(input);

    
    cin.ignore();

    return value;
}

Tree* makeTree(Tree* Root)
{
    int key;
    char s[5];

    cout << "\n=======================\n";
    cout << "Создание дерева (для завершения введите отрицательное число)\n";
    cout << "=======================\n";

    if (Root != NULL) {
        cout << "Дерево уже существует! Очистите его перед созданием нового.\n";
        return Root;
    }

    key = getIntInput("\nВведите ключ корня: ");
    cout << "Введите слово корня (не более 100 символов): ";
    cin >> setw(5) >> s;
    Root = list(key, s);
    cout << "Корень создан!\n";

    while (true)
    {
        key = getIntInput("\nВведите ключ (отрицательное число для завершения): ");
        if (key < 0) break;

        cout << "Введите слово (не более 100 символов): ";
        cin >> setw(5) >> s;
        insertElem(Root, key, s);
        cout << "Элемент добавлен!\n";
    }

    cout << "\nДерево успешно создано!\n";
    return Root;
}

Tree* list(int i, char* s)
{
    Tree* t = new Tree;
    t->key = i;

    
    int j;
    for (j = 0; j < 4 && s[j] != '\0'; j++) {
        t->text[j] = s[j];
    }
    t->text[j] = '\0'; 

    t->Left = t->Right = NULL;
    return t;
}

Tree* insertElem(Tree* t, int key, char* s)
{
    if (t == NULL) {
        return list(key, s);
    }

    Tree* current = t;
    Tree* parent = NULL;
    bool found = false;

    
    while (current && !found)
    {
        parent = current;
        if (key == current->key) {
            found = true;
            cout << "Предупреждение: Ключ " << key << " уже существует! Значение обновлено.\n";
            
            int j;
            for (j = 0; j < 4 && s[j] != '\0'; j++) {
                current->text[j] = s[j];
            }
            current->text[j] = '\0';
        }
        else if (key < current->key)
            current = current->Left;
        else
            current = current->Right;
    }

    if (!found) {
        Tree* newNode = list(key, s);

        if (key < parent->key)
            parent->Left = newNode;
        else
            parent->Right = newNode;

        return newNode;
    }

    return current;
}

Tree* delet(Tree* Root, int key)
{
    if (Root == NULL) {
        cout << "\nДерево пустое!\n";
        return NULL;
    }

    Tree* Del = Root;
    Tree* Prev_Del = NULL;

    
    while (Del != NULL && Del->key != key)
    {
        Prev_Del = Del;
        if (Del->key > key)
            Del = Del->Left;
        else
            Del = Del->Right;
    }

    if (Del == NULL) {
        cout << "\nЭлемент с ключом " << key << " не найден!\n";
        return Root;
    }

    Tree* R;

    
    if (Del->Right == NULL)
        R = Del->Left;
    else if (Del->Left == NULL)
        R = Del->Right;
    else {
        
        Tree* Prev_R = Del;
        R = Del->Left;

        while (R->Right != NULL) {
            Prev_R = R;
            R = R->Right;
        }

        if (Prev_R == Del)
            R->Right = Del->Right;
        else {
            R->Right = Del->Right;
            Prev_R->Right = R->Left;
            R->Left = Del->Left;
        }
    }

    
    if (Del == Root)
        Root = R;
    else if (Del->key < Prev_Del->key)
        Prev_Del->Left = R;
    else
        Prev_Del->Right = R;

    cout << "\n=======================\n";
    cout << "Удален элемент:\n";
    cout << "Ключ: " << Del->key << "\n";
    cout << "Слово: " << Del->text << "\n";
    cout << "=======================\n";

    delete Del;
    return Root;
}

Tree* search(Tree* n, int key)
{
    if (n == NULL)
        return NULL;

    if (key == n->key)
        return n;
    else if (key < n->key)
        return search(n->Left, key);
    else
        return search(n->Right, key);
}

void view(Tree* t, int level)
{
    if (t == NULL)
        return;

    
    view(t->Right, level + 1);

    
    cout << setw(level * 4) << "";
    cout << "--|" << t->key << ": " << t->text << endl;

    
    view(t->Left, level + 1);
}

bool delAll(Tree* t)
{
    if (t == NULL)
        return false;

    
    delAll(t->Left);
    delAll(t->Right);
    delete t;

    return true;
}


int countBranchesAtLevel(Tree* t, int level)
{
    if (t == NULL)
        return 0;

    if (level == 0)
        return 1;

    return countBranchesAtLevel(t->Left, level - 1) +
        countBranchesAtLevel(t->Right, level - 1);
}


void printElementsAtLevel(Tree* t, int currentLevel, int targetLevel)
{
    if (t == NULL)
        return;

    if (currentLevel == targetLevel) {
        cout << "Ключ: " << t->key << ", Слово: " << t->text << endl;
        return;
    }

    
    printElementsAtLevel(t->Left, currentLevel + 1, targetLevel);
    printElementsAtLevel(t->Right, currentLevel + 1, targetLevel);
}