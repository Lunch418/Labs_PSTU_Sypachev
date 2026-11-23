#include <iostream>
#include <cstdio>
#include <cstring>
#include <locale.h>
using namespace std;

// вариант 25
struct Student
{
	char fio[60];
	char birth[11]; // дд.мм.гггг
	char address[80];
	double rating;
};

Student inputStudent()
{
	Student s;
	cout << "  ФИО: ";
	cin.getline(s.fio, 60);
	cout << "  дата рождения: ";
	cin.getline(s.birth, 11);
	cout << "  адрес: ";
	cin.getline(s.address, 80);
	cout << "  рейтинг: ";
	cin >> s.rating;
	cin.ignore();
	return s;
}

// запись n студентов в файл
void makeFile(int n)
{
	FILE *f = fopen("students.dat", "wb");
	if (f == NULL)
	{
		cout << "Ошибка открытия файла" << endl;
		return;
	}
	for (int i = 0; i < n; i++)
	{
		cout << "Студент " << i + 1 << ":" << endl;
		Student s = inputStudent();
		if (fwrite(&s, sizeof(Student), 1, f) != 1)
			cout << "Ошибка записи в файл" << endl;
	}
	fclose(f);
}

void printFile()
{
	FILE *f = fopen("students.dat", "rb");
	if (f == NULL)
	{
		cout << "Ошибка открытия файла" << endl;
		return;
	}
	Student s;
	int i = 1;
	while (fread(&s, sizeof(Student), 1, f) == 1)
	{
		cout << i << ". " << s.fio << ", " << s.birth << ", " << s.address
			<< ", рейтинг " << s.rating << endl;
		i++;
	}
	fclose(f);
}

// сколько раз встречается дата
int countDate(char *date)
{
	FILE *f = fopen("students.dat", "rb");
	if (f == NULL)
		return 0;
	Student s;
	int k = 0;
	while (fread(&s, sizeof(Student), 1, f) == 1)
		if (strcmp(s.birth, date) == 0)
			k++;
	fclose(f);
	return k;
}

// удаление студентов с одинаковыми датами рождения
void deleteSameDates()
{
	FILE *f = fopen("students.dat", "rb");
	FILE *t = fopen("temp.dat", "wb");
	if (f == NULL || t == NULL)
	{
		cout << "Ошибка открытия файла" << endl;
		return;
	}
	Student s;
	while (fread(&s, sizeof(Student), 1, f) == 1)
		if (countDate(s.birth) == 1)
			fwrite(&s, sizeof(Student), 1, t);
	fclose(f);
	fclose(t);
	remove("students.dat");
	rename("temp.dat", "students.dat");
}

// номер студента с заданной фамилией (-1 если нет)
int findSurname(char *surname)
{
	FILE *f = fopen("students.dat", "rb");
	if (f == NULL)
	{
		cout << "Ошибка открытия файла" << endl;
		return -1;
	}
	Student s;
	int i = 0;
	while (fread(&s, sizeof(Student), 1, f) == 1)
	{
		char fam[60];
		int j = 0;
		while (s.fio[j] != ' ' && s.fio[j] != '\0')
		{
			fam[j] = s.fio[j];
			j++;
		}
		fam[j] = '\0';
		if (strcmp(fam, surname) == 0)
		{
			fclose(f);
			return i;
		}
		i++;
	}
	fclose(f);
	return -1;
}

// добавление студента перед записью с номером pos
void addBefore(int pos, Student add)
{
	FILE *f = fopen("students.dat", "rb");
	FILE *t = fopen("temp.dat", "wb");
	if (f == NULL || t == NULL)
	{
		cout << "Ошибка открытия файла" << endl;
		return;
	}
	Student s;
	int i = 0;
	while (fread(&s, sizeof(Student), 1, f) == 1)
	{
		if (i == pos)
			fwrite(&add, sizeof(Student), 1, t);
		fwrite(&s, sizeof(Student), 1, t);
		i++;
	}
	fclose(f);
	fclose(t);
	remove("students.dat");
	rename("temp.dat", "students.dat");
}

int main()
{
	setlocale(LC_ALL, "Russian");

	int n;
	cout << "Сколько студентов записать в файл: ";
	cin >> n;
	cin.ignore();
	makeFile(n);

	cout << endl << "Содержимое файла:" << endl;
	printFile();

	deleteSameDates();
	cout << endl << "После удаления студентов с одинаковыми датами рождения:" << endl;
	printFile();

	char surname[30];
	cout << endl << "Перед каким студентом добавить запись (фамилия): ";
	cin.getline(surname, 30);
	int pos = findSurname(surname);
	if (pos == -1)
	{
		cout << "Студент с такой фамилией не найден" << endl;
		return 0;
	}
	cout << "Новый студент:" << endl;
	Student add = inputStudent();
	addBefore(pos, add);

	cout << endl << "После добавления:" << endl;
	printFile();

	return 0;
}
