#include <iostream>
using namespace std;

// Стек: работаем только с вершиной (push и pop).
// Начало стека - вершина, конец - дно, индексы с 0 от вершины.
// Чтобы добраться до элемента внутри стека, верхние элементы
// перекладываем во вспомогательный стек, а потом возвращаем.

// однонаправленный: next указывает вниз
struct Node1
{
	int data;
	Node1 *next;
};

// двунаправленный: next вниз, prev вверх
struct Node2
{
	int data;
	Node2 *prev;
	Node2 *next;
};

// ===== однонаправленный стек =====

void push1(Node1 *&top, int x)
{
	Node1 *p = new Node1;
	p->data = x;
	p->next = top;
	top = p;
}

int pop1(Node1 *&top)
{
	Node1 *t = top;
	int x = t->data;
	top = top->next;
	delete t;
	return x;
}

void print1(Node1 *top)
{
	if (top == NULL)
	{
		cout << "стек пустой" << endl;
		return;
	}
	for (Node1 *p = top; p != NULL; p = p->next)
		cout << p->data << " ";
	cout << endl;
}

// вернуть всё из временного стека обратно
void back1(Node1 *&top, Node1 *&tmp)
{
	while (tmp != NULL)
		push1(top, pop1(tmp));
}

void addLast1(Node1 *&top, int x)
{
	Node1 *tmp = NULL;
	while (top != NULL)
		push1(tmp, pop1(top));
	push1(top, x);
	back1(top, tmp);
}

void addIndex1(Node1 *&top, int ind, int x)
{
	Node1 *tmp = NULL;
	for (int i = 0; i < ind && top != NULL; i++)
		push1(tmp, pop1(top));
	push1(top, x);
	back1(top, tmp);
}

// перед key - значит выше него
void addBefore1(Node1 *&top, int key, int x)
{
	Node1 *tmp = NULL;
	while (top != NULL && top->data != key)
		push1(tmp, pop1(top));
	if (top == NULL)
		cout << "элемента " << key << " нет" << endl;
	else
		push1(top, x);
	back1(top, tmp);
}

// после key - значит ниже него
void addAfter1(Node1 *&top, int key, int x)
{
	Node1 *tmp = NULL;
	while (top != NULL && top->data != key)
		push1(tmp, pop1(top));
	if (top == NULL)
		cout << "элемента " << key << " нет" << endl;
	else
	{
		push1(tmp, pop1(top));
		push1(top, x);
	}
	back1(top, tmp);
}

void delK1(Node1 *&top, int ind, int k)
{
	Node1 *tmp = NULL;
	for (int i = 0; i < ind && top != NULL; i++)
		push1(tmp, pop1(top));
	for (int i = 0; i < k && top != NULL; i++)
		pop1(top);
	back1(top, tmp);
}

void addK1(Node1 *&top, int ind, int k, int *a)
{
	Node1 *tmp = NULL;
	for (int i = 0; i < ind && top != NULL; i++)
		push1(tmp, pop1(top));
	for (int i = k - 1; i >= 0; i--)
		push1(top, a[i]);
	back1(top, tmp);
}

// сортировка вставками с помощью второго стека
void sort1(Node1 *&top)
{
	Node1 *tmp = NULL;
	while (top != NULL)
	{
		int x = pop1(top);
		while (tmp != NULL && tmp->data > x)
			push1(top, pop1(tmp));
		push1(tmp, x);
	}
	back1(top, tmp);
}

void delStack1(Node1 *&top)
{
	while (top != NULL)
		pop1(top);
}

// ===== двунаправленный стек =====

void push2(Node2 *&top, int x)
{
	Node2 *p = new Node2;
	p->data = x;
	p->prev = NULL;
	p->next = top;
	if (top != NULL)
		top->prev = p;
	top = p;
}

int pop2(Node2 *&top)
{
	Node2 *t = top;
	int x = t->data;
	top = top->next;
	if (top != NULL)
		top->prev = NULL;
	delete t;
	return x;
}

void print2(Node2 *top)
{
	if (top == NULL)
	{
		cout << "стек пустой" << endl;
		return;
	}
	for (Node2 *p = top; p != NULL; p = p->next)
		cout << p->data << " ";
	cout << endl;
}

// вывод от дна к вершине по prev
void printBack2(Node2 *top)
{
	if (top == NULL)
		return;
	Node2 *p = top;
	while (p->next != NULL)
		p = p->next;
	cout << "от дна: ";
	for (; p != NULL; p = p->prev)
		cout << p->data << " ";
	cout << endl;
}

void back2(Node2 *&top, Node2 *&tmp)
{
	while (tmp != NULL)
		push2(top, pop2(tmp));
}

void addLast2(Node2 *&top, int x)
{
	Node2 *tmp = NULL;
	while (top != NULL)
		push2(tmp, pop2(top));
	push2(top, x);
	back2(top, tmp);
}

void addIndex2(Node2 *&top, int ind, int x)
{
	Node2 *tmp = NULL;
	for (int i = 0; i < ind && top != NULL; i++)
		push2(tmp, pop2(top));
	push2(top, x);
	back2(top, tmp);
}

void addBefore2(Node2 *&top, int key, int x)
{
	Node2 *tmp = NULL;
	while (top != NULL && top->data != key)
		push2(tmp, pop2(top));
	if (top == NULL)
		cout << "элемента " << key << " нет" << endl;
	else
		push2(top, x);
	back2(top, tmp);
}

void addAfter2(Node2 *&top, int key, int x)
{
	Node2 *tmp = NULL;
	while (top != NULL && top->data != key)
		push2(tmp, pop2(top));
	if (top == NULL)
		cout << "элемента " << key << " нет" << endl;
	else
	{
		push2(tmp, pop2(top));
		push2(top, x);
	}
	back2(top, tmp);
}

void delK2(Node2 *&top, int ind, int k)
{
	Node2 *tmp = NULL;
	for (int i = 0; i < ind && top != NULL; i++)
		push2(tmp, pop2(top));
	for (int i = 0; i < k && top != NULL; i++)
		pop2(top);
	back2(top, tmp);
}

void addK2(Node2 *&top, int ind, int k, int *a)
{
	Node2 *tmp = NULL;
	for (int i = 0; i < ind && top != NULL; i++)
		push2(tmp, pop2(top));
	for (int i = k - 1; i >= 0; i--)
		push2(top, a[i]);
	back2(top, tmp);
}

void sort2(Node2 *&top)
{
	Node2 *tmp = NULL;
	while (top != NULL)
	{
		int x = pop2(top);
		while (tmp != NULL && tmp->data > x)
			push2(top, pop2(tmp));
		push2(tmp, x);
	}
	back2(top, tmp);
}

void delStack2(Node2 *&top)
{
	while (top != NULL)
		pop2(top);
}

int main()
{
	int n;
	cout << "Количество элементов: ";
	cin >> n;
	int *a = new int[n];
	cout << "Элементы: ";
	for (int i = 0; i < n; i++)
		cin >> a[i];

	int x, ind, key, k;
	cout << "Новый элемент: ";
	cin >> x;
	cout << "Индекс для вставки: ";
	cin >> ind;
	cout << "Заданный элемент: ";
	cin >> key;
	cout << "k: ";
	cin >> k;
	int *b = new int[k];
	cout << "k элементов для добавления: ";
	for (int i = 0; i < k; i++)
		cin >> b[i];

	// элементы кладем с конца, чтобы первый оказался на вершине
	cout << endl << "--- Однонаправленный стек (с вершины) ---" << endl;
	Node1 *s1 = NULL;
	for (int i = n - 1; i >= 0; i--)
		push1(s1, a[i]);
	cout << "создан: ";
	print1(s1);
	push1(s1, x);
	cout << "добавили " << x << " в начало: ";
	print1(s1);
	addLast1(s1, x);
	cout << "добавили " << x << " в конец: ";
	print1(s1);
	addIndex1(s1, ind, x);
	cout << "добавили " << x << " по индексу " << ind << ": ";
	print1(s1);
	addBefore1(s1, key, x);
	cout << "добавили " << x << " перед " << key << ": ";
	print1(s1);
	addAfter1(s1, key, x);
	cout << "добавили " << x << " после " << key << ": ";
	print1(s1);
	delK1(s1, ind, k);
	cout << "удалили " << k << " эл. с индекса " << ind << ": ";
	print1(s1);
	addK1(s1, ind, k, b);
	cout << "добавили " << k << " эл. с индекса " << ind << ": ";
	print1(s1);
	sort1(s1);
	cout << "после сортировки: ";
	print1(s1);
	delStack1(s1);
	cout << "после удаления: ";
	print1(s1);

	cout << endl << "--- Двунаправленный стек (с вершины) ---" << endl;
	Node2 *s2 = NULL;
	for (int i = n - 1; i >= 0; i--)
		push2(s2, a[i]);
	cout << "создан: ";
	print2(s2);
	push2(s2, x);
	cout << "добавили " << x << " в начало: ";
	print2(s2);
	addLast2(s2, x);
	cout << "добавили " << x << " в конец: ";
	print2(s2);
	addIndex2(s2, ind, x);
	cout << "добавили " << x << " по индексу " << ind << ": ";
	print2(s2);
	addBefore2(s2, key, x);
	cout << "добавили " << x << " перед " << key << ": ";
	print2(s2);
	addAfter2(s2, key, x);
	cout << "добавили " << x << " после " << key << ": ";
	print2(s2);
	delK2(s2, ind, k);
	cout << "удалили " << k << " эл. с индекса " << ind << ": ";
	print2(s2);
	addK2(s2, ind, k, b);
	cout << "добавили " << k << " эл. с индекса " << ind << ": ";
	print2(s2);
	sort2(s2);
	cout << "после сортировки: ";
	print2(s2);
	printBack2(s2);
	delStack2(s2);
	cout << "после удаления: ";
	print2(s2);

	delete[] a;
	delete[] b;
	return 0;
}
