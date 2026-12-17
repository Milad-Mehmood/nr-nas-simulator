#include "nr_nas/event_scheduler.hpp"

#include <stdexcept>
#include <memory>
#include <vector>

namespace nr_nas {

EventId EventScheduler::schedule(SimTime at, std::function<void()> callback) {
    if (at < now_) throw std::invalid_argument("event cannot be scheduled in the past");
    if (!callback) throw std::invalid_argument("event callback cannot be empty");
    auto event = std::make_unique<Event>(Event{at, next_id_++, std::move(callback), false});
    auto* raw = event.get();
    storage_.push_back(std::move(event));
    queue_.push(raw);
    return raw->id;
}

bool EventScheduler::cancel(EventId id) {
    for (auto& event : storage_) {
        if (event->id == id && !event->cancelled) {
            event->cancelled = true;
            return true;
        }
    }
    return false;
}

void EventScheduler::run_until(SimTime limit) {
    if (limit < now_) throw std::invalid_argument("run limit cannot move time backwards");
    while (!queue_.empty() && queue_.top()->at <= limit) {
        Event* event = queue_.top();
        queue_.pop();
        if (event->cancelled) continue;
        now_ = event->at;
        event->callback();
    }
    now_ = limit;
}

} // namespace nr_nas
