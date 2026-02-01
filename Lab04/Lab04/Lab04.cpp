#include<iostream>
using namespace std;
void quicksort(int* A, int min, int last)
{
	int fir = min, la = last;
	int mid = A[(min + last) / 2];
	do
	{
		while (A[fir] < mid)fir++;
		while (A[la] > mid)la--;
		if (fir <= la)
		{
			swap(A[fir], A[la]);
			fir++;
			la--;
		}

	} while (fir < la);
	if (min < la) quicksort(A, min, la);
	if (fir < last) quicksort(A, fir, last);
}
int main()
{
	setlocale(LC_ALL, "rus");	
	srand(time(0));
	long long N,sum;
		cout << "N = ";
		cin >> N;
	while(true){
		if (0 >= N || N > 10000)
		{
			cout << "Введите правильное число = ";
			cin >> N;
		}
		else break;
	}
	int* A = new int[N];
	cout << "Все товары:\n";
	for (int i = 0; i < N; i++)
	{
		A[i] = rand() % 100 + 1;
		cout << A[i]<< " ";
	}
	quicksort(A, 0, N-1);
	cout << endl;
	sum = 0;
	for (int i = 0, j = N - 1; j >= i; i++, j--)
	{
		sum += A[j];
	}
	int	left = 0, right = N - 1;
	while (left <= right)
	{
		if (left < right) cout << A[right] << " " << A[left] << " ";
		else cout <<A[right];
		left++;right--;
	}
	cout << " - это один из возможных вариантов чека" << endl;
	cout << sum <<" - максимальная сумма чека";

	return 0;
}