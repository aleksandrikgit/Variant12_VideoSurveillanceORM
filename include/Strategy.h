#pragma once

#include <memory>
#include <string>

struct PriorityParameters {
    double importance;
    double duration;
    double waitingTime;
};

class IPriorityStrategy {
public:
    virtual ~IPriorityStrategy() = default;

    virtual double calculate(
        const PriorityParameters& parameters
    ) const = 0;

    virtual std::string name() const = 0;
};

class MaximumPriorityStrategy : public IPriorityStrategy {
public:
    double calculate(
        const PriorityParameters& parameters
    ) const override;

    std::string name() const override;
};

class WeightedSumStrategy : public IPriorityStrategy {
public:
    double calculate(
        const PriorityParameters& parameters
    ) const override;

    std::string name() const override;
};

class NormalizedWeightedStrategy : public IPriorityStrategy {
public:
    double calculate(
        const PriorityParameters& parameters
    ) const override;

    std::string name() const override;
};

class PriorityCalculator {
public:
    explicit PriorityCalculator(
        std::unique_ptr<IPriorityStrategy> strategy
    );

    void setStrategy(
        std::unique_ptr<IPriorityStrategy> strategy
    );

    double calculate(
        const PriorityParameters& parameters
    ) const;

    std::string strategyName() const;

private:
    std::unique_ptr<IPriorityStrategy> strategy_;
};
