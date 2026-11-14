// Group 67
#pragma once

#include <memory>
#include <string>
#include <vector>

class CourseMaterial {
public:
    virtual ~CourseMaterial() = default;
    virtual std::unique_ptr<CourseMaterial> clone() const = 0;
};

class CourseMaterialCollection {
public:
    CourseMaterialCollection() = default;
    CourseMaterialCollection(const CourseMaterialCollection& other);
    CourseMaterialCollection& operator=(const CourseMaterialCollection& other);
    CourseMaterialCollection(CourseMaterialCollection&&) noexcept = default;
    CourseMaterialCollection& operator=(CourseMaterialCollection&&) noexcept = default;

    void add(const CourseMaterial& material);
    std::size_t size() const noexcept;
    const CourseMaterial& at(std::size_t index) const;

private:
    std::vector<std::unique_ptr<CourseMaterial>> materials_;
};
