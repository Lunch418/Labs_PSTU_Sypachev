#include <iostream>
#include <cstring>
#include <cmath>
#include <locale.h>
using namespace std;

int main()
{
	setlocale(LC_ALL, "Russian");

	// вариант 25 (Подбельский, Фомин, стр. 518, вариант 27)
	// буквы выводим по синусоиде: каждая буква на своей строке
	char s[256];
	cout << "Введите предложение: ";
	cin.getline(s, 256);

	int len = strlen(s);
	if (len == 0 || s[len - 1] != '.')
	{
		cout << "Предложение должно заканчиваться точкой" << endl;
		return 0;
	}

	int k = 0; // номер буквы
	for (int i = 0; i < len; i++)
	{
		int sp = 20 + (int)(15 * sin(k * 0.5)); // отступ от края
		for (int j = 0; j < sp; j++)
			cout << " ";
		if (s[i] < 0) // русская буква занимает 2 байта
		{
			cout << s[i] << s[i + 1];
			i++;
		}
		else
			cout << s[i];
		cout << endl;
		k++;
	}

	return 0;
}
