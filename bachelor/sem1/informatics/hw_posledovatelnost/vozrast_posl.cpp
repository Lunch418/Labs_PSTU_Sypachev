#include <iostream>
#include <locale.h>
using namespace std;

int main()
{
	setlocale(LC_ALL, "Russian");

	int a, b;
	bool ok = true;
	cout << "Введите числа (0 - конец ввода): ";
	cin >> a;

	if (a == 0)
	{
		cout << "Последовательность пустая" << endl;
	}
	else
	{
		cin >> b;
		while (b != 0)
		{
			if (b <= a)
				ok = false;
			a = b;
			cin >> b;
		}

		if (ok)
			cout << "Последовательность возрастающая" << endl;
		else
			cout << "Последовательность не возрастающая" << endl;
	}

	return 0;
}
