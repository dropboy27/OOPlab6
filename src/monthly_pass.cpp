#include "monthly_pass.h"

MonthlyPass::MonthlyPass(int id, int price, std::chrono::sys_days start_date): Pass(id, price, start_date)
{
}

bool MonthlyPass::isValidOn(std::chrono::sys_days date) const
{
    const std::chrono::sys_days start = get_start_date();
    const std::chrono::year_month_day start_day{start};
    auto end_day = start_day + std::chrono::months{1};

    if (!end_day.ok())  
    {
        end_day = end_day.year() / end_day.month() / std::chrono::last;
    }

    const std::chrono::sys_days end{end_day};
    return start <= date && date < end;
}

const char* MonthlyPass::type() const
{
    return "Месячный";
}
