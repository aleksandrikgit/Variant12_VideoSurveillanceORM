#pragma once

#include <memory>
#include <string>
#include <vector>

// Інтерфейс спостерігача
class IEventObserver {
public:
    virtual ~IEventObserver() = default;

    virtual void update(
        const std::string& eventType,
        const std::string& description
    ) = 0;
};

// Спостерігач для виведення повідомлень у консоль
class ConsoleObserver : public IEventObserver {
public:
    void update(
        const std::string& eventType,
        const std::string& description
    ) override;
};

// Спостерігач безпеки
class SecurityObserver : public IEventObserver {
public:
    void update(
        const std::string& eventType,
        const std::string& description
    ) override;
};

// Спостерігач для журналювання
class LoggingObserver : public IEventObserver {
public:
    void update(
        const std::string& eventType,
        const std::string& description
    ) override;
};

// Система сповіщення про події
class EventNotifier {
public:
    void subscribe(
        std::shared_ptr<IEventObserver> observer
    );

    void unsubscribe(
        const std::shared_ptr<IEventObserver>& observer
    );

    void notify(
        const std::string& eventType,
        const std::string& description
    );

private:
    std::vector<std::shared_ptr<IEventObserver>> observers_;
};
