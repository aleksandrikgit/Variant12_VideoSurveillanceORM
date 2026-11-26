#include "RawSQLite.h"
#include <sqlite3.h>
#include <iostream>
#include <stdexcept>
#include <string>

namespace {
void check(int rc, sqlite3* db, const char* operation) {
    if (rc != SQLITE_OK && rc != SQLITE_DONE && rc != SQLITE_ROW) {
        throw std::runtime_error(std::string(operation) + ": " + sqlite3_errmsg(db));
    }
}
}

void runRawSQLiteDemo() {
    std::cout << "\n=== SQLITE C API COMPARISON ===\n";
    sqlite3* db = nullptr;
    check(sqlite3_open("raw_camera_demo.db", &db), db, "Open database");

    const char* createSql =
        "CREATE TABLE IF NOT EXISTS CameraRaw ("
        "id INTEGER PRIMARY KEY AUTOINCREMENT,"
        "name TEXT NOT NULL, location TEXT NOT NULL,"
        "ip_address TEXT NOT NULL, status TEXT NOT NULL);";
    char* error = nullptr;
    int rc = sqlite3_exec(db, createSql, nullptr, nullptr, &error);
    if (rc != SQLITE_OK) {
        std::string message = error ? error : "Create table failed";
        sqlite3_free(error);
        sqlite3_close(db);
        throw std::runtime_error(message);
    }

    sqlite3_stmt* insertStmt = nullptr;
    const char* insertSql =
        "INSERT INTO CameraRaw(name, location, ip_address, status) VALUES(?, ?, ?, ?);";
    check(sqlite3_prepare_v2(db, insertSql, -1, &insertStmt, nullptr), db, "Prepare INSERT");
    sqlite3_bind_text(insertStmt, 1, "Raw API Camera", -1, SQLITE_STATIC);
    sqlite3_bind_text(insertStmt, 2, "Entrance", -1, SQLITE_STATIC);
    sqlite3_bind_text(insertStmt, 3, "192.168.1.200", -1, SQLITE_STATIC);
    sqlite3_bind_text(insertStmt, 4, "active", -1, SQLITE_STATIC);
    check(sqlite3_step(insertStmt), db, "Execute INSERT");
    const int id = static_cast<int>(sqlite3_last_insert_rowid(db));
    sqlite3_finalize(insertStmt);

    sqlite3_stmt* selectStmt = nullptr;
    const char* selectSql =
        "SELECT id, name, location, ip_address, status FROM CameraRaw WHERE id = ?;";
    check(sqlite3_prepare_v2(db, selectSql, -1, &selectStmt, nullptr), db, "Prepare SELECT");
    sqlite3_bind_int(selectStmt, 1, id);

    rc = sqlite3_step(selectStmt);
    if (rc == SQLITE_ROW) {
        std::cout << "Inserted and selected camera using SQLite C API:\n"
                  << "ID: " << sqlite3_column_int(selectStmt, 0) << '\n'
                  << "Name: " << reinterpret_cast<const char*>(sqlite3_column_text(selectStmt, 1)) << '\n'
                  << "Location: " << reinterpret_cast<const char*>(sqlite3_column_text(selectStmt, 2)) << '\n'
                  << "IP: " << reinterpret_cast<const char*>(sqlite3_column_text(selectStmt, 3)) << '\n'
                  << "Status: " << reinterpret_cast<const char*>(sqlite3_column_text(selectStmt, 4)) << '\n';
    }
    sqlite3_finalize(selectStmt);
    sqlite3_close(db);
}