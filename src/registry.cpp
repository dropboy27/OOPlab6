#include "registry.h"
#include "monthly_pass.h"
#include "yearly_pass.h"

template <class PassType>
std::unique_ptr<Pass> create_pass(int id, int price, std::chrono::sys_days start)
{
    return std::make_unique<PassType>(id, price, start);
}

template <class CriterionType>
std::unique_ptr<Criterion> create_criterion(int value)
{
    return std::make_unique<CriterionType>(value);
}

const std::vector<PassOption> pass_options = {
    {"Месячный", create_pass<MonthlyPass>},
    {"Годовой", create_pass<YearlyPass>},
};

const std::vector<CriterionOption> criterion_options = {
    {"Цена не больше указанной суммы", create_criterion<PriceCriterion>},
    {"Число посещений не меньше указанного", create_criterion<VisitCountCriterion>},
};
