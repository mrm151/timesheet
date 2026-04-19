#include <iostream>

#include "Timer.hpp"

volatile uint64_t total_time = 0;

using namespace Timesheet;
using namespace Timers;

void process_timer(void* args)
{
    (void)args;

    total_time += 1E6;
    std::cout << "Time: " << total_time << std::endl;
}

int main(void)
{
    std::unique_ptr<Timers::Timer> t = std::make_unique<Timers::Timer>(Timers::TimerType::TIMER_MONOTONIC);
    t->RegisterHandler(&process_timer);
    t->Start(1, 0);
    while (1)
    {
        if (total_time >= 5000000U)
        {
            t->Stop();
            return 0;
        }
    }
}