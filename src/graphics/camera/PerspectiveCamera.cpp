#include "vq/graphics/camera/PerspectiveCamera.hpp"

namespace vq::graphics::camera {

/*----------------------------------------------------------------------------*/

PerspectiveCamera::PerspectiveCamera()
    : m_projection_transform(40.0f, 100.0f, 0.1f, 600.0f / 800.0f) {}

/*----------------------------------------------------------------------------*/

PerspectiveCamera::PerspectiveCamera(PerspectiveCamera&& other)
    : ICamera(std::move(other)),
      m_projection_transform(std::move(other.m_projection_transform)) {}

/*----------------------------------------------------------------------------*/

PerspectiveCamera::PerspectiveCamera(const PerspectiveCamera& other)
    : ICamera(other), m_projection_transform(other.m_projection_transform) {}

/*----------------------------------------------------------------------------*/

PerspectiveCamera& PerspectiveCamera::operator=(PerspectiveCamera&& other) {
    m_projection_transform = std::move(other.m_projection_transform);
    ICamera::operator=(std::move(other));
    return *this;
}

/*----------------------------------------------------------------------------*/

PerspectiveCamera&
PerspectiveCamera::operator=(const PerspectiveCamera& other) {
    m_projection_transform = other.m_projection_transform;
    ICamera::operator=(other);
    return *this;
}

/*----------------------------------------------------------------------------*/

} // namespace vq::graphics::camera
