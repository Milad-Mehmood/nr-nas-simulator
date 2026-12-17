#include "nr_nas/entity.hpp"

namespace nr_nas {

NasEntity::NasEntity(EntityRole role, SimulatedTransport& transport)
    : role_(role), transport_(transport) {}

void NasEntity::send(NasProcedure procedure, std::vector<std::uint8_t> payload) {
    NasMessage message;
    message.id = next_id_++;
    message.direction = role_ == EntityRole::Ue ? NasDirection::Uplink : NasDirection::Downlink;
    message.procedure = procedure;
    message.payload = std::move(payload);
    transport_.send(std::move(message));
}

void NasEntity::receive(const NasMessage& message) {
    ++received_count_;
    last_event_ = message.direction == NasDirection::Uplink ? "uplink message" : "downlink message";
}

} // namespace nr_nas
