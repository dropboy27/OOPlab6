#include "menu.h"

int main()
{
    CinemaData data;
    CinemaCommands commands(data);
    CinemaQueries queries(data);
    run_menu(commands, queries);
}
