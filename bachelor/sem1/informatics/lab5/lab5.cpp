#include <iostream>
#include <locale.h>
using namespace std;

const int MAXN = 10;

// ищем строку, где есть число x
int findRow(int b[], int n, int m, int x)
{
	for (int r = 0; r < n; r++)
		for (int j = 0; j < m; j++)
			if (b[r * m + j] == x)
				return r;
	return -1;
}

// восстановление матрицы
void restore(int b[], int n, int m, int a[][MAXN])
{
	int col0 = n * m; // первый столбец
	for (int i = 0; i < n; i++)
	{
		int r = findRow(b, n, m, b[col0 + i]);
		for (int j = 0; j < m; j++)
			a[i][j] = b[r * m + j];
	}
}

void printMatrix(int a[][MAXN], int n, int m)
{
	for (int i = 0; i < n; i++)
	{
		for (int j = 0; j < m; j++)
			cout << a[i][j] << "\t";
		cout << endl;
	}
}

int main()
{
	setlocale(LC_ALL, "Russian");

	// вариант 25
	int n, m;
	cout << "Введите размерность матрицы n и m: ";
	cin >> n >> m;

	int b[2 * MAXN * MAXN];
	cout << "Введите " << 2 * n * m << " элементов одномерного массива: ";
	for (int i = 0; i < 2 * n * m; i++)
		cin >> b[i];

	int a[MAXN][MAXN];
	restore(b, n, m, a);

	cout << "Восстановленная матрица:" << endl;
	printMatrix(a, n, m);

	return 0;
}
