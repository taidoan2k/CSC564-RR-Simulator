#ifndef EVENT_H
#define EVENT_H

enum class EventType {
    ARRIVAL,
    DISPATCH_COMPLETE,
    TIME_SLICE_END,
    PROCESS_COMPLETE
};

struct Event {
    long long time;
    EventType type;
    int processId;
};

#endif