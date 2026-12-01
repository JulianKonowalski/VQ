#pragma once

#include "vq/graphics/camera/ICamera.hpp"
#include "vq/graphics/transform/OrthographicProjectionTransform.hpp"

namespace vq::graphics::camera {

/*----------------------------------------------------------------------------*/

class OrthographicCamera final : public ICamera {
  public:
    OrthographicCamera(const float scale, const float far_clip_distance,
                       const float near_clip_distance,
                       const float viewport_aspect_ratio);
    ~OrthographicCamera() = default;

    OrthographicCamera(OrthographicCamera&& other);
    OrthographicCamera(const OrthographicCamera& other);
    OrthographicCamera& operator=(OrthographicCamera&& other);
    OrthographicCamera& operator=(const OrthographicCamera& other);

    inline transform::IProjectionTransform& get_projection_transform() override;
    inline const transform::IProjectionTransform&
    get_projection_transform() const override;

    inline glm::mat4 get_projection_matrix() override;
    inline glm::mat4 get_camera_matrix() override;

  private:
    transform::OrthographicProjectionTransform m_projection_transform;
};

/*----------------------------------------------------------------------------*/

inline transform::IProjectionTransform&
OrthographicCamera::get_projection_transform() {
    return m_projection_transform;
}

inline const transform::IProjectionTransform&
OrthographicCamera::get_projection_transform() const {
    return m_projection_transform;
}

inline glm::mat4 OrthographicCamera::get_projection_matrix() {
    return m_projection_transform.get_transform_matrix();
}

inline glm::mat4 OrthographicCamera::get_camera_matrix() {
    return m_projection_transform.get_transform_matrix() *
           m_view_transform.get_transform_matrix();
}

/*----------------------------------------------------------------------------*/

} // namespace vq::graphics::camera
