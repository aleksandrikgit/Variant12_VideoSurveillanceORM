#include "Factory.h"

#include <iostream>

// Виведення інформації про подію
void SurveillanceEvent::display() const {
    std::cout << "Event type: " << type()
              << " | Description: " << description() << '\n';
}

// Реалізація події руху
std::string MotionEvent::type() const {
    return "Motion";
}

std::string MotionEvent::description() const {
    return "Movement detected by surveillance camera";
}

// Реалізація події виявлення людини
std::string PersonEvent::type() const {
    return "Person";
}

std::string PersonEvent::description() const {
    return "Person detected by surveillance camera";
}

// Реалізація події пожежі
std::string FireEvent::type() const {
    return "Fire";
}

std::string FireEvent::description() const {
    return "Possible fire detected by surveillance camera";
}

// Фабрика подій руху
std::unique_ptr<SurveillanceEvent>
MotionEventFactory::createEvent() const {
    return std::make_unique<MotionEvent>();
}

// Фабрика подій виявлення людини
std::unique_ptr<SurveillanceEvent>
PersonEventFactory::createEvent() const {
    return std::make_unique<PersonEvent>();
}

// Фабрика подій пожежі
std::unique_ptr<SurveillanceEvent>
FireEventFactory::createEvent() const {
    return std::make_unique<FireEvent>();
}
