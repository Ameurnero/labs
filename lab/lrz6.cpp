#include <iostream>
#include <string>
#include <cwctype>
#include <io.h>
#include <fcntl.h>

int main() {
    _setmode(_fileno(stdout), _O_U16TEXT);
    _setmode(_fileno(stdin), _O_U16TEXT);

    std::wstring text;
    std::wcout << L"Введите строку: ";
    std::getline(std::wcin, text);

    int letters = 0;
    int digits = 0;
    int spaces = 0;
    int punctuation = 0;

    // 1. Сначала объявляем переменную extraPunct ЗДЕСЬ (до цикла for)
    std::wstring extraPunct = L"№«»“”„‘’—–…§©®™°±₽€£¥";

    // 2. И только потом используем её внутри цикла
    for (wchar_t c : text) {
        if (std::iswalpha(c)) {
            letters++;
        } else if (std::iswdigit(c)) {
            digits++;
        } else if (std::iswspace(c)) {
            spaces++;
        } else if (std::iswpunct(c) || extraPunct.find(c) != std::wstring::npos) {
            punctuation++;
        }
    }

    std::wcout << L"Буквы: " << letters << std::endl;
    std::wcout << L"Цифры: " << digits << std::endl;
    std::wcout << L"Пробелы: " << spaces << std::endl;
    std::wcout << L"Знаки препинания: " << punctuation << std::endl;

    return 0;
}
