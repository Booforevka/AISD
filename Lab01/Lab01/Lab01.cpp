#include <iostream>
#include<ctime>
using namespace std;

unsigned long long zad3(int n)
{
	if (n == 0) return 0;
	if (n == 1) return 1;
	return zad3(n-1) + zad3(n-2);
}
unsigned long long zad2(int n)
{
	unsigned long long chislo1 = 1;
	unsigned long long chislo2 = 0;
	if (n == 0) 
		return 0;
	for (size_t i = 1; i < n; i++)
	{
		int temp = chislo1;
		chislo1 += chislo2;
		chislo2 = temp;
	}
	return chislo1;
}
int main()
{
	clock_t start, end;
	setlocale(LC_ALL, "rus");
	int n = 0;
	while(true){
		cout <<"номер последовательности =" << n << endl;
		start = clock();
		cout << "Через линейную функцию = " << zad2(n) << " ";
		end = clock();
		int time = (end - start) / CLOCKS_PER_SEC;
		printf_s("ММ %d СС %d\n", time / 60, time % 60);
		start = clock();
		cout << "Через рекурсивную функцию = " << zad3(n) << " ";
		end = clock();
		time = (end - start) / CLOCKS_PER_SEC;
		printf_s("ММ %d СС %d\n", time / 60, time % 60);
		n++;
	}
	return 0;
}
