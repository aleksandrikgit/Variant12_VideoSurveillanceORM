
#include "EventState.h"
#include <stdexcept>

// Стан зареєстрованої події
class RegisteredState : public IEventState {
public:
    std::string name() const override {
        return "Registered";
    }

    void verify(EventContext& event) override;
    void process(EventContext&) override {
        throw std::logic_error(
            "Cannot process an unverified event"
        );
    }

    void reject(EventContext& event) override;
};

// Стан перевіреної події
class VerifiedState : public IEventState {
public:
    std::string name() const override {
        return "Verified";
    }

    void verify(EventContext&) override {
        throw std::logic_error("Event is already verified");
    }

    void process(EventContext& event) override;
    void reject(EventContext& event) override;
};

// Стан обробленої події
class ProcessedState : public IEventState {
public:
    std::string name() const override {
        return "Processed";
    }

    void verify(EventContext&) override {
        throw std::logic_error("Event is already processed");
    }

    void process(EventContext&) override {
        throw std::logic_error("Event is already processed");
    }

    void reject(EventContext&) override {
        throw std::logic_error("Processed event cannot be rejected");
    }
};

// Стан відхиленої події
class RejectedState : public IEventState {
public:
    std::string name() const override {
        return "Rejected";
    }

    void verify(EventContext&) override {
        throw std::logic_error("Rejected event cannot be verified");
    }

    void process(EventContext&) override {
        throw std::logic_error("Rejected event cannot be processed");
    }

    void reject(EventContext&) override {
        throw std::logic_error("Event is already rejected");
    }
};

// Реалізація переходів
void RegisteredState::verify(EventContext& event) {
    event.setState(std::make_unique<VerifiedState>());
}

void RegisteredState::reject(EventContext& event) {
    event.setState(std::make_unique<RejectedState>());
}

void VerifiedState::process(EventContext& event) {
    event.setState(std::make_unique<ProcessedState>());
}

void VerifiedState::reject(EventContext& event) {
    event.setState(std::make_unique<RejectedState>());
}

// Контекст події
EventContext::EventContext()
    : state_(std::make_unique<RegisteredState>()) {
}

void EventContext::setState(std::unique_ptr<IEventState> state) {
    state_ = std::move(state);
}

void EventContext::verify() {
    state_->verify(*this);
}

void EventContext::process() {
    state_->process(*this);
}

void EventContext::reject() {
    state_->reject(*this);
}

std::string EventContext::currentState() const {
    return state_->name();
}
