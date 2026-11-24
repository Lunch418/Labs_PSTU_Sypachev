#include <iostream>
#include <cstdio>
#include <cstring>
#include <locale.h>
using namespace std;

const int MAXLINE = 255;

// ввод строк в файл
void makeFile(const char *name, int n)
{
	FILE *f = fopen(name, "w");
	if (f == NULL)
	{
		cout << "Ошибка открытия файла" << endl;
		return;
	}
	char buf[MAXLINE];
	for (int i = 0; i < n; i++)
	{
		cin.getline(buf, MAXLINE);
		fputs(buf, f);
		fputs("\n", f);
	}
	fclose(f);
}

void printFile(const char *name)
{
	FILE *f = fopen(name, "r");
	if (f == NULL)
	{
		cout << "Ошибка открытия файла" << endl;
		return;
	}
	char buf[MAXLINE];
	while (fgets(buf, MAXLINE, f) != NULL)
		cout << buf;
	fclose(f);
}

// есть ли в строке одинаковые слова
bool hasSameWords(char *line)
{
	char tmp[MAXLINE];
	strcpy(tmp, line);
	char words[50][50];
	int k = 0;
	char *w = strtok(tmp, " \n");
	while (w != NULL)
	{
		strcpy(words[k], w);
		k++;
		w = strtok(NULL, " \n");
	}
	for (int i = 0; i < k; i++)
		for (int j = i + 1; j < k; j++)
			if (strcmp(words[i], words[j]) == 0)
				return true;
	return false;
}

// копирование строк в F2
void copyLines(const char *from, const char *to)
{
	FILE *in = fopen(from, "r");
	FILE *out = fopen(to, "w");
	if (in == NULL || out == NULL)
	{
		cout << "Ошибка открытия файла" << endl;
		return;
	}
	char buf[MAXLINE];
	while (fgets(buf, MAXLINE, in) != NULL)
		if (hasSameWords(buf))
			fputs(buf, out);
	fclose(in);
	fclose(out);
}

int digitCount(char *word)
{
	int k = 0;
	for (int i = 0; word[i] != '\0'; i++)
		if (word[i] >= '0' && word[i] <= '9')
			k++;
	return k;
}

// номер слова, в котором больше всего цифр
int findWord(const char *name, char *best)
{
	FILE *f = fopen(name, "r");
	if (f == NULL)
	{
		cout << "Ошибка открытия файла" << endl;
		return 0;
	}
	char buf[MAXLINE];
	int num = 0, bestNum = 0, bestCount = -1;
	while (fgets(buf, MAXLINE, f) != NULL)
	{
		char *w = strtok(buf, " \n");
		while (w != NULL)
		{
			num++;
			int c = digitCount(w);
			if (c > bestCount)
			{
				bestCount = c;
				bestNum = num;
				strcpy(best, w);
			}
			w = strtok(NULL, " \n");
		}
	}
	fclose(f);
	return bestNum;
}

int main()
{
	setlocale(LC_ALL, "Russian");

	// вариант 25
	int n;
	cout << "Сколько строк записать в F1 (не менее 10): ";
	cin >> n;
	while (n < 10)
	{
		cout << "Нужно не меньше 10 строк, введите еще раз: ";
		cin >> n;
	}
	cin.ignore();
	cout << "Введите строки:" << endl;
	makeFile("F1.txt", n);

	cout << endl << "Файл F1:" << endl;
	printFile("F1.txt");

	copyLines("F1.txt", "F2.txt");
	cout << endl << "Файл F2:" << endl;
	printFile("F2.txt");

	char best[MAXLINE];
	int num = findWord("F2.txt", best);
	if (num == 0)
		cout << endl << "Файл F2 пустой" << endl;
	else
		cout << endl << "Больше всего цифр в слове номер " << num << ": " << best << endl;

	return 0;
}
