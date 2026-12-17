#include <cmath>
#include <windows.h>
#include <iostream>
using namespace std;
const int N = 10;// Размерность массива задана именованной константой
int main() {
	SetConsoleCP(CP_UTF8);
	SetConsoleOutputCP(CP_UTF8);
	double a[N], b[N];
	cout << "Введите " << N << " элементов массива: ";
	for (int i = 0; i < N; i++)
		if (!(cin >> a[i])) { cout << "Ошибка ввода" << endl; return 1; }// Ввод элементов массива с клавиатуры
	cout << "Исходный массив: ";
	for (int i = 0; i < N; i++)
		cout << a[i] << " ";
	cout << endl;
	// 1) Количество положительных элементов
	int count = 0;
	for (int i = 0; i < N; i++)
		if (a[i] > 0) count++;
	cout << "Количество положительных элементов: " << count << endl;
	// 2) Сумма элементов после последнего нулевого элемента
	int last = -1;// Номер последнего нулевого элемента
	for (int i = 0; i < N; i++)
		if (a[i] == 0) last = i;
	if (last == -1) cout << "В массиве нет нулевых элементов" << endl;
	else {
		double sum = 0;
		for (int i = last + 1; i < N; i++)
			sum += a[i];
		cout << "Сумма элементов после последнего нулевого: " << sum << endl;
	}
	// Преобразование: сначала элементы, целая часть которых не превышает 1, затем все остальные
	int k = 0;
	for (int i = 0; i < N; i++)
		if (trunc(a[i]) <= 1) b[k++] = a[i];
	for (int i = 0; i < N; i++)
		if (trunc(a[i]) > 1) b[k++] = a[i];
	cout << "Преобразованный массив: ";
	for (int i = 0; i < N; i++)
		cout << b[i] << " ";
	cout << endl;
	return 0;
}
