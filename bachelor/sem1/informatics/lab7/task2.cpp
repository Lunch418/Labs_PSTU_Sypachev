#include <iostream>
#include <cmath>
#include <cstdarg>
#include <locale.h>
using namespace std;

// длина отрезка
#define LEN(x1, y1, x2, y2) sqrt(((x2) - (x1)) * ((x2) - (x1)) + ((y2) - (y1)) * ((y2) - (y1)))

// площадь по формуле Герона
double square(double x1, double y1, double x2, double y2, double x3, double y3)
{
	double a = LEN(x1, y1, x2, y2);
	double b = LEN(x2, y2, x3, y3);
	double c = LEN(x1, y1, x3, y3);
	double p = (a + b + c) / 2;
	double s = p * (p - a) * (p - b) * (p - c);
	if (s < 0)
		s = 0;
	return sqrt(s);
}

// n - число вершин, потом координаты x1, y1, x2, y2 ...
double square1(int n, ...)
{
	double x[20], y[20];
	va_list args;
	va_start(args, n);
	for (int i = 0; i < n; i++)
	{
		x[i] = va_arg(args, double);
		y[i] = va_arg(args, double);
	}
	va_end(args);

	int p = 0, q = 2;
	double dmax = -1;
	for (int i = 0; i < n; i++)
		for (int j = i + 2; j < n; j++)
		{
			if (i == 0 && j == n - 1) // это сторона
				continue;
			double d = LEN(x[i], y[i], x[j], y[j]);
			if (d > dmax)
			{
				dmax = d;
				p = i;
				q = j;
			}
		}

	double smax = 0;
	for (int k = 0; k < n; k++)
	{
		if (k == p || k == q)
			continue;
		double s = square(x[p], y[p], x[q], y[q], x[k], y[k]);
		if (s > smax)
			smax = s;
	}
	cout << "  наибольшая диагональ: вершины " << p + 1 << " и " << q + 1
		<< ", длина " << dmax << endl;
	return smax;
}

int main()
{
	setlocale(LC_ALL, "Russian");

	// вариант 25
	double s;

	cout << "Четырехугольник (0;0) (4;0) (4;3) (0;3):" << endl;
	s = square1(4, 0.0, 0.0, 4.0, 0.0, 4.0, 3.0, 0.0, 3.0);
	cout << "  площадь треугольника: " << s << endl;

	cout << "Пятиугольник (0;0) (6;0) (7;4) (3;7) (-1;4):" << endl;
	s = square1(5, 0.0, 0.0, 6.0, 0.0, 7.0, 4.0, 3.0, 7.0, -1.0, 4.0);
	cout << "  площадь треугольника: " << s << endl;

	cout << "Шестиугольник (2;0) (6;0) (8;3) (6;6) (2;6) (0;3):" << endl;
	s = square1(6, 2.0, 0.0, 6.0, 0.0, 8.0, 3.0, 6.0, 6.0, 2.0, 6.0, 0.0, 3.0);
	cout << "  площадь треугольника: " << s << endl;

	return 0;
}
