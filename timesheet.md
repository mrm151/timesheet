# Timesheet
An application to record time to put into a timesheet.

## Design

```mermaid
classDiagram
    class ITimer{
        +Start(const uint32&, const uint32&) void
        +Stop() void
    }
```