#include "vq/graphics/camera/PerspectiveCamera.hpp"

namespace vq::graphics::camera {

/*----------------------------------------------------------------------------*/

PerspectiveCamera::PerspectiveCamera(const float field_of_view,
                                     const float far_clip_distance,
                                     const float near_clip_distance,
                                     const float viewport_aspect_ratio)
    : m_projection_transform(field_of_view, far_clip_distance,
                             near_clip_distance, viewport_aspect_ratio) {}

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
