#include<iostream>
using namespace std;
int main()
{
	setlocale(LC_ALL, "rus");
	long long maxs,buff,N,first = 1;
	cout << "Введите N = ";
	cin >> N;
	if (N > 0)
	{
		maxs = log2(N)+1;
	}
	else
	{
		cout << "Число не существует " << endl;
		return 0;
	}
	buff = N;
	long long middle;
	int ch = 3;
	cout << "1 - угадал 0 - много 2 - мало" << endl;
	while (first <= N)
	{
	
		middle = first + (N - first) / 2;
		cout <<"Текущее число = " << middle << endl;
		cout << "Введите выбор = ";
		cin >> ch;
		if (ch == 1)
		{
			cout << "Максимальное кол-во шагов = " << maxs << endl;
			cout << buff << '\n';
			first = 1;
			while (first < buff && buff != 1)
			{
				cout << (buff + first) / 2 << '\n';
				buff = (buff + first) / 2;
			}
			break;
		}
		if (ch == 2)
		{
			first = middle+1;
		}
		if (ch == 0)
		{
			N = middle-1;
		}
	}

	return 0;
}