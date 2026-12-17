#pragma once

#include <chrono>

class Pass
{
private:
    int id_;
    int price_;
    std::chrono::sys_days start_date_;

public:
    Pass(int id, int price, std::chrono::sys_days start_date);
    virtual ~Pass() = default;

    int get_id() const;
    int get_price() const;
    std::chrono::sys_days get_start_date() const;
    virtual const char* type() const = 0;
    virtual bool isValidOn(std::chrono::sys_days date) const = 0;
};
