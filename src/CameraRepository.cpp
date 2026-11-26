#include "CameraRepository.h"
#include <stdexcept>

SQLiteCameraRepository::SQLiteCameraRepository(const std::string& filename)
    : storage_(createStorage(filename)) {
    storage_.sync_schema();
}

int SQLiteCameraRepository::add(const Camera& camera) {
    Camera copy = camera;
    copy.id = 0;
    return static_cast<int>(storage_.insert(copy));
}

std::optional<Camera> SQLiteCameraRepository::findById(int id) const {
    return storage_.get_optional<Camera>(id);
}

std::vector<Camera> SQLiteCameraRepository::findAll() const {
    return storage_.get_all<Camera>();
}

void SQLiteCameraRepository::update(const Camera& camera) {
    if (!storage_.get_optional<Camera>(camera.id)) {
        throw std::runtime_error("Camera not found");
    }
    storage_.update(camera);
}

void SQLiteCameraRepository::remove(int id) {
    if (!storage_.get_optional<Camera>(id)) {
        throw std::runtime_error("Camera not found");
    }
    storage_.remove<Camera>(id);
}