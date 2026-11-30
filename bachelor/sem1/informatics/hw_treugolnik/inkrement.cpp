#include <iostream>
#include <locale.h>
using namespace std;

int main()
{
	setlocale(LC_ALL, "Russian");

	int a, b;

	// постфиксный: сначала берется старое значение
	a = 5;
	b = a++;
	cout << "b = a++  ->  b = " << b << ", a = " << a << endl;

	// префиксный: сначала увеличение
	a = 5;
	b = ++a;
	cout << "b = ++a  ->  b = " << b << ", a = " << a << endl;

	// в for разницы нет, шаг делается отдельно
	cout << "for с i++: ";
	for (int i = 0; i < 5; i++)
		cout << i << " ";
	cout << endl;

	cout << "for с ++i: ";
	for (int i = 0; i < 5; ++i)
		cout << i << " ";
	cout << endl;

	// в условии while разница есть
	int i = 0;
	cout << "while (i++ < 5): ";
	while (i++ < 5)
		cout << i << " ";
	cout << endl;

	i = 0;
	cout << "while (++i < 5): ";
	while (++i < 5)
		cout << i << " ";
	cout << endl;

	return 0;
}
