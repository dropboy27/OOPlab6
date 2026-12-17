#include "criterion.h"

PriceCriterion::PriceCriterion(int max_price): max_price_{max_price}
{
}

bool PriceCriterion::matches(const Pass& pass, std::size_t) const
{
    return pass.get_price() <= max_price_;
}

VisitCountCriterion::VisitCountCriterion(std::size_t min_visits): min_visits_{min_visits}
{
}

bool VisitCountCriterion::matches(const Pass&, std::size_t visit_count) const
{
    return visit_count >= min_visits_;
}
