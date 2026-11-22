#include <iostream>
#include <locale.h>
using namespace std;

const int MAXN = 10;

// удаление четных строк
void del(int a[][MAXN], int &n, int m)
{
	int k = 0;
	for (int i = 0; i < n; i++)
	{
		if ((i + 1) % 2 != 0)
		{
			for (int j = 0; j < m; j++)
				a[k][j] = a[i][j];
			k++;
		}
	}
	n = k;
}

// удаление элементов между нулями
void del(int a[], int &n)
{
	int k = 0;
	bool inside = false; // между нулями или нет
	for (int i = 0; i < n; i++)
	{
		if (a[i] == 0)
		{
			a[k++] = a[i];
			inside = !inside;
		}
		else if (!inside)
			a[k++] = a[i];
	}
	n = k;
}

int main()
{
	setlocale(LC_ALL, "Russian");

	// вариант 25
	int n, m;
	cout << "Введите количество строк и столбцов матрицы: ";
	cin >> n >> m;
	int a[MAXN][MAXN];
	cout << "Введите элементы матрицы:" << endl;
	for (int i = 0; i < n; i++)
		for (int j = 0; j < m; j++)
			cin >> a[i][j];

	del(a, n, m);
	cout << "Матрица без четных строк:" << endl;
	for (int i = 0; i < n; i++)
	{
		for (int j = 0; j < m; j++)
			cout << a[i][j] << "\t";
		cout << endl;
	}

	int k;
	cout << "Введите количество элементов массива: ";
	cin >> k;
	int b[100];
	cout << "Введите элементы массива: ";
	for (int i = 0; i < k; i++)
		cin >> b[i];

	del(b, k);
	cout << "Массив после удаления элементов между нулями: ";
	for (int i = 0; i < k; i++)
		cout << b[i] << " ";
	cout << endl;

	return 0;
}
