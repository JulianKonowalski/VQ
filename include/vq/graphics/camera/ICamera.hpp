#pragma once

#include "vq/graphics/transform/IProjectionTransform.hpp"
#include "vq/graphics/transform/ViewTransform.hpp"

namespace vq::graphics::camera {

/*----------------------------------------------------------------------------*/

class ICamera {
  public:
    ICamera();
    ~ICamera() = default;

    ICamera(ICamera&& other);
    ICamera(const ICamera& other);
    ICamera& operator=(ICamera&& other);
    ICamera& operator=(const ICamera& other);

    inline transform::RotateTransform& get_rotate_transform();
    inline transform::TranslateTransform& get_translate_transform();

    inline const transform::ViewTransform& get_view_transform() const;
    inline const transform::RotateTransform& get_rotate_transform() const;
    inline const transform::TranslateTransform& get_translate_transform() const;

    inline glm::mat4 get_view_matrix();

    virtual inline transform::IProjectionTransform&
    get_projection_transform() = 0;
    virtual inline const transform::IProjectionTransform&
    get_projection_transform() const = 0;

    virtual inline glm::mat4 get_projection_matrix() = 0;
    virtual inline glm::mat4 get_camera_matrix()     = 0;

  protected:
    transform::RotateTransform m_rotate_transform;
    transform::TranslateTransform m_translate_transform;
    transform::ViewTransform m_view_transform;
};

/*----------------------------------------------------------------------------*/

inline transform::RotateTransform& ICamera::get_rotate_transform() {
    return m_rotate_transform;
}

inline transform::TranslateTransform& ICamera::get_translate_transform() {
    return m_translate_transform;
}

inline const transform::ViewTransform& ICamera::get_view_transform() const {
    return m_view_transform;
}

inline const transform::RotateTransform& ICamera::get_rotate_transform() const {
    return m_rotate_transform;
}

inline const transform::TranslateTransform&
ICamera::get_translate_transform() const {
    return m_translate_transform;
}

inline glm::mat4 ICamera::get_view_matrix() {
    return m_view_transform.get_transform_matrix();
}

/*----------------------------------------------------------------------------*/

} // namespace vq::graphics::camera
