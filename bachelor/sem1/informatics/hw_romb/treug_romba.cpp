#include <iostream>
#include <locale.h>
using namespace std;

int main()
{
	setlocale(LC_ALL, "Russian");

	int w;
	cout << "Введите нечетную ширину основания: ";
	cin >> w;
	if (w < 3 || w % 2 == 0)
	{
		cout << "Ширина должна быть нечетной и не меньше 3" << endl;
		return 0;
	}

	int c = w / 2;
	int h = c + 1;
	for (int i = 0; i < h; i++)
	{
		for (int j = 0; j < w; j++)
		{
			int d = j - c;
			if (d < 0)
				d = -d;

			// стороны и основание - 1, внутри - 0
			if (d == i || (i == h - 1 && d < i))
				cout << "1 ";
			else if (d < i)
				cout << "0 ";
			else
				cout << "  ";
		}
		cout << endl;
	}

	return 0;
}
