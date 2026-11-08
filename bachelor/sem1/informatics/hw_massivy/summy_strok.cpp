#include <iostream>
#include <locale.h>
using namespace std;

int main()
{
	setlocale(LC_ALL, "Russian");

	int a[2][4];
	cout << "Введите матрицу 2x4:" << endl;
	for (int i = 0; i < 2; i++)
		for (int j = 0; j < 4; j++)
			cin >> a[i][j];

	for (int i = 0; i < 2; i++)
	{
		int sum = 0;
		for (int j = 0; j < 4; j++)
			sum += a[i][j];
		cout << "Сумма строки " << i + 1 << ": " << sum << endl;
	}

	return 0;
}
