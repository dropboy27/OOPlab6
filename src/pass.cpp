#include "pass.h"
#include <stdexcept>

Pass::Pass(int id, int price, std::chrono::sys_days start_date): id_{id}, price_{price}, start_date_{start_date}
{
    if (price < 0)
    {
        throw std::invalid_argument("Цена не может быть отрицательной");
    }
}

int Pass::get_id() const
{
    return id_;
}

int Pass::get_price() const
{
    return price_;
}

std::chrono::sys_days Pass::get_start_date() const
{
    return start_date_;
}
