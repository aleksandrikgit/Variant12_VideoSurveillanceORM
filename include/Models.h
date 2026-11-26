#pragma once
#include <string>

// Основна сутність: камера відеоспостереження.
struct Camera {
    int id = 0;
    std::string name;
    std::string location;
    std::string ipAddress;
    std::string status;
};

// Залежна сутність: подія, зареєстрована конкретною камерою.
struct Event {
    int id = 0;
    int cameraId = 0;             // Зовнішній ключ на Camera::id
    std::string eventType;
    std::string eventTime;
    std::string description;
    double confidence = 0.0;      // Числове поле для AVG
};