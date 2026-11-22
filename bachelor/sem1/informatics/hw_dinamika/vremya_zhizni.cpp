#include <iostream>
#include <locale.h>
using namespace std;

// память из new не пропадает после выхода из функции
int *sozdat(int x)
{
	int *p = new int;
	*p = x;
	return p;
}

int main()
{
	setlocale(LC_ALL, "Russian");

	// обычная переменная живет только внутри блока
	{
		int a = 5;
		cout << "Внутри блока a = " << a << endl;
	}
	cout << "После блока переменной a уже нет" << endl;

	int *p = sozdat(10);
	cout << "После выхода из функции *p = " << *p << endl;

	delete p;
	p = NULL;
	cout << "Память освобождена через delete" << endl;

	int n;
	cout << "Введите размер массива: ";
	cin >> n;
	int *arr = new int[n];
	for (int i = 0; i < n; i++)
		arr[i] = i * i;
	cout << "Массив в динамической памяти: ";
	for (int i = 0; i < n; i++)
		cout << arr[i] << " ";
	cout << endl;

	delete[] arr;
	arr = NULL;
	cout << "Массив удален через delete[]" << endl;

	return 0;
}
