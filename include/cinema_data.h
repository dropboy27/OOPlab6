#pragma once

#include <map>
#include <memory>

#include "pass.h"
#include "session.h"
#include "visit.h"

struct CinemaData
{
    std::map<int, Session> sessions;
    std::map<int, std::unique_ptr<Pass>> passes;
    std::map<int, Visit> visits;
};
