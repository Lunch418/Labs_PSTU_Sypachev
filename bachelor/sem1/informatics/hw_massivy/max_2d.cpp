#include <iostream>
#include <locale.h>
using namespace std;

int main()
{
	setlocale(LC_ALL, "Russian");

	int n, m;
	int a[10][10];
	cout << "Введите количество строк и столбцов: ";
	cin >> n >> m;
	cout << "Введите элементы массива:" << endl;
	for (int i = 0; i < n; i++)
		for (int j = 0; j < m; j++)
			cin >> a[i][j];

	int mx = a[0][0];
	int imx = 0, jmx = 0;
	for (int i = 0; i < n; i++)
	{
		for (int j = 0; j < m; j++)
		{
			if (a[i][j] > mx)
			{
				mx = a[i][j];
				imx = i;
				jmx = j;
			}
		}
	}

	cout << "Максимальный элемент: " << mx << endl;
	cout << "Строка: " << imx << ", столбец: " << jmx << endl;

	return 0;
}
