#pragma once

#include <chrono>
#include <string>

struct Session
{
    int id;
    std::string film;
    std::chrono::sys_days date;
};
