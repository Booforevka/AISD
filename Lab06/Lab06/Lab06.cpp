#include<iostream>
#include<ctime>
#include<string>
#include<chrono>

#define INT_MAX 32767  
using namespace std;


struct PhoneRecord {
    int phoneNumber;
    string ownerName;
    PhoneRecord* next;  

    PhoneRecord(int phone, string name) : phoneNumber(phone), ownerName(name), next(nullptr) {}
};


class HashTable {
private:
    PhoneRecord** table;  
    int size;

    
    int hashFunction(int key) {
        return key % size;
    }

public:
    
    HashTable(int tableSize) {
        size = tableSize;
        table = new PhoneRecord * [size];
        
        for (int i = 0; i < size; i++) {
            table[i] = nullptr;
        }
    }

    
    ~HashTable() {
        
        for (int i = 0; i < size; i++) {
            PhoneRecord* current = table[i];
            while (current != nullptr) {
                PhoneRecord* temp = current;
                current = current->next;
                delete temp;
            }
        }
        delete[] table;
    }

    
    void insert(int phoneNumber, string ownerName) {
        if (phoneNumber > INT_MAX) {
            cout << "Ошибка: номер телефона превышает INT_MAX (" << INT_MAX << ")" << endl;
            return;
        }

        int index = hashFunction(phoneNumber);

        
        PhoneRecord* current = table[index];
        while (current != nullptr) {
            if (current->phoneNumber == phoneNumber) {
                current->ownerName = ownerName;  
                return;
            }
            current = current->next;
        }

        
        PhoneRecord* newRecord = new PhoneRecord(phoneNumber, ownerName);

        
        newRecord->next = table[index];
        table[index] = newRecord;
    }

    
    bool remove(int phoneNumber) {
        int index = hashFunction(phoneNumber);

        PhoneRecord* current = table[index];
        PhoneRecord* prev = nullptr;

        
        while (current != nullptr && current->phoneNumber != phoneNumber) {
            prev = current;
            current = current->next;
        }

        
        if (current == nullptr) {
            return false;
        }

        
        if (prev == nullptr) {
            
            table[index] = current->next;
        }
        else {
            
            prev->next = current->next;
        }

        delete current;
        return true;
    }

    
    PhoneRecord* search(int phoneNumber) {
        int index = hashFunction(phoneNumber);

        PhoneRecord* current = table[index];
        while (current != nullptr) {
            if (current->phoneNumber == phoneNumber) {
                return current;
            }
            current = current->next;
        }

        return nullptr;  
    }

    
    void display() {
        for (int i = 0; i < size; i++) {
            cout << "Индекс " << i << ": ";

            if (table[i] == nullptr) {
                cout << "пусто" << endl;
            }
            else {
                PhoneRecord* current = table[i];
                while (current != nullptr) {
                    cout << "(" << current->phoneNumber << ", " << current->ownerName << ") ";
                    current = current->next;
                }
                cout << endl;
            }
        }
    }

    
    int getCollisionCount() {
        int collisions = 0;

        for (int i = 0; i < size; i++) {
            int chainLength = 0;
            PhoneRecord* current = table[i];

            while (current != nullptr) {
                chainLength++;
                current = current->next;
            }

            if (chainLength > 1) {
                collisions += chainLength - 1;
            }
        }

        return collisions;
    }

    
    double measureSearchTime(int* phonesToSearch, int count) {
        auto start = chrono::high_resolution_clock::now();

        for (int i = 0; i < count; i++) {
            search(phonesToSearch[i]);
        }

        auto end = chrono::high_resolution_clock::now();
        chrono::duration<double, milli> duration = end - start;

        return duration.count();
    }

    
    int getTotalElements() {
        int count = 0;
        for (int i = 0; i < size; i++) {
            PhoneRecord* current = table[i];
            while (current != nullptr) {
                count++;
                current = current->next;
            }
        }
        return count;
    }
    
    
    int getSize() {
        return size;
    }
};


int generateRandomPhone() {
    return rand() % INT_MAX;
}


void autoFillHashTable(HashTable& phoneBook, int numElements, int*& phones) {
    
    string names[] = { "Иванов", "Петров", "Сидоров", "Смирнов", "Кузнецов",
                      "Соколов", "Попов", "Лебедев", "Козлов", "Новиков" };

    
    srand(static_cast<unsigned int>(time(nullptr)));
    for (int i = 0; i < numElements; i++) {
        int phone = generateRandomPhone();
        string name = names[rand() % 10];
        phoneBook.insert(phone, name);
        phones[i] = phone;
    }

    
    int tableSize = phoneBook.getSize();
    int collisionIndex = numElements;
   
}



int main()
{
    setlocale(LC_ALL, "rus");
    cout << "INT_MAX = " << INT_MAX << endl;

    int tableSize = 0;
    int numElements = 0;
    
    cout << "Введите размер хеш-таблицы: ";
    cin >> tableSize;
    
    cout << "Введите количество элементов для автоматического заполнения: ";
    cin >> numElements;
    
    
    HashTable phoneBook(tableSize);
    
    
    int* phones = new int[numElements + 15];  
    
    
    autoFillHashTable(phoneBook, numElements, phones);
    
    int choice = 0;
    do {
        cout << "\n===== МЕНЮ =====\n";
        cout << "1. Показать всю таблицу\n";
        cout << "2. Добавить новую запись\n";
        cout << "3. Удалить запись\n";
        cout << "4. Найти запись\n";
        cout << "5. Кол-во колизий";
        cout << "0. Выход\n";
        cout << "Выберите действие: ";
        cin >> choice;
        
        switch (choice) {
            case 1: {
                cout << "\nТаблица телефонов:\n";
                phoneBook.display();
                break;
            }
            case 2: {
                int phone;
                string name;
                cout << "Введите номер телефона (не более " << INT_MAX << "): ";
                cin >> phone;
                cout << "Введите имя владельца: ";
                cin >> name;
                
                auto start = chrono::high_resolution_clock::now();
                phoneBook.insert(phone, name);
                auto end = chrono::high_resolution_clock::now();
                chrono::duration<double, milli> duration = end - start;
                
                cout << "Запись добавлена. Время операции: " << duration.count() << " мс\n";
                break;
            }
            case 3: {
                int phone;
                cout << "Введите номер телефона для удаления: ";
                cin >> phone;
                
                auto start = chrono::high_resolution_clock::now();
                bool removed = phoneBook.remove(phone);
                auto end = chrono::high_resolution_clock::now();
                chrono::duration<double, milli> duration = end - start;
                
                if (removed) {
                    cout << "Запись успешно удалена. Время операции: " << duration.count() << " мс\n";
                } else {
                    cout << "Запись не найдена. Время операции: " << duration.count() << " мс\n";
                }
                break;
            }
            case 4: {
                int phone;
                cout << "Введите номер телефона для поиска: ";
                cin >> phone;
                
                auto start = chrono::high_resolution_clock::now();
                PhoneRecord* found = phoneBook.search(phone);
                auto end = chrono::high_resolution_clock::now();
                chrono::duration<double, milli> duration = end - start;
                
                if (found) {
                    cout << "Найдена запись: " << found->phoneNumber << ", " << found->ownerName;
                    cout << ". Время поиска: " << duration.count() << " мс\n";
                } else {
                    cout << "Запись не найдена. Время поиска: " << duration.count() << " мс\n";
                }
                break;
            }
            case 5: {
                cout << "Кол-во колизий = " << phoneBook.getCollisionCount();
                break;
            }
            case 0:
                cout << "Выход из программы.\n";
                break;
            default:
                cout << "Неверный выбор. Попробуйте снова.\n";
        }
    } while (choice != 0);
    
    
    delete[] phones;
    
    return 0;
}
