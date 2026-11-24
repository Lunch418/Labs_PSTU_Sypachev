#include <iostream>
#include <locale.h>
using namespace std;

struct Kvartira
{
	int cena;
	int etazh;
	double ploshad;
	char ulica[50];
};

int main()
{
	setlocale(LC_ALL, "Russian");

	const int N = 3;
	Kvartira k[N];

	for (int i = 0; i < N; i++)
	{
		cout << "Квартира " << i + 1 << endl;
		cout << "Цена: ";
		cin >> k[i].cena;
		cout << "Этаж: ";
		cin >> k[i].etazh;
		cout << "Площадь: ";
		cin >> k[i].ploshad;
		cout << "Улица и дом: ";
		cin.ignore();
		cin.getline(k[i].ulica, 50);
	}

	int c;
	cout << "Введите цену для поиска: ";
	cin >> c;

	bool est = false;
	for (int i = 0; i < N; i++)
	{
		if (k[i].cena == c)
		{
			cout << "Цена: " << k[i].cena << ", этаж: " << k[i].etazh
			     << ", площадь: " << k[i].ploshad << ", адрес: " << k[i].ulica << endl;
			est = true;
		}
	}

	if (!est)
		cout << "Квартир с такой ценой нет" << endl;

	return 0;
}
