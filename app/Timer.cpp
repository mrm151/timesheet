#include <iostream>

#include "Timer.hpp"

namespace Timesheet
{
    namespace Timers
    {
        Timer::Timer(TimerType clock_id):
            m_timer(-1),
            m_running(false),
            m_cb(nullptr)
        {
            m_timer = timerfd_create(static_cast<int>(clock_id), 0);
            if (m_timer == -1)
            {
                m_valid = false;
            }
            else
            {
                m_valid = true;
            }
        }

        Timer::~Timer()
        {
            if (m_running) Stop();
            if (m_timer != -1) close(m_timer);
        }

        void Timer::Start(const uint32_t& interval_s, const uint32_t& interval_ns)
        {
            struct itimerspec interval = {
                .it_interval = {interval_s, interval_ns},
                .it_value = {interval_s, interval_ns}
            };

            timerfd_settime(m_timer, 0, &interval, NULL);

            m_process = std::thread(HandleTimer, this);
        }

        void Timer::Stop()
        {
            m_running = false;
            std::cout << "Trying to stop thread..." << std::endl;
            if (m_process.joinable())
            {
                std::cout << "Joining..." << std::endl;
                m_process.join();
            }

            if (m_timer != -1)
            {
                struct itimerspec interval = {0};
                timerfd_settime(m_timer, 0, &interval, NULL);
            }
        }


        void Timer::HandleTimer(Timer* timer)
        {
            timer->SetRunning(true);
            uint64_t int_count = 0;
            size_t size;

            TimerCallback cb = timer->GetHandler();

            while (timer->IsRunning())
            {
                // Process the timer FD
                // If we get errors then stop
                // Otherwise execute the user
                // configured cb as normal
                size = read(timer->GetTimer(), &int_count, sizeof(uint64_t));   // blocking call

                if (size == -1)
                {
                    timer->SetRunning(false);
                }
                else
                {
                    cb(NULL);
                }
            }
        }
    } //Timers
} //Timesheet