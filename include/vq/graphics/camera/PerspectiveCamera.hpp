#pragma once

#include "vq/graphics/camera/ICamera.hpp"
#include "vq/graphics/transform/PerspectiveProjectionTransform.hpp"

namespace vq::graphics::camera {

/*----------------------------------------------------------------------------*/

class PerspectiveCamera final : public ICamera {
  public:
    PerspectiveCamera(const float field_of_view, const float far_clip_distance,
                      const float near_clip_distance,
                      const float viewport_aspect_ratio);
    ~PerspectiveCamera() = default;

    PerspectiveCamera(PerspectiveCamera&& other);
    PerspectiveCamera(const PerspectiveCamera& other);
    PerspectiveCamera& operator=(PerspectiveCamera&& other);
    PerspectiveCamera& operator=(const PerspectiveCamera& other);

    inline transform::IProjectionTransform& get_projection_transform() override;
    inline const transform::IProjectionTransform&
    get_projection_transform() const override;

    inline glm::mat4 get_projection_matrix() override;
    inline glm::mat4 get_camera_matrix() override;

  private:
    transform::PerspectiveProjectionTransform m_projection_transform;
};

/*----------------------------------------------------------------------------*/

inline transform::IProjectionTransform&
PerspectiveCamera::get_projection_transform() {
    return m_projection_transform;
}

inline const transform::IProjectionTransform&
PerspectiveCamera::get_projection_transform() const {
    return m_projection_transform;
}

inline glm::mat4 PerspectiveCamera::get_projection_matrix() {
    return m_projection_transform.get_transform_matrix();
}

inline glm::mat4 PerspectiveCamera::get_camera_matrix() {
    return m_projection_transform.get_transform_matrix() *
           m_view_transform.get_transform_matrix();
}

/*----------------------------------------------------------------------------*/

} // namespace vq::graphics::camera
