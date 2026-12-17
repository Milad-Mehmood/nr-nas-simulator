#pragma once

#include "nr_nas/event_scheduler.hpp"

#include <cstdint>
#include <functional>
#include <random>
#include <vector>

namespace nr_nas {

enum class NasDirection : std::uint8_t { Uplink, Downlink };
enum class NasProcedure : std::uint8_t { Registration, Authentication, SecurityMode, PduSession };

struct NasMessage {
    std::uint64_t id{0};
    NasDirection direction{NasDirection::Uplink};
    NasProcedure procedure{NasProcedure::Registration};
    std::vector<std::uint8_t> payload;
};

struct ChannelConfig {
    SimTime delay{1000};
    double loss_probability{0.0};
    double duplicate_probability{0.0};
    std::uint32_t seed{1};
};

class SimulatedTransport {
public:
    using Receiver = std::function<void(const NasMessage&)>;

    SimulatedTransport(EventScheduler& scheduler, ChannelConfig config);
    void set_uplink_receiver(Receiver receiver) { uplink_receiver_ = std::move(receiver); }
    void set_downlink_receiver(Receiver receiver) { downlink_receiver_ = std::move(receiver); }
    void send(NasMessage message);

private:
    void deliver(NasMessage message);
    bool chance(double probability);

    EventScheduler& scheduler_;
    ChannelConfig config_;
    std::mt19937 rng_;
    Receiver uplink_receiver_;
    Receiver downlink_receiver_;
};

} // namespace nr_nas
