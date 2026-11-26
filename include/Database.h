#pragma once
#include <stdexcept>
#include <sqlite3.h>
#include <sqlite_orm/sqlite_orm.h>
#include "Models.h"

inline auto createStorage(const std::string& filename) {
    using namespace sqlite_orm;

    auto storage = make_storage(
        filename,
        make_table(
            "Camera",
            make_column("id", &Camera::id, primary_key().autoincrement()),
            make_column("name", &Camera::name, not_null()),
            make_column("location", &Camera::location, not_null()),
            make_column("ip_address", &Camera::ipAddress, not_null()),
            make_column("status", &Camera::status, not_null())
        ),
        make_table(
            "Event",
            make_column("id", &Event::id, primary_key().autoincrement()),
            make_column("camera_id", &Event::cameraId, not_null()),
            make_column("event_type", &Event::eventType, not_null()),
            make_column("event_time", &Event::eventTime, not_null()),
            make_column("description", &Event::description, not_null()),
            make_column("confidence", &Event::confidence),
            foreign_key(&Event::cameraId).references(&Camera::id)
        )
    );

    // SQLite перевіряє зовнішні ключі окремо для кожного з'єднання.
    storage.on_open = [](sqlite3* db) {
        char* error = nullptr;
        const int rc = sqlite3_exec(db, "PRAGMA foreign_keys = ON;",
                                    nullptr, nullptr, &error);
        if (rc != SQLITE_OK) {
            std::string message = error ? error : "Cannot enable foreign keys";
            sqlite3_free(error);
            throw std::runtime_error(message);
        }
    };
    return storage;
}

using Storage = decltype(createStorage(""));