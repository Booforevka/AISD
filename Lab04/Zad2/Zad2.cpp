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
	int N;
	cout << "Введите кол-во призёров = ";
	cin >> N;
	int* A = new int[N];
	for (size_t i = 0; i < N; i++)
	{
		A[i] = rand() % 100 + 1;
		cout << A[i] << " ";
	}
	cout << endl;
	quicksort(A, 0, N - 1);
	int count = 3,counts = 0,buff = 0;
	for (int i = N-1;i >= 0; i--)
	{
		if (A[i] != buff)
		{
			buff = A[i];
			count--;
		}
		if (count == -1 )
			break;
		counts++;
	}

	cout<<"\nКол-во призёров = " << counts;
	return 0;
}