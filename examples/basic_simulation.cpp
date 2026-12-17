#include "nr_nas/entity.hpp"

#include <iostream>

int main() {
    nr_nas::EventScheduler scheduler;
    nr_nas::SimulatedTransport transport(scheduler, {.delay = 1000, .seed = 7});
    nr_nas::NasEntity ue(nr_nas::EntityRole::Ue, transport);
    nr_nas::NasEntity amf(nr_nas::EntityRole::Amf, transport);

    transport.set_uplink_receiver([&amf](const nr_nas::NasMessage& message) { amf.receive(message); });
    transport.set_downlink_receiver([&ue](const nr_nas::NasMessage& message) { ue.receive(message); });

    ue.send(nr_nas::NasProcedure::Registration, {0x01, 0x02});
    scheduler.run_until(1000);

    std::cout << "UE received: " << ue.received_count() << "\n"
              << "AMF received: " << amf.received_count() << "\n";
}
