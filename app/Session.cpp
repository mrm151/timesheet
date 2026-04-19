#include <iostream>
#include <memory>
#include <utility>
#include <optional>

#include "Session.hpp"

namespace Timesheet
{
    using namespace Timers;

    Session::Session(std::unique_ptr<Timers::ITimer> timer):
        m_timer(std::move(timer))
    {
        // If we fail to get a timer, invalidate the session
        if (not m_timer->IsValid()) m_valid = false;
        else
        {
            m_timer->RegisterHandler([this](void *) {
                this->ProcessTimer(nullptr);
            });
            m_valid = true;
        }
    }

    void Session::Start(void)
    {
        if (!m_valid) return;

        // Record when the session starts
        time_t raw = time(NULL);
        m_start_time = *( localtime(&raw) );    // TODO convert this to cpp style dereference)

        // Only need a resolution of 1s for this application
        m_timer->Start(1, 0);
    }

    void Session::Stop(void)
    {
        if (!m_valid) return;

        // Record when the session ends
        time_t raw = time(NULL);
        m_stop_time = *( localtime(&raw) ); // TODO convert this to cpp style dereference)

        m_timer->Stop();
    }

    std::pair<TimeDescriptor, TimeDescriptor> Session::GetStartStopTimes(void) const
    {
        return std::make_pair(m_start_time, m_stop_time);
    }

    TimeDescriptor Session::GetDuration(void) const
    {
        TimeDescriptor duration = {0};
        duration.tm_hour = m_stop_time.tm_hour - m_start_time.tm_hour;
        duration.tm_min = m_stop_time.tm_min - m_start_time.tm_min;
        duration.tm_sec = m_stop_time.tm_sec - m_start_time.tm_sec;
        return duration;
    }

    void Session::ProcessTimer([[maybe_unused]] void* args)
    {
        static_cast<void>(args);

        m_time_elapsed += 1E6;
        std::cout << "Time: " << m_time_elapsed << std::endl;
    }

    std::optional<Session> CreateSession(std::unique_ptr<Timers::ITimer> timer)
    {
        Session session(std::move(timer));
        if (session.IsValid()) return session;
        return std::nullopt;
    }
} //Timesheet