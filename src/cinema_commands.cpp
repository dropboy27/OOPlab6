#include "cinema_commands.h"

#include <map>
#include <stdexcept>
#include <utility>

#include "cinema_queries.h"


void validate_visit(const CinemaData& data, const Visit& visit)
{
    const Session& session = data.sessions.at(visit.session_id);
    const Pass& pass = *data.passes.at(visit.pass_id);

    if (!pass.isValidOn(session.date))
    {
        throw std::invalid_argument("Абонемент не действует на дату сеанса");
    }
}


CinemaCommands::CinemaCommands(CinemaData& data): data_{data}
{
}

void CinemaCommands::add_session(const Session& session)
{
    if (!data_.sessions.try_emplace(session.id, session).second)
    {
        throw std::invalid_argument("ID сеанса уже занят");
    }
}

void CinemaCommands::update_session(const Session& session)
{
    Session& current = data_.sessions.at(session.id);

    for (const std::pair<const int, Visit>& entry : data_.visits)
    {
        const Visit& visit = entry.second;
        if (visit.session_id == session.id && !data_.passes.at(visit.pass_id)->isValidOn(session.date))
        {
            throw std::invalid_argument("Новая дата сеанса несовместима с посещением");
        }
    }

    current = session;
}

void CinemaCommands::remove_session(int id)
{
    if (data_.sessions.erase(id) == 0)
    {
        throw std::out_of_range("Не найден ID сеанса");
    }

    std::erase_if(data_.visits, [id](const auto& entry)
    {
        return entry.second.session_id == id;
    });
}

void CinemaCommands::add_pass(std::unique_ptr<Pass> pass)
{
    if (!pass)
    {
        throw std::invalid_argument("Пустой указатель на абонемент");
    }

    const int id = pass->get_id();
    if (!data_.passes.try_emplace(id, std::move(pass)).second)
    {
        throw std::invalid_argument("ID абонемента уже занят");
    }
}

void CinemaCommands::update_pass(std::unique_ptr<Pass> pass)
{
    if (!pass)
    {
        throw std::invalid_argument("Пустой указатель на абонемент");
    }

    const int id = pass->get_id();
    std::unique_ptr<Pass>& current = data_.passes.at(id);

    for (const auto& entry : data_.visits)
    {
        const Visit& visit = entry.second;
        if (visit.pass_id == id &&!pass->isValidOn(data_.sessions.at(visit.session_id).date))
        {
            throw std::invalid_argument("Новый срок абонемента исключает существующее посещение");
        }
    }

    current = std::move(pass);
}

void CinemaCommands::remove_pass(int id)
{
    if (data_.passes.erase(id) == 0)
    {
        throw std::out_of_range("Не найден ID абонемента");
    }

    std::erase_if(data_.visits, [id](const auto& entry)
    {
        return entry.second.pass_id == id;
    });
}

void CinemaCommands::add_visit(const Visit& visit)
{
    validate_visit(data_, visit);
    if (!data_.visits.try_emplace(visit.id, visit).second)
    {
        throw std::invalid_argument("ID посещения уже занят");
    }
}

void CinemaCommands::update_visit(const Visit& visit)
{
    Visit& current = data_.visits.at(visit.id);
    validate_visit(data_, visit);
    current = visit;
}

void CinemaCommands::remove_visit(int id)
{
    if (data_.visits.erase(id) == 0)
    {
        throw std::out_of_range("Не найден ID посещения");
    }
}

void CinemaCommands::remove_passes(const Criterion& criterion)
{
    CinemaQueries queries(data_);
    const auto ids = queries.select_passes(criterion);
    for (int id : ids)
    {
        remove_pass(id);
    }
}
