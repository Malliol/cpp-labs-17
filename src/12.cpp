#include <windows.h>
#include <iostream>
#include <cmath>
using namespace std;
int main() {
	SetConsoleCP(CP_UTF8);
	SetConsoleOutputCP(CP_UTF8);
	double x, y, Z;
	cout << "Введите y: ";
	if (!(cin >> y)) { cout << "Ошибка ввода" << endl; return 1; }// Ввод y с клавиатуры
	cout << "----------------------------" << endl;
	cout << "x\t\tZ(x, y)" << endl;
	cout << "----------------------------" << endl;
	// Номер шага i меняется от 0 до 10, x = 0,5 + 0,05 * i (так погрешность double не накапливается)
	for (int i = 0; i <= 10; i++) {
		x = 0.5 + 0.05 * i;
		bool ok = true;// Признак того, что значение функции определено
		if (x + y < -2) {// Первая ветка
			double s = sin(pow(x, 4 * y));// sin(x^(4y))
			double q = (y == 0.8) ? -1 : y - x / (y - 0.8);// Выражение под корнем
			if (s < 0 || q <= 0) ok = false;// Область определения pow и lg(sqrt(q))
			else Z = pow(s, 0.4) + log10(sqrt(q));
		}
		else if (x + y <= 0) {// Вторая ветка: -2 <= x + y <= 0
			Z = 2.3;
		}
		else {// Третья ветка: x + y > 0
			Z = (cbrt(x) - cbrt(y)) / x - y;
		}
		if (ok) cout << x << "\t\t" << Z << endl;
		else cout << x << "\t\tне определено" << endl;
	}
	return 0;
}
