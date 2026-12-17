#pragma once

#include <chrono>
#include "pass.h"

class YearlyPass : public Pass
{
public:
    YearlyPass(int id, int price, std::chrono::sys_days start_date);
    const char* type() const override;
    bool isValidOn(std::chrono::sys_days date) const override;
};
