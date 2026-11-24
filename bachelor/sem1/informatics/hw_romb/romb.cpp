#include <iostream>
#include <locale.h>
using namespace std;

int main()
{
	setlocale(LC_ALL, "Russian");

	int n;
	cout << "Введите нечетный размер ромба: ";
	cin >> n;
	if (n % 2 == 0)
	{
		cout << "Размер должен быть нечетным" << endl;
		return 0;
	}

	int c = n / 2;
	for (int i = 0; i < n; i++)
	{
		// w - половина ширины ромба в строке i
		int w = i;
		if (i > c)
			w = n - 1 - i;

		for (int j = 0; j < n; j++)
		{
			int d = j - c;
			if (d < 0)
				d = -d;

			if (d == w)
				cout << "1 ";
			else if (d < w)
				cout << "0 ";
			else
				cout << "  ";
		}
		cout << endl;
	}

	return 0;
}
