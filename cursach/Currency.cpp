
#include "Currency.h"

#include <fstream>
#include <sstream>
#include <locale>
#include <cmath>

// Сохраняет курсы валют в файл
bool saveRates(const ExchangeRates& rates, const std::string& filename)
{
    std::ofstream file(filename);

    if (!file.is_open())
    {
        return false;
    }

    // Используем точку как десятичный разделитель
    file.imbue(std::locale::classic());

    file << "DATE;" << rates.date << '\n';

    for (const Currency& currency : rates.currencies)
    {
        file << currency.code << ';'
             << currency.name << ';'
             << currency.rateToRub << '\n';
    }

    return file.good();
}

// Загружает курсы валют из файла
bool loadRates(ExchangeRates& rates, const std::string& filename,
               std::string& error)
{
    std::ifstream file(filename);

    if (!file.is_open())
    {
        error = "Не удалось открыть файл курсов.";
        return false;
    }

    file.imbue(std::locale::classic());

    ExchangeRates loadedRates;
    std::string line;

    // Читаем строку с датой
    if (!std::getline(file, line))
    {
        error = "Файл пуст.";
        return false;
    }

    std::istringstream dateStream(line);
    std::string dateLabel;

    if (!std::getline(dateStream, dateLabel, ';') ||
        !std::getline(dateStream, loadedRates.date, ';') ||
        dateLabel != "DATE" || loadedRates.date.empty())
    {
        error = "Неверный формат даты в файле.";
        return false;
    }

    // Читаем строки с валютами
    while (std::getline(file, line))
    {
        if (line.empty())
        {
            continue;
        }

        std::istringstream lineStream(line);
        Currency currency;
        std::string rateText;

        if (!std::getline(lineStream, currency.code, ';') ||
            !std::getline(lineStream, currency.name, ';') ||
            !std::getline(lineStream, rateText, ';'))
        {
            error = "Неверный формат строки с валютой.";
            return false;
        }

        // Проверяем, что после курса нет лишних полей
        std::string extra;
        if (std::getline(lineStream, extra, ';'))
        {
            error = "В строке валюты обнаружены лишние данные.";
            return false;
        }

        // Преобразуем текст курса в число
        std::istringstream rateStream(rateText);
        rateStream.imbue(std::locale::classic());

        if (!(rateStream >> currency.rateToRub))
        {
            error = "Некорректный курс валюты.";
            return false;
        }

        rateStream >> std::ws;

        if (!rateStream.eof() ||
            !std::isfinite(currency.rateToRub) ||
            currency.rateToRub <= 0 ||
            currency.code.empty() ||
            currency.name.empty())
        {
            error = "Обнаружены некорректные данные валюты.";
            return false;
        }

        loadedRates.currencies.push_back(currency);
    }

    if (loadedRates.currencies.empty())
    {
        error = "В файле нет ни одной валюты.";
        return false;
    }

    // Передаём данные основной переменной только после успешной проверки
    rates = loadedRates;

    return true;
}
