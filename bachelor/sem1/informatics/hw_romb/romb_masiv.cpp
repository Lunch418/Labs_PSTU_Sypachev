#include <iostream>
#include <locale.h>
using namespace std;

int main()
{
	setlocale(LC_ALL, "Russian");

	int n;
	int a[21][21];
	cout << "Введите нечетный размер ромба (не больше 21): ";
	cin >> n;
	if (n % 2 == 0)
	{
		cout << "Размер должен быть нечетным" << endl;
		return 0;
	}

	// -1 значит пусто
	for (int i = 0; i < n; i++)
		for (int j = 0; j < n; j++)
			a[i][j] = -1;

	int c = n / 2;
	for (int i = 0; i < n; i++)
	{
		int w = i;
		if (i > c)
			w = n - 1 - i;

		for (int j = c - w; j <= c + w; j++)
			a[i][j] = 0;
		a[i][c - w] = 1;
		a[i][c + w] = 1;
	}

	for (int i = 0; i < n; i++)
	{
		for (int j = 0; j < n; j++)
		{
			if (a[i][j] == -1)
				cout << "  ";
			else
				cout << a[i][j] << " ";
		}
		cout << endl;
	}

	return 0;
}
