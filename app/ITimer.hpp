#pragma once

#include <stdint.h>
#include <functional>


namespace Timesheet
{
    namespace Timers
    {
        using TimerCallback = std::function<void(void*)>;

        enum TimerType
        {
            TIMER_MONOTONIC = CLOCK_MONOTONIC,
        };

        class ITimer
        {
            public:
                virtual void Start(const uint32_t&, const uint32_t&) = 0;
                virtual void Stop(void) = 0;
                virtual void RegisterHandler(TimerCallback) = 0;
                virtual bool IsValid(void) const = 0;

                virtual ~ITimer() = default;
        };
    } //Timers
} //Timesheet