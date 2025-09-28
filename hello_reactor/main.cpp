#include "ace/Reactor.h"
#include "ace/Event_Handler.h"
#include "ace/OS_NS_unistd.h"
#include <iostream>

// A simple event handler for timer events
class MyHandler : public ACE_Event_Handler {
public:
    int handle_timeout(const ACE_Time_Value& current_time, const void*) override {
        std::cout << "Timer event at " << current_time.sec() << " seconds\n";
        return 0;
    }
};

int main() {
    MyHandler handler;

    // Schedule timer: first after 1 second, then every 2 seconds
    ACE_Reactor::instance()->schedule_timer(
        &handler,          // event handler
        0,                 // act (asynchronous completion token, unused here)
        ACE_Time_Value(1), // delay before first event
        ACE_Time_Value(2)  // interval between events
    );

    // Event loop
    ACE_Reactor::instance()->run_reactor_event_loop();

    return 0;
}
