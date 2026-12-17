#include "yearly_pass.h"

YearlyPass::YearlyPass(int id, int price, std::chrono::sys_days start_date)
    : Pass(id, price, start_date)
{
}

bool YearlyPass::isValidOn(std::chrono::sys_days date) const
{
    const std::chrono::sys_days start = get_start_date();
    const std::chrono::year_month_day start_day{start};
    auto end_day = start_day + std::chrono::years{1};

    if (!end_day.ok())
    {
        end_day = end_day.year() / end_day.month() / std::chrono::last;
    }

    const std::chrono::sys_days end{end_day};
    return start <= date && date < end;
}

const char* YearlyPass::type() const
{
    return "Годовой";
}
