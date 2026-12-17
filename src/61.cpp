#include <iostream>
#include <fstream>
#include <string>
#include <vector>
#include <conio.h>
#include <windows.h>
using namespace std;
// Знак конца предложения
bool IsEnd(char c) {
	return c == '.' || c == '!' || c == '?';
}
// Пробельный символ
bool IsSpace(char c) {
	return c == ' ' || c == '\n' || c == '\t' || c == '\r';
}
// Ожидание нажатия произвольной клавиши
void WaitKey() {
	cout << "Нажмите любую клавишу..." << endl;
	#ifdef TEST_INPUT
	cin.get();
	#else
	_getch();
	#endif
}
int main() {
	SetConsoleOutputCP(CP_UTF8);// Файл и консоль используют кодировку UTF-8
	SetConsoleCP(CP_UTF8);
	HANDLE h = GetStdHandle(STD_OUTPUT_HANDLE);
	DWORD mode;
	if (GetConsoleMode(h, &mode)) SetConsoleMode(h, mode | 0x0004);// Включение цветового выделения в консоли
	ifstream file("text.txt");
	if (!file.is_open()) {
		cout << "Ошибка открытия файла" << endl;
		return 0;
	}
	string text = "", line;
	while (getline(file, line)) {
		text += line + "\n";
	}
	file.close();
	cout << "Исходный текст:" << endl << text << endl;
	string word;
	cout << "Введите слово: ";
	if (!(cin >> word)) { cout << "Ошибка ввода" << endl; return 1; }
	// Вставка слова в конец каждого предложения (перед знаком конца предложения)
	string result = "";
	vector<size_t> pos;// Позиции вставленных слов в итоговом тексте
	int m = 0;
	bool open = false;// Признак того, что в предложении уже есть символы
	for (size_t i = 0; i < text.size(); i++) {
		char c = text[i];
		if (IsEnd(c)) {
			if (open) {
				result += " ";
				pos.push_back(result.size()); ++m;
				result += word;
			}
			open = false;
		}
		else if (!IsSpace(c)) open = true;
		result += c;
	}
	if (open) {// Последнее предложение без знака конца
		size_t e = result.size();
		while (e > 0 && IsSpace(result[e - 1])) e--;
		result.insert(e, " " + word);
		pos.push_back(e + 1); ++m;
	}
	cout << "Текст со вставленным словом:" << endl << result << endl;
	if (m == 0) cout << "В тексте нет предложений" << endl;
	for (int k = 0; k < m; k++) {// Поочерёдное выделение вставленных слов
		WaitKey();
		cout << result.substr(0, pos[k]) << "\x1b[7m" << word << "\x1b[0m" << result.substr(pos[k] + word.size()) << endl;
	}
	return 0;
}
