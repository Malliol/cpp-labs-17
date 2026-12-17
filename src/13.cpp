#include <climits>
#include <windows.h>
#include <iostream>
#include <cmath>
using namespace std;
int main() {
	SetConsoleCP(CP_UTF8);
	SetConsoleOutputCP(CP_UTF8);
	double a, b, c, xN, xK, dx;
	// 1. Ввод исходных данных
	cout << "Введите a: ";
	if (!(cin >> a)) { cout << "Ошибка ввода" << endl; return 1; }
	cout << "Введите b: ";
	if (!(cin >> b)) { cout << "Ошибка ввода" << endl; return 1; }
	cout << "Введите c: ";
	if (!(cin >> c)) { cout << "Ошибка ввода" << endl; return 1; }
	cout << "Введите Xнач: ";
	if (!(cin >> xN)) { cout << "Ошибка ввода" << endl; return 1; }
	cout << "Введите Xкон: ";
	if (!(cin >> xK)) { cout << "Ошибка ввода" << endl; return 1; }
	cout << "Введите шаг dX: ";
	if (!(cin >> dx)) { cout << "Ошибка ввода" << endl; return 1; }
	if (dx <= 0 || xN > xK || xN + dx == xN) {// Защита от бесконечного цикла
		cout << "Ошибка: проверьте границы и шаг" << endl;
		return 0;
	}
	// 2. Целые части a, b, c
	if (a < INT_MIN || a > INT_MAX || b < INT_MIN || b > INT_MAX ||
		c < INT_MIN || c > INT_MAX) { cout << "Ошибка ввода" << endl; return 1; }
	int Ac = (int)a;
	int Bc = (int)b;
	int Cc = (int)c;
	// 3. Если (Ac ИЛИ Bc) И (Ac ИЛИ Cc) != 0, результат вещественный, иначе целый
	bool flagReal = ((Ac | Bc) & (Ac | Cc)) != 0;
	cout << "----------------------------" << endl;
	cout << "X\t\tF(x)" << endl;
	cout << "----------------------------" << endl;
	// Номер шага исключает накопление погрешности
	for (long long i = 0; ; ++i) {
		double x = xN + i * dx;
		if (x > xK + dx * 1e-10) break;
		if (i > 0 && x == xN + (i - 1) * dx) break;
		double F = 0;
		bool error = false;// Признак деления на ноль
		if (x + 10 < 0 && b != 0) {
			F = a * x * x - c * x + b;
		}
		else if (x + 10 > 0 && b == 0) {
			if (abs(x - c) <= 1e-14 * (abs(x) + abs(c))) error = true;// Деление на ноль: x - c = 0
			else F = (x - a) / (x - c);
		}
		else {
			if (a == c) error = true;// Деление на ноль: a - c = 0
			else F = -x / (a - c);
		}
		if (error) cout << x << "\t\tделение на ноль" << endl;
		else if (!isfinite(F) || (!flagReal && (F < INT_MIN || F > INT_MAX)))
			cout << x << "\t\tпереполнение" << endl;
		else if (flagReal) cout << x << "\t\t" << F << endl;// Вещественный вывод
		else cout << x << "\t\t" << (int)F << endl;// Целый вывод
	}
	return 0;
}
