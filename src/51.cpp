#include <windows.h>
#include <iostream>
#include <cstdlib>
using namespace std;
const int LQ = 30;// Размер массива Q
const int LS = 15;// Размер массива S
// Заполнение массива случайными целыми числами от lo до hi
void FillArray(double arr[], int n, int lo, int hi) {
	for (int i = 0; i < n; i++)
		arr[i] = lo + rand() % (hi - lo + 1);
}
// Вывод массива с названием, по 15 элементов в строке
void PrintArray(const char* title, double arr[], int n) {
	cout << title << endl;
	for (int i = 0; i < n; i++) {
		cout << arr[i] << " ";
		if ((i + 1) % 15 == 0) cout << endl;
	}
	if (n % 15 != 0) cout << endl;
}
// Замена всех элементов со значением d на значение r; возвращает число выполненных замен
int Replace(double arr[], int n, double d, double r) {
	int count = 0;
	for (int i = 0; i < n; i++)
		if (arr[i] == d) {
			arr[i] = r;
			count++;
		}
	return count;
}
int main() {
	SetConsoleCP(CP_UTF8);
	SetConsoleOutputCP(CP_UTF8);
	double Q[LQ], S[LS];
	int seed;
	cout << "Введите начальное значение датчика случайных чисел: ";
	if (!(cin >> seed)) { cout << "Ошибка ввода" << endl; return 1; }
	srand(seed);
	FillArray(Q, LQ, -2, 3);// Массив Q: целые числа от -2 до 3
	FillArray(S, LS, 6, 14);// Массив S: целые числа от 6 до 14
	PrintArray("Массив Q до замены:", Q, LQ);
	int c1 = Replace(Q, LQ, 0, -1);// Нулевые элементы заменяются на -1
	PrintArray("Массив Q после замены:", Q, LQ);
	cout << "Выполнено замен в массиве Q: " << c1 << endl;
	PrintArray("Массив S до замены:", S, LS);
	int c2 = Replace(S, LS, 10, 100);// Значения 10 заменяются на 100
	PrintArray("Массив S после замены:", S, LS);
	cout << "Выполнено замен в массиве S: " << c2 << endl;
	return 0;
}
