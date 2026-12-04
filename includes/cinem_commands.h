#pragma once

#include <memory>

#include "cinema_data.h"

class Criterion;

class CinemaCommands
{
private:
    CinemaData& data_;

public:
    explicit CinemaCommands(CinemaData& data);

    void add_session(const Session& session);
    void update_session(const Session& session);
    void remove_session(int id);

    void add_pass(std::unique_ptr<Pass> pass);
    void update_pass(std::unique_ptr<Pass> pass);
    void remove_pass(int id);

    void add_visit(const Visit& visit);
    void update_visit(const Visit& visit);
    void remove_visit(int id);
    
    void remove_passes(const Criterion& criterion);
};