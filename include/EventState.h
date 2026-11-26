#pragma once
#include "EventState.h"
#include <memory>
#include <string>

class EventContext;

class IEventState {
public:
    virtual ~IEventState() = default;

    virtual std::string name() const = 0;

    virtual void verify(EventContext& event) = 0;
    virtual void process(EventContext& event) = 0;
    virtual void reject(EventContext& event) = 0;
};

class EventContext {
public:
    EventContext();

    void verify();
    void process();
    void reject();

    std::string currentState() const;

private:
    std::unique_ptr<IEventState> state_;

    void setState(std::unique_ptr<IEventState> state);

    friend class RegisteredState;
    friend class VerifiedState;
    friend class ProcessedState;
    friend class RejectedState;
};