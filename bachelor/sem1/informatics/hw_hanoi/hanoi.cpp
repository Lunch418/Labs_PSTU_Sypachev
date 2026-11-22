#include <iostream>
#include <locale.h>
using namespace std;

int hod = 0;

// перенести n дисков со стержня a на b, c - вспомогательный
void hanoi(int n, int a, int b, int c)
{
	if (n == 0)
		return;
	hanoi(n - 1, a, c, b);
	hod++;
	cout << hod << ") диск " << n << ": " << a << " -> " << b << endl;
	hanoi(n - 1, c, b, a);
}

int main()
{
	setlocale(LC_ALL, "Russian");

	int n;
	cout << "Введите количество дисков: ";
	cin >> n;

	hanoi(n, 1, 3, 2);
	cout << "Всего ходов: " << hod << endl;

	return 0;
}
