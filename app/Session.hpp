#include <time.h>
#include <utility>
#include <memory>

#include "ITimer.hpp"


namespace Timesheet
{
    using TimeDescriptor = struct tm;
    using namespace Timers;

    class Session
    {
        public:
            Session(std::unique_ptr<Timers::ITimer>);
            void Start(void);
            void Stop(void);
            std::pair<TimeDescriptor, TimeDescriptor> GetStartStopTimes(void);
            TimeDescriptor GetDuration(void);

        private:
            void ProcessTimer([[maybe_unused]] void*);

            Timers::ITimer m_timer;
            TimeDescriptor m_start_time;
            TimeDescriptor m_stop_time;
            bool m_valid;
            uint64_t m_time_elapsed;     /* Time elapsed. Even for 1s interval
                                                the time increment is in nanoseconds
                                                so we need a large data type to store
                                                this. */
    };
} // Timesheet