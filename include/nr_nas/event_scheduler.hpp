#pragma once

#include <cstdint>
#include <functional>
#include <memory>
#include <queue>
#include <vector>

namespace nr_nas {

using SimTime = std::uint64_t;
using EventId = std::uint64_t;

class EventScheduler {
public:
    EventId schedule(SimTime at, std::function<void()> callback);
    bool cancel(EventId id);
    void run_until(SimTime limit);
    [[nodiscard]] SimTime now() const noexcept { return now_; }

private:
    struct Event {
        SimTime at;
        EventId id;
        std::function<void()> callback;
        bool cancelled{false};
    };
    struct Earlier {
        bool operator()(const Event* lhs, const Event* rhs) const noexcept {
            if (lhs->at != rhs->at) return lhs->at > rhs->at;
            return lhs->id > rhs->id;
        }
    };

    SimTime now_{0};
    EventId next_id_{1};
    std::priority_queue<Event*, std::vector<Event*>, Earlier> queue_;
    std::vector<std::unique_ptr<Event>> storage_;
};

} // namespace nr_nas
