#include <iostream>
#include <locale.h>
using namespace std;

int main()
{
	setlocale(LC_ALL, "Russian");

	int n;
	int a[100];
	cout << "Введите количество элементов: ";
	cin >> n;
	cout << "Введите элементы массива: ";
	for (int i = 0; i < n; i++)
		cin >> a[i];

	int mx = a[0], mn = a[0];
	int imx = 0, imn = 0;
	int kmx = 1, kmn = 1;

	// все считаем за один проход
	for (int i = 1; i < n; i++)
	{
		if (a[i] > mx)
		{
			mx = a[i];
			imx = i;
			kmx = 1;
		}
		else if (a[i] == mx)
			kmx++;

		if (a[i] < mn)
		{
			mn = a[i];
			imn = i;
			kmn = 1;
		}
		else if (a[i] == mn)
			kmn++;
	}

	cout << "Максимум: " << mx << ", индекс " << imx << ", номер " << imx + 1 << endl;
	cout << "Минимум: " << mn << ", индекс " << imn << ", номер " << imn + 1 << endl;
	if (kmx > 1)
		cout << "Элементов равных максимуму: " << kmx << endl;
	if (kmn > 1)
		cout << "Элементов равных минимуму: " << kmn << endl;

	return 0;
}
