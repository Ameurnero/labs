#include "Currency.h"
#include <iostream>
#include <string>
#include <cctype>
#include <clocale>

// Функция для безопасного чтения пункта меню
int readMenuChoice()
{
    
    std::setlocale(LC_ALL, "ru_RU.UTF-8");

    std::string input;

    while (true)
    {
        std::cout << "Выберите пункт меню: ";
        std::getline(std::cin, input);

        try
        {
            size_t pos = 0;
            int choice = std::stoi(input, &pos);

            // Проверяем, что после числа нет лишних символов
            while (pos < input.length() &&
                   std::isspace(static_cast<unsigned char>(input[pos])))
            {
                pos++;
            }

            if (pos == input.length())
            {
                return choice;
            }
        }
        catch (...)
        {
            // Если введено не число, повторяем запрос
        }

        std::cout << "Ошибка! Введите целое число.\n";
    }
}

int main()
{
    std::setlocale(LC_ALL, "ru_RU.UTF-8");
    
    int choice;

    do
    {
        std::cout << "\n===== КОНВЕРТЕР ВАЛЮТ =====\n";
        std::cout << "1. Показать доступные валюты\n";
        std::cout << "2. Конвертировать валюту\n";
        std::cout << "3. Сохранить курсы в файл\n";
        std::cout << "0. Выход\n";

        choice = readMenuChoice();

        
switch (choice)
{
    case 1:
    {
        ExchangeRates rates;
        std::string error;

        if (loadRates(rates, "rates.txt", error))
        {
            std::cout << "\nКурсы валют на " << rates.date << ":\n";

            for (const Currency& currency : rates.currencies)
            {
                std::cout << currency.code << " - "
                          << currency.name << ": "
                          << currency.rateToRub << " RUB\n";
            }
        }
        else
        {
            std::cout << "Ошибка: " << error << '\n';
        }

        break;
    }

    case 2:
    {
        std::cout << "Конвертация будет добавлена позже.\n";
        break;
    }

    case 3:
    {
        ExchangeRates rates;
        std::string error;

        if (loadRates(rates, "rates.txt", error))
        {
            if (saveRates(rates, "rates.txt"))
            {
                std::cout << "Курсы успешно сохранены в файл.\n";
            }
            else
            {
                std::cout << "Не удалось сохранить файл.\n";
            }
        }
        else
        {
            std::cout << "Ошибка: " << error << '\n';
        }

        break;
    }

    case 0:
    {
        std::cout << "Завершение программы.\n";
        break;
    }

    default:
    {
        std::cout << "Такого пункта меню нет.\n";
        break;
    }
}

    } while (choice != 0);

    return 0;
}
