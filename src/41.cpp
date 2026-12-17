#include <new>
#include <climits>
#include <windows.h>
#include <iostream>
using namespace std;
// Вывод динамического массива на экран
void Print(const char* title, int* a, int n) {
	cout << title;
	if (n == 0) cout << "массив пуст";
	for (int i = 0; i < n; i++)
		cout << a[i] << " ";
	cout << endl;
}
int main() {
	SetConsoleCP(CP_UTF8);
	SetConsoleOutputCP(CP_UTF8);
	int n;
	cout << "Введите размер массива: ";
	if (!(cin >> n)) { cout << "Ошибка ввода" << endl; return 1; }
	if (n <= 0 || n == INT_MAX) {
		cout << "Размер массива должен быть положительным и меньше INT_MAX" << endl;
		return 0;
	}
	int* a = new (nothrow) int[n];// Выделение динамической памяти под массив
	if (!a) { cout << "Недостаточно памяти"; return 1; }
	cout << "Введите " << n << " элементов массива: ";
	for (int i = 0; i < n; i++)
		if (!(cin >> a[i])) { delete[] a; cout << "Ошибка ввода"; return 1; }
	Print("Исходный массив: ", a, n);
	// Удаление элемента с заданным ключом (первого из совпавших)
	int key;
	cout << "Введите ключ удаляемого элемента: ";
	if (!(cin >> key)) { delete[] a; cout << "Ошибка ввода"; return 1; }
	int pos = -1;// Номер найденного элемента
	for (int i = 0; i < n && pos == -1; i++)
		if (a[i] == key) pos = i;
	if (pos == -1) cout << "Элемента с таким ключом нет, удаление не выполнено" << endl;
	else {
		int* b = new (nothrow) int[n - 1];// Новый массив на один элемент короче
		if (!b) { delete[] a; cout << "Недостаточно памяти"; return 1; }
		for (int i = 0; i < pos; i++)
			b[i] = a[i];
		for (int i = pos + 1; i < n; i++)
			b[i - 1] = a[i];
		delete[] a;// Освобождение памяти прежнего массива
		a = b;
		n--;
		cout << "Элемент удалён" << endl;
	}
	Print("Массив после удаления: ", a, n);
	// Добавление элемента с заданным ключом в конец массива
	cout << "Введите ключ добавляемого элемента: ";
	if (!(cin >> key)) { delete[] a; cout << "Ошибка ввода"; return 1; }
	int* c = new (nothrow) int[n + 1];// Новый массив на один элемент длиннее
	if (!c) { delete[] a; cout << "Недостаточно памяти"; return 1; }
	for (int i = 0; i < n; i++)
		c[i] = a[i];
	c[n] = key;
	delete[] a;
	a = c;
	n++;
	Print("Массив после добавления: ", a, n);
	delete[] a;// Освобождение памяти перед завершением программы
	return 0;
}
