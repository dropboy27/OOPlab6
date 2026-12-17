#include "menu.h"
#include "registry.h"

#include <algorithm>
#include <iomanip>
#include <iostream>
#include <sstream>
#include <stdexcept>
#include <string>

std::string read_line(const std::string& prompt)
{
    std::cout << prompt;
    std::string line;
    if (!std::getline(std::cin, line))
    {
        throw std::runtime_error("Ввод завершён");
    }
    return line;
}

int read_number(const std::string& prompt)
{
    std::istringstream input(read_line(prompt));
    int value;
    char extra;
    if (!(input >> value) || value < 0 || input >> extra)
    {
        throw std::invalid_argument("Введите целое неотрицательное число");
    }
    return value;
}

std::chrono::sys_days read_date()
{
    std::istringstream input(read_line("Дата (ДД.ММ.ГГГГ): "));
    int day, month, year;
    char first, second, extra;
    if (!(input >> day >> first >> month >> second >> year) || first != '.' || second != '.' || input >> extra || day < 1 || day > 31 || month < 1 || month > 12 || year < 1 || year > 9999)
    {
        throw std::invalid_argument("Ожидается дата в формате ДД.ММ.ГГГГ");
    }

    auto date = std::chrono::year{year} / month / day;
    if (!date.ok())
    {
        throw std::invalid_argument("Такой даты нет в календаре");
    }
    return std::chrono::sys_days{date};
}

void print_date(std::chrono::sys_days date)
{
    std::chrono::year_month_day calendar{date};
    std::cout << std::setfill('0') << std::setw(2) << unsigned(calendar.day()) << '.' << std::setw(2) << unsigned(calendar.month()) << '.' << std::setw(4) << int(calendar.year()) << std::setfill(' ');
}

template <class Option>
const Option& choose(const std::vector<Option>& options)
{
    for (std::size_t i = 0; i < options.size(); ++i)
    {
        std::cout << i + 1 << ". " << options[i].name << '\n';
    }
    std::size_t number = read_number("Номер варианта: ");
    if (number == 0 || number > options.size())
    {
        throw std::invalid_argument("Нет такого варианта");
    }
    return options[number - 1];
}

Session read_session()
{
    int id = read_number("ID сеанса: ");
    std::string film = read_line("Фильм: ");
    if (film.find_first_not_of(" \t") == std::string::npos)
    {
        throw std::invalid_argument("Введите название фильма");
    }
    return Session{id, film, read_date()};
}

std::unique_ptr<Pass> read_pass()
{
    int id = read_number("ID абонемента: ");
    const auto& option = choose(pass_options);
    int price = read_number("Цена в рублях: ");
    std::cout << "Начало действия. ";
    return option.create(id, price, read_date());
}

Visit read_visit()
{
    int id = read_number("ID посещения: ");
    int pass_id = read_number("ID абонемента: ");
    int session_id = read_number("ID сеанса: ");
    return Visit{id, pass_id, session_id};
}

std::unique_ptr<Criterion> read_criterion()
{
    const auto& option = choose(criterion_options);
    return option.create(read_number("Значение: "));
}

void print_pass(const CinemaQueries& queries, int id)
{
    const Pass& pass = queries.find_pass(id);
    std::cout << "Абонемент №" << id << " | " << pass.type() << " | " << pass.get_price() << " руб. | с ";
    print_date(pass.get_start_date());
    std::cout << " | посещений: " << queries.visit_count(id) << '\n';
}

void print_passes(const CinemaQueries& queries, const std::vector<int>& ids)
{
    if (ids.empty())
    {
        std::cout << "Нет подходящих абонементов\n";
    }
    std::for_each(ids.begin(), ids.end(), [&queries](int id)
    {
        print_pass(queries, id);
    });
}
void execute(int choice, CinemaCommands& commands, const CinemaQueries& queries)
{
    switch (choice)
    {
        // добавляем сеанс
        case 1:
            commands.add_session(read_session());
            break;

        // ищем сеанс по id
        case 2:
        {
            const Session& session = queries.find_session(read_number("ID сеанса: "));
            std::cout << "Сеанс №" << session.id << " | " << session.film << " | ";
            print_date(session.date);
            std::cout << '\n';
            return;
        }

        // изменяем сеанс
        case 3:
            commands.update_session(read_session());
            break;

        // удаляем сеанс и связанные посещения
        case 4:
            commands.remove_session(read_number("ID сеанса: "));
            break;

        // добавляем абонемент
        case 5:
            commands.add_pass(read_pass());
            break;

        // ищем абонемент по id
        case 6:
            print_pass(queries, read_number("ID абонемента: "));
            return;

        // изменяем абонемент
        case 7:
            commands.update_pass(read_pass());
            break;

        // удаляем абонемент и связанные посещения
        case 8:
            commands.remove_pass(read_number("ID абонемента: "));
            break;

        // добавляем посещение
        case 9:
            commands.add_visit(read_visit());
            break;

        // ищем посещение по id
        case 10:
        {
            const Visit& visit = queries.find_visit(read_number("ID посещения: "));
            std::cout << "Посещение №" << visit.id << " | абонемент №" << visit.pass_id << " | сеанс №" << visit.session_id << '\n';
            return;
        }

        // изменяем посещение
        case 11:
            commands.update_visit(read_visit());
            break;

        // удаляем посещение
        case 12:
            commands.remove_visit(read_number("ID посещения: "));
            break;

        // выводим абонементы по критерию
        case 13:
            print_passes(queries, queries.select_passes(*read_criterion()));
            return;

        // считаем количество абонементов по критерию
        case 14:
        {
            auto count = queries.count_passes(*read_criterion());
            std::cout << "Найдено: " << count << '\n';
            return;
        }

        // считаем общую стоимость абонементов
        case 15:
            std::cout << "Сумма: " << queries.total_price() << " руб.\n";
            return;

        // считаем среднюю стоимость абонементов
        case 16:
        {
            double average = queries.average_price();
            std::cout << "Средняя цена: " << std::fixed << std::setprecision(2) << average << " руб.\n";
            return;
        }

        // выводим топ абонементов по количеству посещений
        case 17:
            print_passes(queries, queries.top_passes(read_number("N: ")));
            return;

        // удаляем абонементы по критерию
        case 18:
            commands.remove_passes(*read_criterion());
            break;

        // обрабатываем неверный номер команды
        default:
            throw std::invalid_argument("Нет такого пункта меню");
    }

    std::cout << "Готово\n";
}

void run_menu(CinemaCommands& commands, const CinemaQueries& queries)
{
    while (true)
    {
        std::cout << "\nКинотеатр\n" << "Сеансы       1. Добавить   2. Найти   3. Изменить   4. Удалить\n" << "Абонементы   5. Добавить   6. Найти   7. Изменить   8. Удалить\n" 
        << "Посещения    9. Добавить  10. Найти  11. Изменить  12. Удалить\n" 
        << "13. Выбрать абонементы по условию   14. Подсчитать по условию\n" 
        << "15. Сумма цен   16. Средняя цена   17. Топ-N по посещениям\n" 
        << "18. Удалить абонементы по условию   0. Выход\n" << "При удалении сеанса или абонемента удаляются и его посещения.\n";
        try
        {
            int choice = read_number("Выбор: ");
            if (choice == 0)
            {
                return;
            }
            execute(choice, commands, queries);
        }
        catch (const std::out_of_range&)
        {
            std::cout << "Запись с таким ID не найдена\n";
        }
        catch (const std::exception& error)
        {
            if (!std::cin)
            {
                return;
            }
            std::cout << "Ошибка: " << error.what() << '\n';
        }
    }
}
