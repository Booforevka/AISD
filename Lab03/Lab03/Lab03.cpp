#include<iostream>
#include<ctime>
using namespace std;
void vyvod(int* A, int N)
{
	cout << endl;
	for (int i = 0; i < N; i++)
	{
		cout << *(A + i) << " ";
	}
}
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

	} while (fir<=la);
	if (min < la) quicksort(A, min, la);
	if (fir < last) quicksort(A, fir, last);
}
int main()
{
	setlocale(LC_ALL, "rus");
	srand(NULL);
	int N;
	cout << "Введите N = ";
	cin >> N;
	int* A = new int[N];
	int* B = new int[N];
	for (int i = 0; i < N; i++)
	{
		A[i] = rand() % 100;
	}
	for (int i = 0; i < N; i++)
	{
		*(B + i) = *(A + i);
	}
	cout << endl << "Пузырьковая сортировка";
	int start = clock();
	while (true)
	{
		int swaps1 = 0;
		for (int i = 1; i < N; i++)
		{
			if (B[i] < B[i - 1])
			{
				swap(B[i - 1], B[i]);
				swaps1++;
			}
		}
		if (swaps1 == 0)
		{
			break;
		}
	}
	int end = clock();
	int time = (end - start) / CLOCKS_PER_SEC;
	vyvod(B, N);
	printf_s("\nММ %d СС %d\n", time / 60, time % 60);
	for (int i = 0; i < N; i++)
	{
		*(B + i) = *(A + i);
	}
	cout << endl << "Метод вставками ";
	start = clock();
	for (int i = 1; i < N; i++) {
		int key = B[i];
		int j = i - 1;
		while (j >= 0 && B[j] > key) {
			B[j + 1] = B[j];
			j--;
		}
		B[j + 1] = key;
	}
	end = clock();
	time = (end - start) / CLOCKS_PER_SEC;
	vyvod(B, N);
	printf_s("\nММ %d СС %d\n", time / 60, time % 60);
	for (int i = 0; i < N; i++)
	{
		*(B + i) = *(A + i);
	}
	cout << endl << "Сортировка выбором ";
	start = clock();
	for (int i = 0; i < N - 1; i++)
	{
		int min = i; 
		for (int i2 = i + 1; i2 < N; i2++)
		{
			if (B[i2] < B[min])
				min = i2;
		}
		swap(B[i], B[min]);
	}
	end = clock();
	time = (end - start) / CLOCKS_PER_SEC;
	vyvod(B, N);
	printf_s("\nММ %d СС %d\n", time / 60, time % 60);
	for (int i = 0; i < N; i++)
	{
		*(B + i) = *(A + i);
	}
	cout << endl << "Быстрая сортировка ";
	start = clock();
	quicksort(B, 0, N-1);
	end = clock();
	vyvod(B, N);
	time = (end - start) / CLOCKS_PER_SEC;
	printf_s("\nММ %d СС %d\n", time / 60, time % 60);
	delete[] A, B;
	return 0;

}