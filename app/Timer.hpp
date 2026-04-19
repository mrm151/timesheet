#pragma once

#include <stdint.h>
#include <stdio.h>
#include <stdlib.h>
#include <unistd.h>
#include <thread>
#include <sys/timerfd.h>

#include "ITimer.hpp"

namespace Timesheet
{
    namespace Timers
    {
        using timer_obj_t = int;

        class Timer: public ITimer
        {
            public:
                Timer(TimerType clock_id=TimerType::TIMER_MONOTONIC);
                ~Timer();
                void Start(const uint32_t&, const uint32_t&) override;
                void Stop() override;
                inline void RegisterHandler(TimerCallback cb) override { if (cb) m_cb = cb; }

                inline TimerCallback GetHandler(void) const { return m_cb; }
                inline bool IsRunning(void) const { return m_running; }
                inline void SetRunning(bool running) { m_running = running; }
                inline bool IsValid(void) const { return m_valid; }
                inline timer_obj_t GetTimer(void) const {return m_timer; };
                // Remove copy constructor and assignment
                // Timers should be unique
                Timer(const Timer&) = delete;
                Timer& operator=(const Timer&) = delete;

            private:
                static void HandleTimer(Timer* timer);

                timer_obj_t m_timer;
                TimerCallback m_cb;
                bool m_running;
                bool m_valid;
                std::thread m_process;
        };
    } //Timers
} //Timesheet

