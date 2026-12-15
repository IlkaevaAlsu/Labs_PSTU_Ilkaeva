#include <iostream>
#include <clocale>
#include <cmath>
using namespace std;

double F(double x)//функция для нахождения f(x)
{
	return x - (1.0 / (3.0 + sin(3.6 * x)));
}

double F1(double x)//находим первую производную
{
	return 1.0 +(3.6 * cos(3.6 * x) / pow(3.0 +sin(3.6 * x), 2.0));
}

double F2(double x)//находим вторую производную
{
	return -(pow(3.6, 2) * sin(3.6 * x) * (3 + sin(3.6 * x)) + 2 * pow(cos(3.6 * x), 2)) / pow((3 + sin(3.6 * x)), 3);
}

int main()
{
	setlocale(LC_ALL, "RU");
	double a = 0.0;
	double b = 0.85;
	double e = 0.001;
	double x0 = a;//начальное приближение

	if (F(a) * F2(a) > 0) x0 = a;//если F(a)*F''(a) > 0 — берём a, иначе b
	else  x0 = b;
	cout << "Начальное прииближение: x0= " << x0 << endl;

	int n = 0;
	while (true)//выход при break
	{
		double y = x0 - F(x0)/ F1(x0);//шаг метода ньютона
		n++;
		double d = fabs(y - x0);//модуль шага - насколько сдвинулись
		cout << n << ": x = " << y << ", d = " << d << endl;
		if (d <= e)//Условие остановки: шаг стал меньше точности
		{
			x0=y;
			break;
		}
		x0 = y;
	}
	
	cout << "Корень: " << x0<< endl;
	return 0;
}