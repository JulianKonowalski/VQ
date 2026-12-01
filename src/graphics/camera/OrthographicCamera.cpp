#include "vq/graphics/camera/OrthographicCamera.hpp"

namespace vq::graphics::camera {

/*----------------------------------------------------------------------------*/

OrthographicCamera::OrthographicCamera(const float scale,
                                       const float far_clip_distance,
                                       const float near_clip_distance,
                                       const float viewport_aspect_ratio)
    : m_projection_transform(scale, far_clip_distance, near_clip_distance,
                             viewport_aspect_ratio) {}

/*----------------------------------------------------------------------------*/

OrthographicCamera::OrthographicCamera(OrthographicCamera&& other)
    : ICamera(std::move(other)),
      m_projection_transform(std::move(other.m_projection_transform)) {}

/*----------------------------------------------------------------------------*/

OrthographicCamera::OrthographicCamera(const OrthographicCamera& other)
    : ICamera(other), m_projection_transform(other.m_projection_transform) {}

/*----------------------------------------------------------------------------*/

OrthographicCamera& OrthographicCamera::operator=(OrthographicCamera&& other) {
    m_projection_transform = std::move(other.m_projection_transform);
    ICamera::operator=(std::move(other));
    return *this;
}

/*----------------------------------------------------------------------------*/

OrthographicCamera&
OrthographicCamera::operator=(const OrthographicCamera& other) {
    m_projection_transform = other.m_projection_transform;
    ICamera::operator=(other);
    return *this;
}

/*----------------------------------------------------------------------------*/

} // namespace vq::graphics::camera
