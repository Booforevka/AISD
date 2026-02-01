#include<iostream>
#include<string>
using namespace std;

struct stack
{
    char data;
    stack* next;
};

void push(int indata, stack*& Example)
{
    stack* e = new stack;
    e->data = indata;
    e->next = Example;
    Example = e;
}

char pop(stack*& Example)
{
    if (Example == NULL)
    {
        cout << "Стек пуст\n";
        return '\0';  
    }
    else
    {
        stack* e;
        int x = Example->data;
        e = Example;
        if (Example)
        {
            Example = Example->next;
        }
        delete e;
        return x;
    }
}

bool isEmpty(stack* e)
{
    return e == nullptr;
}

bool istruescobka(char ch1, char ch2)
{
    return (ch1 == '(' && ch2 == ')') || (ch1 == '{' && ch2 == '}') || (ch1 == '[' && ch2 == ']');
}

bool proverkanaskobku(string stroka, stack* e)
{
    for (char ch : stroka)
    {
        if (ch == '(' || ch == '[' || ch == '{')
            push(ch, e);
        else if (ch == ')' || ch == '}' || ch == ']')
        {
            if (isEmpty(e))  
                return false;

            if (!istruescobka(e->data, ch))  
                return false;

            pop(e);
        }
    }
    return isEmpty(e);  
}

int main()
{
    setlocale(LC_ALL, "rus");
    string stroka;
    stack* e = nullptr;
    cout << "Введите строку\n";
    getline(cin, stroka);
    if (proverkanaskobku(stroka, e))
        cout << "скобки расставлены верно\n";
    else
        cout << "скобки расставлены не верно\n";
    return 0;
}