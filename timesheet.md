# Timesheet
An application to record time to put into a timesheet.

This project is largely for learning purposes. So, I have tried as much as possible to use AI only as a tool to learn.

## Design

```mermaid
classDiagram
    class ITimer{
        +Start(const uint32&, const uint32&) void
        +Stop() void
    }
```