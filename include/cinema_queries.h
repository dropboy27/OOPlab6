#pragma once

#include "cinema_data.h"
#include "criterion.h"
#include <vector>

class CinemaQueries
{
private:
    const CinemaData& data_;

public:
    CinemaQueries(const CinemaData& data);

    const Session& find_session(int id) const;
    const Pass& find_pass(int id) const;
    const Visit& find_visit(int id) const;
    std::size_t visit_count(int pass_id) const;
    std::vector<int> select_passes(const Criterion& criterion) const;
    std::size_t count_passes(const Criterion& criterion) const;
    long long total_price() const;
    double average_price() const;
    std::vector<int> top_passes(std::size_t count) const;
};
