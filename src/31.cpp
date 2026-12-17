#include <windows.h>
#include <iostream>
#include <string>
#include <vector>
using namespace std;
// Проверка: является ли символ разделителем слов
bool IsDelimiter(char c) {
	return c == ' ' || c == ',' || c == '.' || c == ';' || c == ':' || c == '!' || c == '?' || c == '\t';
}
int main() {
	SetConsoleCP(CP_UTF8);
	SetConsoleOutputCP(CP_UTF8);
	string s;
	cout << "Введите строку: ";
	if (!getline(cin, s)) { cout << "Ошибка ввода" << endl; return 1; }// Ввод строки целиком вместе с пробелами
	vector<string> words;// Массив слов строки
	int n = 0;
	string cur = "";// Текущее слово
	for (size_t i = 0; i <= s.size(); i++) {
		// За концом строки добавляем пробел, чтобы записать последнее слово
		char c = (i < s.size()) ? s[i] : ' ';
		if (IsDelimiter(c)) {
			if (!cur.empty()) { words.push_back(cur); ++n; }// Слово закончилось
			cur = "";
		}
		else cur += c;
	}
	bool found = false;
	cout << "Слова, встречающиеся один или два раза:" << endl;
	for (int i = 0; i < n; i++) {
		bool first = true;// Слово рассматривается только при первом появлении
		for (int j = 0; j < i; j++)
			if (words[j] == words[i]) first = false;
		if (!first) continue;
		int cnt = 0;// Сколько раз слово встречается в строке
		for (int j = i; j < n; j++)
			if (words[j] == words[i]) cnt++;
		if (cnt == 1 || cnt == 2) {
			cout << words[i] << " - " << cnt << (cnt == 1 ? " раз" : " раза") << endl;
			found = true;
		}
	}
	if (!found) cout << "Таких слов нет" << endl;
	return 0;
}
