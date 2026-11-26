#pragma once

#include <memory>
#include <string>

// Базовий клас події
class SurveillanceEvent {
public:
    virtual ~SurveillanceEvent() = default;

    virtual std::string type() const = 0;
    virtual std::string description() const = 0;

    void display() const;
};

// Подія виявлення руху
class MotionEvent : public SurveillanceEvent {
public:
    std::string type() const override;
    std::string description() const override;
};

// Подія виявлення людини
class PersonEvent : public SurveillanceEvent {
public:
    std::string type() const override;
    std::string description() const override;
};

// Подія виявлення пожежі
class FireEvent : public SurveillanceEvent {
public:
    std::string type() const override;
    std::string description() const override;
};

// Базовий клас фабрики
class EventFactory {
public:
    virtual ~EventFactory() = default;

    virtual std::unique_ptr<SurveillanceEvent> createEvent() const = 0;
};

// Фабрика подій руху
class MotionEventFactory : public EventFactory {
public:
    std::unique_ptr<SurveillanceEvent> createEvent() const override;
};

// Фабрика подій виявлення людини
class PersonEventFactory : public EventFactory {
public:
    std::unique_ptr<SurveillanceEvent> createEvent() const override;
};

// Фабрика подій пожежі
class FireEventFactory : public EventFactory {
public:
    std::unique_ptr<SurveillanceEvent> createEvent() const override;
};
