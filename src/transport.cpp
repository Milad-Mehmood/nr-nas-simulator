#include "nr_nas/transport.hpp"

#include <stdexcept>

namespace nr_nas {

SimulatedTransport::SimulatedTransport(EventScheduler& scheduler, ChannelConfig config)
    : scheduler_(scheduler), config_(config), rng_(config.seed) {
    if (config_.loss_probability < 0.0 || config_.loss_probability > 1.0 ||
        config_.duplicate_probability < 0.0 || config_.duplicate_probability > 1.0) {
        throw std::invalid_argument("channel probabilities must be between zero and one");
    }
}

bool SimulatedTransport::chance(double probability) {
    std::bernoulli_distribution distribution(probability);
    return distribution(rng_);
}

void SimulatedTransport::send(NasMessage message) {
    if (chance(config_.loss_probability)) return;
    scheduler_.schedule(scheduler_.now() + config_.delay,
                        [this, message] { deliver(message); });
    if (chance(config_.duplicate_probability)) {
        scheduler_.schedule(scheduler_.now() + config_.delay,
                            [this, message] { deliver(message); });
    }
}

void SimulatedTransport::deliver(NasMessage message) {
    auto& receiver = message.direction == NasDirection::Uplink
        ? uplink_receiver_ : downlink_receiver_;
    if (receiver) receiver(message);
}

} // namespace nr_nas
