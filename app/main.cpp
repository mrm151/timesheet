#include <iostream>
#include <optional>
#include <unistd.h>
#include <memory>

#include "Timer.hpp"
#include "Session.hpp"

// volatile uint64_t total_time = 0;

using namespace Timesheet;
using namespace Timers;

// void process_timer(void* args)
// {
//     (void)args;

//     total_time += 1E6;
//     std::cout << "Time: " << total_time << std::endl;
// }

int main(void)
{
    auto opt = CreateSession(std::make_unique<Timer>(TimerType::TIMER_MONOTONIC));
    if (!opt.has_value())
    {
        std::cout << "Invalid session" << std::endl;
        return -1;
    }

    Session& session = opt.value();

    session.Start();
    sleep(5);
    session.Stop();
}