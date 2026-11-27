#include <iostream>
#include <locale.h>
using namespace std;

// k = 1 - выше главной, k = 2 - выше побочной, k = 3 - выше обеих
void pokaz(int n, int k)
{
	for (int i = 0; i < n; i++)
	{
		for (int j = 0; j < n; j++)
		{
			bool nol = false;
			if (k == 1 && i < j)
				nol = true;
			if (k == 2 && i + j < n - 1)
				nol = true;
			if (k == 3 && i < j && i + j < n - 1)
				nol = true;

			if (nol)
				cout << "0 ";
			else
				cout << "1 ";
		}
		cout << endl;
	}
}

int main()
{
	setlocale(LC_ALL, "Russian");

	int n;
	cout << "Введите размер матрицы: ";
	cin >> n;

	cout << "Выше главной диагонали:" << endl;
	pokaz(n, 1);
	cout << "Выше побочной диагонали:" << endl;
	pokaz(n, 2);
	cout << "Выше обеих диагоналей:" << endl;
	pokaz(n, 3);

	return 0;
}
