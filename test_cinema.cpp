#include <gtest/gtest.h>
#include "cinema_commands.h"
#include "cinema_queries.h"
#include "monthly_pass.h"
#include "yearly_pass.h"
#include "registry.h"

using std::chrono::sys_days;
using std::chrono::year;

const sys_days start = year{2026}/1/10;
const sys_days january = year{2026}/1/20;
const sys_days march = year{2026}/3/20;

// проверяем начало и конец действия месячного абонемента
TEST(PassTest, MonthlyBoundaries)
{
    MonthlyPass pass(1, 1000, start);
    EXPECT_FALSE(pass.isValidOn(year{2026}/1/9));
    EXPECT_TRUE(pass.isValidOn(start));
    EXPECT_TRUE(pass.isValidOn(year{2026}/2/9));
    EXPECT_FALSE(pass.isValidOn(year{2026}/2/10));
}

// проверяем срок абонемента, оформленного 31 января
TEST(PassTest, ShortMonth)
{
    MonthlyPass pass(1, 1000, year{2026}/1/31);
    EXPECT_TRUE(pass.isValidOn(year{2026}/2/27));
    EXPECT_FALSE(pass.isValidOn(year{2026}/2/28));
}

// проверяем окончание действия годового абонемента
TEST(PassTest, YearlyBoundaries)
{
    YearlyPass pass(1, 5000, start);
    EXPECT_TRUE(pass.isValidOn(year{2027}/1/9));
    EXPECT_FALSE(pass.isValidOn(year{2027}/1/10));
}

// проверяем срок годового абонемента, оформленного 29 февраля
TEST(PassTest, LeapYear)
{
    YearlyPass pass(1, 5000, year{2024}/2/29);
    EXPECT_TRUE(pass.isValidOn(year{2025}/2/27));
    EXPECT_FALSE(pass.isValidOn(year{2025}/2/28));
}

// проверяем, что нельзя указать отрицательную цену
TEST(PassTest, NegativePrice)
{
    EXPECT_THROW(MonthlyPass(1, -1, start), std::invalid_argument);
}

class CinemaTest : public testing::Test
{
protected:
    CinemaData data;
    CinemaCommands commands{data};
    CinemaQueries queries{data};

    void SetUp() override
    {
        commands.add_session({12, "Interstellar", january});
        commands.add_session({15, "Dune", march});
        commands.add_pass(std::make_unique<MonthlyPass>(3, 1000, start));
        commands.add_pass(std::make_unique<YearlyPass>(8, 6001, start));
    }
};

// проверяем, что повторный id сеанса не перезаписывает запись
TEST_F(CinemaTest, DuplicateSession)
{
    EXPECT_THROW(commands.add_session({12, "Other", march}), std::invalid_argument);
    EXPECT_EQ(queries.find_session(12).film, "Interstellar");
}

// изменяем дату сеанса
TEST_F(CinemaTest, UpdateSession)
{
    commands.update_session({12, "Dune", march});
    EXPECT_EQ(queries.find_session(12).date, march);
}

// заменяем месячный абонемент на годовой
TEST_F(CinemaTest, UpdatePass)
{
    commands.update_pass(std::make_unique<YearlyPass>(3, 5000, start));
    EXPECT_EQ(queries.find_pass(3).get_price(), 5000);
    EXPECT_TRUE(queries.find_pass(3).isValidOn(march));
}

// добавляем, изменяем и удаляем посещение
TEST_F(CinemaTest, AddUpdateRemoveVisit)
{
    commands.add_visit({1, 3, 12});
    EXPECT_EQ(queries.find_visit(1).pass_id, 3);
    commands.update_visit({1, 8, 15});
    EXPECT_EQ(queries.find_visit(1).session_id, 15);
    commands.remove_visit(1);
    EXPECT_THROW(queries.find_visit(1), std::out_of_range);
}

// проверяем ошибку при отсутствии сеанса или абонемента
TEST_F(CinemaTest, MissingSessionOrPass)
{
    EXPECT_THROW(commands.add_visit({1, 3, 99}), std::out_of_range);
    EXPECT_THROW(commands.add_visit({1, 99, 12}), std::out_of_range);
    EXPECT_TRUE(data.visits.empty());
}

// проверяем отказ в посещении по просроченному абонементу
TEST_F(CinemaTest, ExpiredPass)
{
    EXPECT_THROW(commands.add_visit({1, 3, 15}), std::invalid_argument);
    EXPECT_EQ(queries.visit_count(3), 0u);
}

// проверяем сохранность записей при недопустимых изменениях
TEST_F(CinemaTest, RejectInvalidChanges)
{
    commands.add_visit({1, 3, 12});
    EXPECT_THROW(commands.update_session({12, "Dune", march}), std::invalid_argument);
    EXPECT_THROW(commands.update_visit({1, 3, 15}), std::invalid_argument);
    EXPECT_THROW(commands.update_pass(std::make_unique<MonthlyPass>(3, 800, march)), std::invalid_argument);
    EXPECT_EQ(queries.find_session(12).date, january);
    EXPECT_EQ(queries.find_visit(1).session_id, 12);
    EXPECT_EQ(queries.find_pass(3).get_price(), 1000);
}

// удаляем сеанс вместе с его посещениями
TEST_F(CinemaTest, RemoveSessionWithVisits)
{
    commands.add_visit({1, 3, 12});
    commands.add_visit({2, 8, 15});
    commands.remove_session(12);
    EXPECT_EQ(queries.visit_count(3), 0u);
    EXPECT_EQ(queries.visit_count(8), 1u);
    EXPECT_THROW(queries.find_session(12), std::out_of_range);
}

// отбираем абонементы по максимальной цене
TEST_F(CinemaTest, PriceFilter)
{
    PriceCriterion criterion(1000);
    EXPECT_EQ(queries.select_passes(criterion), std::vector<int>{3});
}

// отбираем и считаем абонементы по числу посещений
TEST_F(CinemaTest, VisitFilter)
{
    commands.add_visit({1, 8, 15});
    VisitCountCriterion criterion(1);
    EXPECT_EQ(queries.count_passes(criterion), 1u);
    EXPECT_EQ(queries.select_passes(criterion), std::vector<int>{8});
}

// проверяем сумму и среднюю цену абонементов
TEST_F(CinemaTest, TotalAndAverage)
{
    EXPECT_EQ(queries.total_price(), 7001);
    EXPECT_DOUBLE_EQ(queries.average_price(), 3500.5);
}

// проверяем порядок и размер топа по числу посещений
TEST_F(CinemaTest, TopByVisits)
{
    EXPECT_EQ(queries.top_passes(5), (std::vector<int>{3, 8}));
    commands.add_visit({1, 8, 15});
    EXPECT_EQ(queries.top_passes(1), std::vector<int>{8});
    EXPECT_TRUE(queries.top_passes(0).empty());
}

// удаляем абонементы по условию вместе с их посещениями
TEST_F(CinemaTest, RemoveByCriterion)
{
    commands.add_visit({1, 8, 15});
    commands.remove_passes(VisitCountCriterion(1));
    EXPECT_THROW(queries.find_pass(8), std::out_of_range);
    EXPECT_TRUE(data.visits.empty());
    EXPECT_EQ(queries.find_pass(3).get_id(), 3);
}

// проверяем расчёты для пустой таблицы абонементов
TEST_F(CinemaTest, EmptyTable)
{
    commands.remove_pass(3);
    commands.remove_pass(8);
    EXPECT_EQ(queries.total_price(), 0);
    EXPECT_THROW(queries.average_price(), std::domain_error);
    EXPECT_TRUE(queries.top_passes(2).empty());
}

// создаём абонемент и критерий через реестр
TEST(RegistryTest, CreatePassAndCriterion)
{
    auto pass = pass_options.at(0).create(3, 1000, start);
    auto criterion = criterion_options.at(0).create(1000);
    EXPECT_TRUE(criterion->matches(*pass, 0));
    EXPECT_FALSE(pass->isValidOn(march));
}
