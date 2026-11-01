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

	bool F = false;
	int i = 0;
	// F = true, если нашли соседей не по возрастанию
	while (!F && i < n - 1)
	{
		if (a[i] >= a[i + 1])
			F = true;
		i++;
	}

	if (F)
		cout << "Массив не упорядочен по возрастанию" << endl;
	else
		cout << "Массив упорядочен по возрастанию" << endl;

	return 0;
}
