#include "nr_nas/entity.hpp"

#include <cassert>
#include <stdexcept>
#include <vector>

int main() {
    nr_nas::EventScheduler scheduler;
    std::vector<int> order;
    scheduler.schedule(10, [&] { order.push_back(1); });
    const auto cancelled = scheduler.schedule(10, [&] { order.push_back(99); });
    scheduler.schedule(10, [&] { order.push_back(2); });
    assert(scheduler.cancel(cancelled));
    scheduler.run_until(10);
    assert((order == std::vector<int>{1, 2}));
    assert(scheduler.now() == 10);

    bool moved_backwards = false;
    try { scheduler.run_until(9); } catch (const std::invalid_argument&) { moved_backwards = true; }
    assert(moved_backwards);

    nr_nas::SimulatedTransport transport(scheduler, {.delay = 5, .seed = 3});
    nr_nas::NasEntity ue(nr_nas::EntityRole::Ue, transport);
    nr_nas::NasEntity amf(nr_nas::EntityRole::Amf, transport);
    transport.set_uplink_receiver([&amf](const auto& message) { amf.receive(message); });
    transport.set_downlink_receiver([&ue](const auto& message) { ue.receive(message); });
    ue.send(nr_nas::NasProcedure::Registration, {1, 2, 3});
    scheduler.run_until(15);
    assert(amf.received_count() == 1);
    assert(ue.received_count() == 0);
}
