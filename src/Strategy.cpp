#include "Strategy.h"

#include <algorithm>
#include <stdexcept>

// Стратегія максимального значення параметрів
double MaximumPriorityStrategy::calculate(
    const PriorityParameters& parameters
) const {
    return std::max({
        parameters.importance,
        parameters.duration,
        parameters.waitingTime
    });
}

std::string MaximumPriorityStrategy::name() const {
    return "Maximum of normalized parameters";
}

// Стратегія зваженої суми
double WeightedSumStrategy::calculate(
    const PriorityParameters& parameters
) const {
    return 0.5 * parameters.importance
         + 0.3 * parameters.duration
         + 0.2 * parameters.waitingTime;
}

std::string WeightedSumStrategy::name() const {
    return "Weighted sum";
}

// Стратегія нормалізованої зваженої суми
double NormalizedWeightedStrategy::calculate(
    const PriorityParameters& parameters
) const {
    const double total =
        parameters.importance
        + parameters.duration
        + parameters.waitingTime;

    if (total == 0.0) {
        return 0.0;
    }

    return (
        0.5 * parameters.importance
        + 0.3 * parameters.duration
        + 0.2 * parameters.waitingTime
    ) / total;
}

std::string NormalizedWeightedStrategy::name() const {
    return "Normalized weighted sum";
}

// Контекст для роботи зі стратегіями
PriorityCalculator::PriorityCalculator(
    std::unique_ptr<IPriorityStrategy> strategy
) {
    setStrategy(std::move(strategy));
}

void PriorityCalculator::setStrategy(
    std::unique_ptr<IPriorityStrategy> strategy
) {
    if (!strategy) {
        throw std::invalid_argument(
            "Priority strategy cannot be null"
        );
    }

    strategy_ = std::move(strategy);
}

double PriorityCalculator::calculate(
    const PriorityParameters& parameters
) const {
    return strategy_->calculate(parameters);
}

std::string PriorityCalculator::strategyName() const {
    return strategy_->name();
}
