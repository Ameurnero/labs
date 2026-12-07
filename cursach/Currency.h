
#ifndef CURRENCY_H
#define CURRENCY_H

#include <string>
#include <vector>

// Структура для хранения одной валюты
struct Currency
{
    std::string code;
    std::string name;
    double rateToRub;
};

// Структура для хранения даты и списка курсов
struct ExchangeRates
{
    std::string date;
    std::vector<Currency> currencies;
};

// Функции для работы с файлом курсов
bool saveRates(const ExchangeRates& rates, const std::string& filename);

bool loadRates(ExchangeRates& rates, const std::string& filename,
               std::string& error);

#endif
