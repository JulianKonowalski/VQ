#include "vq/graphics/camera/ICamera.hpp"

namespace vq::graphics::camera {

/*----------------------------------------------------------------------------*/

ICamera::ICamera()
    : m_view_transform(m_rotate_transform, m_translate_transform) {}

/*----------------------------------------------------------------------------*/

ICamera::ICamera(ICamera&& other)
    : m_rotate_transform(std::move(other.m_rotate_transform)),
      m_translate_transform(std::move(other.m_translate_transform)),
      m_view_transform(m_rotate_transform, m_translate_transform) {}

/*----------------------------------------------------------------------------*/

ICamera::ICamera(const ICamera& other)
    : m_rotate_transform(other.m_rotate_transform),
      m_translate_transform(other.m_translate_transform),
      m_view_transform(m_rotate_transform, m_translate_transform) {}

/*----------------------------------------------------------------------------*/

ICamera& ICamera::operator=(ICamera&& other) {
    m_translate_transform = std::move(other.m_translate_transform);
    m_rotate_transform    = std::move(other.m_rotate_transform);
    m_view_transform.set_rotate_transform(m_rotate_transform);
    m_view_transform.set_translate_transform(m_translate_transform);
    return *this;
}

/*----------------------------------------------------------------------------*/

ICamera& ICamera::operator=(const ICamera& other) {
    m_translate_transform = other.m_translate_transform;
    m_rotate_transform    = other.m_rotate_transform;
    m_view_transform.set_translate_transform(m_translate_transform);
    m_view_transform.set_rotate_transform(m_rotate_transform);
    return *this;
}

/*----------------------------------------------------------------------------*/

} // namespace vq::graphics::camera
