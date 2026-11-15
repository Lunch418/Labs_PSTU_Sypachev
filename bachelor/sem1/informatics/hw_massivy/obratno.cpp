#include <iostream>
#include <locale.h>
using namespace std;

int main()
{
	setlocale(LC_ALL, "Russian");

	char s[5];
	cout << "Введите 5 символов: ";
	for (int i = 0; i < 5; i++)
		cin >> s[i];

	cout << "В обратном порядке: ";
	for (int i = 4; i >= 0; i--)
		cout << s[i] << " ";
	cout << endl;

	return 0;
}
