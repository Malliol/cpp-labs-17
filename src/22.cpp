#include <windows.h>
#include <iostream>
#include <iomanip>
using namespace std;
const int N = 4;// Размер квадратной матрицы задан именованной константой
int main() {
	SetConsoleCP(CP_UTF8);
	SetConsoleOutputCP(CP_UTF8);
	double a[N][N];
	cout << "Введите элементы матрицы " << N << "x" << N << ": ";
	for (int i = 0; i < N; i++)
		for (int j = 0; j < N; j++)
			if (!(cin >> a[i][j])) { cout << "Ошибка ввода" << endl; return 1; }// Ввод элементов матрицы построчно
	cout << "Исходная матрица:" << endl;
	for (int i = 0; i < N; i++) {
		for (int j = 0; j < N; j++)
			cout << setw(8) << a[i][j];
		cout << endl;
	}
	// Перестановка: на главную диагональ по убыванию ставим наибольшие элементы матрицы
	for (int k = 0; k < N; k++) {
		double mx = a[k][k];// Кандидат на максимум
		int mi = k, mj = k;
		for (int i = 0; i < N; i++)
			for (int j = 0; j < N; j++)
				if ((i != j || i >= k) && a[i][j] > mx) {// Уже занятые ячейки диагонали не рассматриваются
					mx = a[i][j];
					mi = i;
					mj = j;
				}
		double t = a[k][k];// Обмен местами элементов (k, k) и (mi, mj)
		a[k][k] = a[mi][mj];
		a[mi][mj] = t;
	}
	cout << "Преобразованная матрица:" << endl;
	for (int i = 0; i < N; i++) {
		for (int j = 0; j < N; j++)
			cout << setw(8) << a[i][j];
		cout << endl;
	}
	// Номер первой строки, не содержащей положительных элементов
	int row = -1;
	for (int i = 0; i < N && row == -1; i++) {
		bool positive = false;
		for (int j = 0; j < N; j++)
			if (a[i][j] > 0) positive = true;
		if (!positive) row = i;
	}
	if (row == -1) cout << "Строк без положительных элементов нет" << endl;
	else cout << "Номер первой строки без положительных элементов: " << row + 1 << endl;
	return 0;
}
