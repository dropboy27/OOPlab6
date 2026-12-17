#include "cinema_queries.h"
#include <algorithm>
#include <numeric>
#include <stdexcept>

CinemaQueries::CinemaQueries(const CinemaData& data): data_{data}
{
}

const Session& CinemaQueries::find_session(int id) const
{
    return data_.sessions.at(id);
}

const Pass& CinemaQueries::find_pass(int id) const
{
    return *data_.passes.at(id);
}

const Visit& CinemaQueries::find_visit(int id) const
{
    return data_.visits.at(id);
}

std::size_t CinemaQueries::visit_count(int pass_id) const
{
    return std::count_if(data_.visits.begin(), data_.visits.end(), [pass_id](const auto& entry)
    {
        return entry.second.pass_id == pass_id;
    });
}

std::vector<int> CinemaQueries::select_passes(const Criterion& criterion) const
{
    std::vector<int> ids;
    for (const auto& [id, pass] : data_.passes)
    {
        if (criterion.matches(*pass, visit_count(id)))
        {
            ids.push_back(id);
        }
    }
    return ids;
}

std::size_t CinemaQueries::count_passes(const Criterion& criterion) const
{
    return select_passes(criterion).size();
}

long long CinemaQueries::total_price() const
{
    long long sum = 0;

    for (const auto& entry : data_.passes)
    {
        sum += entry.second->get_price();
    }

    return sum;
}

double CinemaQueries::average_price() const
{
    if (data_.passes.empty())
    {
        throw std::domain_error("Нет абонементов для расчёта среднего");
    }
    return static_cast<double>(total_price()) / data_.passes.size();
}

std::vector<int> CinemaQueries::top_passes(std::size_t count) const
{
    std::vector<int> ids;
    std::map<int, std::size_t> counts;
    for (const auto& entry : data_.passes)
    {
        int id = entry.first;
        ids.push_back(id);
        counts[id] = visit_count(id);
    }

    std::stable_sort(ids.begin(), ids.end(), [&counts](int left, int right)
    {
        return counts.at(left) > counts.at(right);
    });

    if (ids.size() > count)
    {
        ids.resize(count);
    }
    return ids;
}
