#include <iostream>
#include <locale.h>
using namespace std;

// постфиксный инкремент i++
int main()
{
	setlocale(LC_ALL, "Russian");

	int n;
	cout << "Введите высоту треугольника: ";
	cin >> n;

	for (int i = 1; i <= n; i++)
	{
		for (int j = 1; j <= n - i; j++)
			cout << " ";
		for (int j = 1; j <= i; j++)
			cout << "*";
		cout << endl;
	}

	return 0;
}
