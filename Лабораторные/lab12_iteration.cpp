#include <iostream>
#include <clocale>
#include <cmath>
using namespace std;

double f(double x)
{
	return 1 / (3 + sin(3.6 * x));//функция вида x = f(x)
}

int main()
{
	setlocale(LC_ALL, "RU");
	double x = 0.0;//начальное приближение
	double y = f(x);//первое новое приближение
	double e = 0.0001;//заданная точность
	int n = 0;//счетчик шагов
	while (fabs(y - x) > e)//пока разница между новым и старым приближением больше точности
	{
		n++;
		cout << "шаг " << n << ": х= " << y << ", |у-х|= " << fabs(y - x) << endl;
		x = y;//старое приближение заменяем на новое
		y = f(x);//считаем следующее приближение
	}
	cout << "Корень: x = " << y << endl;
	cout << "Число итераций: " << n;
	return 0;
}