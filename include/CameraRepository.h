#pragma once
#include "Database.h"
#include <optional>
#include <vector>

class ICameraRepository {
public:
    virtual ~ICameraRepository() = default;
    virtual int add(const Camera& camera) = 0;
    virtual std::optional<Camera> findById(int id) const = 0;
    virtual std::vector<Camera> findAll() const = 0;
    virtual void update(const Camera& camera) = 0;
    virtual void remove(int id) = 0;
};

class SQLiteCameraRepository final : public ICameraRepository {
public:
    explicit SQLiteCameraRepository(const std::string& filename);
    int add(const Camera& camera) override;
    std::optional<Camera> findById(int id) const override;
    std::vector<Camera> findAll() const override;
    void update(const Camera& camera) override;
    void remove(int id) override;

private:
    mutable Storage storage_;
};