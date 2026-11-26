#include "Observer.h"

#include <algorithm>
#include <iostream>
#include <stdexcept>

// Виведення повідомлення в консоль
void ConsoleObserver::update(
    const std::string& eventType,
    const std::string& description
) {
    std::cout << "[CONSOLE] Event: " << eventType
              << " | " << description << '\n';
}

// Перевірка небезпечних подій
void SecurityObserver::update(
    const std::string& eventType,
    const std::string& description
) {
    if (eventType == "Fire" ||
        eventType == "Unknown" ||
        eventType == "Intrusion") {
        std::cout << "[SECURITY ALERT] "
                  << eventType << ": "
                  << description << '\n';
    }
}

// Запис повідомлення в журнал
void LoggingObserver::update(
    const std::string& eventType,
    const std::string& description
) {
    std::cout << "[LOG] Recorded event: "
              << eventType << " | "
              << description << '\n';
}

// Додавання спостерігача
void EventNotifier::subscribe(
    std::shared_ptr<IEventObserver> observer
) {
    if (!observer) {
        throw std::invalid_argument(
            "Observer cannot be null"
        );
    }

    auto it = std::find(
        observers_.begin(),
        observers_.end(),
        observer
    );

    if (it == observers_.end()) {
        observers_.push_back(std::move(observer));
    }
}

// Видалення спостерігача
void EventNotifier::unsubscribe(
    const std::shared_ptr<IEventObserver>& observer
) {
    observers_.erase(
        std::remove(
            observers_.begin(),
            observers_.end(),
            observer
        ),
        observers_.end()
    );
}

// Повідомлення всіх підписаних спостерігачів
void EventNotifier::notify(
    const std::string& eventType,
    const std::string& description
) {
    for (const auto& observer : observers_) {
        observer->update(eventType, description);
    }
}
