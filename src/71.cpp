#include <windows.h>
#include <string>
#include <cwctype>
using namespace std;

// Идентификаторы элементов управления формы
#define ID_EDIT_NUMBER 101
#define ID_BUTTON_FIND 102
#define ID_EDIT_RESULT 103

// Описание рейса
struct FLIGHT {
	const wchar_t* number;// Номер рейса
	const wchar_t* from;// Пункт отправления
	const wchar_t* to;// Пункт назначения
	const wchar_t* departure;// Время вылета
	const wchar_t* arrival;// Время прибытия
	const wchar_t* plane;// Тип самолёта
	const wchar_t* gate;// Выход на посадку
};

// Справочник рейсов (условные данные для лабораторной работы)
const FLIGHT SPRAVOCHNIK[] = {
	{ L"1205", L"Оренбург", L"Москва", L"07:45", L"09:30", L"Airbus A320", L"Выход 3" },
	{ L"1206", L"Москва", L"Оренбург", L"11:10", L"14:55", L"Airbus A320", L"Выход 5" },
	{ L"2310", L"Оренбург", L"Санкт-Петербург", L"09:20", L"11:50", L"Boeing 737-800", L"Выход 2" },
	{ L"2311", L"Санкт-Петербург", L"Оренбург", L"13:00", L"17:35", L"Boeing 737-800", L"Выход 4" },
	{ L"3417", L"Оренбург", L"Екатеринбург", L"15:30", L"16:50", L"Sukhoi Superjet 100", L"Выход 1" },
	{ L"4520", L"Оренбург", L"Казань", L"06:15", L"07:40", L"ATR 72", L"Выход 6" },
	{ L"5731", L"Оренбург", L"Сочи", L"20:05", L"23:10", L"Airbus A321", L"Выход 7" }
};
const int KOLICHESTVO = sizeof(SPRAVOCHNIK) / sizeof(SPRAVOCHNIK[0]);

HWND hEditNumber, hButtonFind, hEditResult;

// Удаление пробелов по краям введённой строки
wstring Obrezat(const wstring& s)
{
	size_t b = s.find_first_not_of(L" \t");
	if (b == wstring::npos) return L"";
	size_t e = s.find_last_not_of(L" \t");
	return s.substr(b, e - b + 1);
}

// Обработчик нажатия на кнопку «Найти»
void NaytiReys()
{
	wchar_t buf[64];
	GetWindowTextW(hEditNumber, buf, 64);// Чтение номера рейса из поля ввода
	wstring num = Obrezat(buf);
	wstring text;
	if (num.empty())
	{
		text = L"Введите номер рейса.";
	}
	else
	{
		bool found = false;
		for (int i = 0; i < KOLICHESTVO && !found; i++)// Поиск по массиву рейсов
		{
			if (num == SPRAVOCHNIK[i].number)
			{
				found = true;
				text = wstring(L"Рейс № ") + SPRAVOCHNIK[i].number + L"\r\n"
					+ L"Откуда: " + SPRAVOCHNIK[i].from + L"\r\n"
					+ L"Куда: " + SPRAVOCHNIK[i].to + L"\r\n"
					+ L"Вылет: " + SPRAVOCHNIK[i].departure + L"\r\n"
					+ L"Прибытие: " + SPRAVOCHNIK[i].arrival + L"\r\n"
					+ L"Самолёт: " + SPRAVOCHNIK[i].plane + L"\r\n"
					+ L"Посадка: " + SPRAVOCHNIK[i].gate;
			}
		}
		if (!found) text = L"Рейс с номером " + num + L" не найден.";
	}
	SetWindowTextW(hEditResult, text.c_str());// Вывод результата в поле вывода
}

LRESULT CALLBACK WndProc(HWND hwnd, UINT msg, WPARAM wParam, LPARAM lParam)
{
	switch (msg)
	{
	case WM_CREATE:
	{
		HFONT font = (HFONT)GetStockObject(DEFAULT_GUI_FONT);
		HWND h;
		h = CreateWindowW(L"STATIC", L"Номер рейса:", WS_CHILD | WS_VISIBLE, 20, 20, 130, 22, hwnd, NULL, NULL, NULL);
		SendMessage(h, WM_SETFONT, (WPARAM)font, TRUE);
		hEditNumber = CreateWindowW(L"EDIT", L"", WS_CHILD | WS_VISIBLE | WS_BORDER | ES_AUTOHSCROLL, 160, 18, 160, 24, hwnd, (HMENU)ID_EDIT_NUMBER, NULL, NULL);
		SendMessage(hEditNumber, WM_SETFONT, (WPARAM)font, TRUE);
		hButtonFind = CreateWindowW(L"BUTTON", L"Найти", WS_CHILD | WS_VISIBLE | BS_DEFPUSHBUTTON, 340, 17, 110, 26, hwnd, (HMENU)ID_BUTTON_FIND, NULL, NULL);
		SendMessage(hButtonFind, WM_SETFONT, (WPARAM)font, TRUE);
		h = CreateWindowW(L"STATIC", L"Информация о рейсе:", WS_CHILD | WS_VISIBLE, 20, 62, 200, 22, hwnd, NULL, NULL, NULL);
		SendMessage(h, WM_SETFONT, (WPARAM)font, TRUE);
		hEditResult = CreateWindowW(L"EDIT", L"", WS_CHILD | WS_VISIBLE | WS_BORDER | ES_MULTILINE | ES_READONLY, 20, 88, 430, 180, hwnd, (HMENU)ID_EDIT_RESULT, NULL, NULL);
		SendMessage(hEditResult, WM_SETFONT, (WPARAM)font, TRUE);
		break;
	}
	case WM_COMMAND:
		if (LOWORD(wParam) == ID_BUTTON_FIND) NaytiReys();
		break;
	case WM_DESTROY:
		PostQuitMessage(0);
		break;
	default:
		return DefWindowProcW(hwnd, msg, wParam, lParam);
	}
	return 0;
}


int WINAPI wWinMain(HINSTANCE hInst, HINSTANCE, PWSTR, int show)
{
	WNDCLASSW wc = {};
	wc.lpfnWndProc = WndProc;
	wc.hInstance = hInst;
	wc.hCursor = LoadCursor(NULL, IDC_ARROW);
	wc.hbrBackground = (HBRUSH)(COLOR_BTNFACE + 1);
	wc.lpszClassName = L"SpravochnikReysov";
	RegisterClassW(&wc);
	HWND hwnd = CreateWindowW(L"SpravochnikReysov", L"Справочник рейсов", WS_OVERLAPPED | WS_CAPTION | WS_SYSMENU | WS_MINIMIZEBOX,
		200, 150, 490, 340, NULL, NULL, hInst, NULL);
	ShowWindow(hwnd, show);
	UpdateWindow(hwnd);
	MSG msg;
	while (GetMessage(&msg, NULL, 0, 0)) { TranslateMessage(&msg); DispatchMessage(&msg); }
	return 0;
}
