#pragma once

#include "nr_nas/transport.hpp"

#include <cstdint>
#include <string>

namespace nr_nas {

enum class EntityRole : std::uint8_t { Ue, Amf };

class NasEntity {
public:
    NasEntity(EntityRole role, SimulatedTransport& transport);
    void send(NasProcedure procedure, std::vector<std::uint8_t> payload);
    void receive(const NasMessage& message);
    [[nodiscard]] std::uint64_t received_count() const noexcept { return received_count_; }
    [[nodiscard]] const std::string& last_event() const noexcept { return last_event_; }

private:
    EntityRole role_;
    SimulatedTransport& transport_;
    std::uint64_t next_id_{1};
    std::uint64_t received_count_{0};
    std::string last_event_;
};

} // namespace nr_nas
