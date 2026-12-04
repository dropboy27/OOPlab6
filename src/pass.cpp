#include "pass.h"

Pass::Pass(int id, int price, std::chrono::sys_days start_date): id_{id}, price_{price},start_date_{start_date}{}   

std::chrono::sys_days Pass::get_start_date() const{
    return start_date_;
}

MonthlyPass::MonthlyPass(int id, int price, std::chrono::sys_days start_date):Pass(id, price, start_date){}