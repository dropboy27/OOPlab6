#pragma once

#include "criterion.h"
#include <memory>
#include <vector>

struct PassOption
{
    const char* name;
    std::unique_ptr<Pass> (*create)(int, int, std::chrono::sys_days);
};

struct CriterionOption
{
    const char* name;
    std::unique_ptr<Criterion> (*create)(int);
};

extern const std::vector<PassOption> pass_options;
extern const std::vector<CriterionOption> criterion_options;
