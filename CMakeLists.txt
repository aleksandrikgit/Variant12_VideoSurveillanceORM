cmake_minimum_required(VERSION 3.21)
project(Variant12_VideoSurveillanceORM LANGUAGES CXX)

set(CMAKE_CXX_STANDARD 20)
set(CMAKE_CXX_STANDARD_REQUIRED ON)
set(CMAKE_CXX_EXTENSIONS OFF)

find_package(SqliteOrm CONFIG REQUIRED)
find_package(unofficial-sqlite3 CONFIG REQUIRED)

add_executable(VideoSurveillanceORM
    src/main.cpp
    src/CameraRepository.cpp
    src/RawSQLite.cpp
    src/EventState.cpp
    src/Strategy.cpp
    src/Observer.cpp
    src/Factory.cpp
)

target_include_directories(VideoSurveillanceORM PRIVATE
    ${CMAKE_CURRENT_SOURCE_DIR}/include
)

target_link_libraries(VideoSurveillanceORM PRIVATE
    sqlite_orm::sqlite_orm
    unofficial::sqlite3::sqlite3
)


