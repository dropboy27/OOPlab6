#pragma once

#include "pass.h"
#include <cstddef>

class Criterion
{
public:
    virtual bool matches(const Pass& pass, std::size_t visit_count) const = 0;
    virtual ~Criterion() = default;
};

class PriceCriterion : public Criterion
{
private:
    int max_price_;

public:
    PriceCriterion(int max_price);
    bool matches(const Pass& pass, std::size_t visit_count) const override;
};

class VisitCountCriterion : public Criterion
{
private:
    std::size_t min_visits_;

public:
    VisitCountCriterion(std::size_t min_visits);
    bool matches(const Pass& pass, std::size_t visit_count) const override;
};
