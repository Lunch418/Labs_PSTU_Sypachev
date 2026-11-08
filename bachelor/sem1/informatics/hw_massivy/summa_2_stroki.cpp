#include <iostream>
#include <locale.h>
using namespace std;

int main()
{
	setlocale(LC_ALL, "Russian");

	int m;
	int a[2][100];
	cout << "Введите количество столбцов: ";
	cin >> m;
	for (int i = 0; i < 2; i++)
	{
		cout << "Введите строку " << i + 1 << ": ";
		for (int j = 0; j < m; j++)
			cin >> a[i][j];
	}

	int sum = 0;
	for (int i = 0; i < 2; i++)
		for (int j = 0; j < m; j++)
			sum += a[i][j];

	cout << "Сумма всех элементов: " << sum << endl;

	return 0;
}
