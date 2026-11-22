#include <iostream>
#include <cstdlib>
#include <ctime>
#include <locale.h>
using namespace std;

void printMatr(int **a, int n)
{
	for (int i = 0; i < n; i++)
	{
		for (int j = 0; j < n; j++)
			cout << a[i][j] << "\t";
		cout << endl;
	}
}

int main()
{
	setlocale(LC_ALL, "Russian");
	srand(time(0));

	int n;
	cout << "Введите размер матрицы: ";
	cin >> n;

	int **a = new int *[n];
	for (int i = 0; i < n; i++)
		a[i] = new int[n];

	for (int i = 0; i < n; i++)
		for (int j = 0; j < n; j++)
			a[i][j] = rand() % 99 + 1;

	cout << "Исходная матрица:" << endl;
	printMatr(a, n);

	// главная и побочная диагонали
	for (int i = 0; i < n; i++)
	{
		a[i][i] = 0;
		a[i][n - 1 - i] = 0;
	}

	cout << "После обнуления диагоналей:" << endl;
	printMatr(a, n);

	for (int i = 0; i < n; i++)
		delete[] a[i];
	delete[] a;
	return 0;
}
