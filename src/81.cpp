#include <iostream>
#include <string>
#include <iomanip>
#include <windows.h>
using namespace std;
const int N = 8;// Число записей в массиве SPISOK
const int NZ = 12;// Число знаков Зодиака
const string ZNAKI[NZ] = { "Овен", "Телец", "Близнецы", "Рак", "Лев", "Дева", "Весы", "Скорпион", "Стрелец", "Козерог", "Водолей", "Рыбы" };
// Структура, описывающая человека и его знак Зодиака
struct ZODIAC {
	string NAME;// Фамилия, имя
	string ZNAK;// Знак Зодиака
	int DAY[3];// Дата рождения: день, месяц, год
};
// Порядковый номер знака Зодиака (NZ, если знак неизвестен)
int ZnakIndex(const string& z) {
	for (int i = 0; i < NZ; i++)
		if (ZNAKI[i] == z) return i;
	return NZ;
}
// Вывод одной записи на экран
void PrintRecord(const ZODIAC& p) {
	cout << p.NAME << " - " << p.ZNAK << " - " << setfill('0') << setw(2) << p.DAY[0] << "." << setw(2) << p.DAY[1]
		<< "." << p.DAY[2] << setfill(' ') << endl;
}
int main() {
	SetConsoleOutputCP(CP_UTF8);// Консоль работает в кодировке UTF-8
	SetConsoleCP(CP_UTF8);
	ZODIAC SPISOK[N];
	for (int i = 0; i < N; i++) {// Ввод записей с клавиатуры
		cout << "Введите фамилию и имя (запись " << i + 1 << "): ";
		if (!getline(cin, SPISOK[i].NAME) ||
			SPISOK[i].NAME.find_first_not_of(" \t") == string::npos) { cout << "Ошибка ввода" << endl; return 1; }
		cout << "Введите знак Зодиака: ";
		if (!(cin >> SPISOK[i].ZNAK)) { cout << "Ошибка ввода" << endl; return 1; }
		while (ZnakIndex(SPISOK[i].ZNAK) == NZ) {// Проверка знака Зодиака
			cout << "Неизвестный знак Зодиака. Введите знак ещё раз: ";
			if (!(cin >> SPISOK[i].ZNAK)) { cout << "Ошибка ввода" << endl; return 1; }
		}
		cout << "Введите день, месяц и год рождения: ";
		if (!(cin >> SPISOK[i].DAY[0] >> SPISOK[i].DAY[1] >> SPISOK[i].DAY[2])) { cout << "Ошибка ввода" << endl; return 1; }
		int *d = SPISOK[i].DAY;
		int y = d[2], m = d[1];
		bool leap = y % 400 == 0 || (y % 4 == 0 && y % 100 != 0);
		int days[] = {0,31,28 + leap,31,30,31,30,31,31,30,31,30,31};
		if (y < 1 || m < 1 || m > 12 || d[0] < 1 || d[0] > days[m]) {
			cout << "Некорректная дата рождения" << endl;
			return 1;
		}
		cin.ignore(10000, '\n');// Пропуск остатка строки перед вводом следующей записи
	}
	// Упорядочение записей по знакам Зодиака сортировкой вставками (порядок равных знаков сохраняется)
	for (int i = 1; i < N; i++) {
		ZODIAC t = SPISOK[i];
		int j = i - 1;
		while (j >= 0 && ZnakIndex(SPISOK[j].ZNAK) > ZnakIndex(t.ZNAK)) {
			SPISOK[j + 1] = SPISOK[j];
			j--;
		}
		SPISOK[j + 1] = t;
	}
	cout << "Список, упорядоченный по знакам Зодиака:" << endl;
	for (int i = 0; i < N; i++) {
		cout << i + 1 << ". ";
		PrintRecord(SPISOK[i]);
	}
	int month;
	cout << "Введите номер месяца: ";
	if (!(cin >> month)) { cout << "Ошибка ввода" << endl; return 1; }
	if (month < 1 || month > 12) {
		cout << "Номер месяца должен быть от 1 до 12" << endl;
		return 0;
	}
	bool found = false;
	cout << "Родились в выбранном месяце:" << endl;
	for (int i = 0; i < N; i++)
		if (SPISOK[i].DAY[1] == month) {
			PrintRecord(SPISOK[i]);
			found = true;
		}
	if (!found) cout << "Людей, родившихся в этом месяце, нет" << endl;
	return 0;
}
