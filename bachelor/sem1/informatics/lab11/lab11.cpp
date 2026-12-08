#include <iostream>
#include <cstdio>
#include <cstring>
#include <locale.h>
using namespace std;

const int MAXLEN = 100;

struct point
{
	char *key;
	point *prev;
	point *next;
};

// новый элемент с копией строки s
point *newPoint(const char *s)
{
	point *p = new point;
	p->key = new char[strlen(s) + 1];
	strcpy(p->key, s);
	p->prev = NULL;
	p->next = NULL;
	return p;
}

// добавление в конец списка
void addEnd(point *&first, point *&last, const char *s)
{
	point *p = newPoint(s);
	if (first == NULL)
		first = p;
	else
	{
		last->next = p;
		p->prev = last;
	}
	last = p;
}

// создание списка из n строк
point *makeList(int n)
{
	point *first = NULL, *last = NULL;
	char buf[MAXLEN];
	for (int i = 0; i < n; i++)
	{
		cout << "  элемент " << i + 1 << ": ";
		cin.getline(buf, MAXLEN);
		addEnd(first, last, buf);
	}
	return first;
}

void printList(point *first)
{
	if (first == NULL)
	{
		cout << "Список пустой" << endl;
		return;
	}
	point *p = first;
	int i = 1;
	while (p != NULL)
	{
		cout << i << ") " << p->key << endl;
		p = p->next;
		i++;
	}
}

// удаление элемента с заданным ключом
point *deleteKey(point *first, const char *key)
{
	point *p = first;
	while (p != NULL && strcmp(p->key, key) != 0)
		p = p->next;
	if (p == NULL)
	{
		cout << "Элемента с таким ключом нет" << endl;
		return first;
	}
	if (p->prev != NULL)
		p->prev->next = p->next;
	else
		first = p->next;
	if (p->next != NULL)
		p->next->prev = p->prev;
	delete[] p->key;
	delete p;
	return first;
}

// добавление k элементов перед элементом с номером nom
point *addBefore(point *first, int nom, int k)
{
	point *q = first;
	for (int i = 1; i < nom && q != NULL; i++)
		q = q->next;
	if (nom < 1 || q == NULL)
	{
		cout << "Элемента с таким номером нет" << endl;
		return first;
	}
	char buf[MAXLEN];
	for (int i = 0; i < k; i++)
	{
		cout << "  новый элемент " << i + 1 << ": ";
		cin.getline(buf, MAXLEN);
		point *p = newPoint(buf);
		p->next = q;
		p->prev = q->prev;
		if (q->prev != NULL)
			q->prev->next = p;
		else
			first = p;
		q->prev = p;
	}
	return first;
}

void writeFile(point *first, const char *name)
{
	FILE *f = fopen(name, "w");
	if (f == NULL)
	{
		cout << "Ошибка открытия файла" << endl;
		return;
	}
	point *p = first;
	while (p != NULL)
	{
		fputs(p->key, f);
		fputs("\n", f);
		p = p->next;
	}
	fclose(f);
}

// уничтожение списка
point *deleteList(point *first)
{
	while (first != NULL)
	{
		point *p = first;
		first = first->next;
		delete[] p->key;
		delete p;
	}
	return NULL;
}

// восстановление списка из файла
point *readFile(const char *name)
{
	FILE *f = fopen(name, "r");
	if (f == NULL)
	{
		cout << "Ошибка открытия файла" << endl;
		return NULL;
	}
	point *first = NULL, *last = NULL;
	char buf[MAXLEN];
	while (fgets(buf, MAXLEN, f) != NULL)
	{
		int len = strlen(buf);
		if (len > 0 && buf[len - 1] == '\n')
			buf[len - 1] = '\0';
		addEnd(first, last, buf);
	}
	fclose(f);
	return first;
}

int main()
{
	setlocale(LC_ALL, "Russian");

	// вариант 25
	int n;
	cout << "Введите количество элементов: ";
	cin >> n;
	cin.ignore();
	point *first = makeList(n);
	cout << "Исходный список:" << endl;
	printList(first);

	char key[MAXLEN];
	cout << "Введите ключ удаляемого элемента: ";
	cin.getline(key, MAXLEN);
	first = deleteKey(first, key);
	cout << "Список после удаления:" << endl;
	printList(first);

	int nom, k;
	cout << "Перед элементом с каким номером добавить: ";
	cin >> nom;
	cout << "Сколько элементов добавить: ";
	cin >> k;
	cin.ignore();
	first = addBefore(first, nom, k);
	cout << "Список после добавления:" << endl;
	printList(first);

	writeFile(first, "list.txt");
	cout << "Список записан в файл list.txt" << endl;

	first = deleteList(first);
	cout << "Список уничтожен:" << endl;
	printList(first);

	first = readFile("list.txt");
	cout << "Список восстановлен из файла:" << endl;
	printList(first);

	first = deleteList(first);
	return 0;
}
