// Group 67
#include "model/grp_67_CourseMaterial.h"

#include <utility>

CourseMaterialCollection::CourseMaterialCollection(
    const CourseMaterialCollection& other) {
    materials_.reserve(other.materials_.size());
    for (const auto& material : other.materials_) {
        materials_.push_back(material->clone());
    }
}

CourseMaterialCollection& CourseMaterialCollection::operator=(
    const CourseMaterialCollection& other) {
    if (this == &other) {
        return *this;
    }

    CourseMaterialCollection copy(other);
    materials_.swap(copy.materials_);
    return *this;
}

void CourseMaterialCollection::add(const CourseMaterial& material) {
    materials_.push_back(material.clone());
}

std::size_t CourseMaterialCollection::size() const noexcept {
    return materials_.size();
}

const CourseMaterial& CourseMaterialCollection::at(std::size_t index) const {
    return *materials_.at(index);
}
