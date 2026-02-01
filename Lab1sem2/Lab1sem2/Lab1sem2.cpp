#include <iostream>
using namespace std;

void hanoi(int i, int k, int n)
{
    if (n == 1) {
        cout << "Диск 1 со стержня " << i << " на " << k << ".\n";
    }
    else {
        int Buff = 6 - i - k; 			
        hanoi(i, Buff, n - 1);
        cout << "Диск " << n << " со стержня " << i << " на " << k << ".\n";
        hanoi(Buff, k, n - 1);
    }
}

int main()
{
    setlocale(LC_ALL, "rus");
    cout << "Введите начальный стержень = ";
    int i = 0;
    while (true)
    {
        cin.clear();
        cin >> i;
        if (i < 1 || i > 3)
        {
            cout << "Неверный стержень\n";
        }
        else
        {
            break;
        }
    }
    int k = 0; cout << "Введите конечный стержень = ";
    while (true)
    {
        cin.clear();
        cin >> k;
        if (k < 1 || k > 3 || k == i)
        {
            cout << "Неверный стержень\n";
        }
        else
        {
            break;
        }
    }
    int n = 0; cout << "Введите кол-во дисков= ";
    while (true)
    {
        cin.clear();
        cin >> n;
        if (n < 1 || n > INT_MAX)
        {
            cout << "Неверное кол-во дисков\n";
        }
        else
        {
            break;
        }
    }

    hanoi(i, k, n);
    return 0;
}
