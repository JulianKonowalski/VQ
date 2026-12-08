#pragma once

#include "vq/graphics/camera/ICamera.hpp"
#include "vq/graphics/scene_graph/Scene.hpp"

namespace vq::graphics::renderer {

/*----------------------------------------------------------------------------*/

/**
 * This is EXTREMELY primitive - for now I just want it to render something,
 * hiding the OpenGL API
 */
class Renderer final {
  public:
    Renderer(const int viewport_width, const int viewport_height);
    ~Renderer() = default;

    inline int get_viewport_width() const;
    inline int get_viewport_height() const;

    inline void set_viewport_width(const int viewport_width);
    inline void set_viewport_height(const int viewport_height);

    void render(scene_graph::Scene& scene, camera::ICamera& camera);

  private:
    int m_viewport_width;
    int m_viewport_height;
    int m_frame_index = 0;
};

/*----------------------------------------------------------------------------*/

inline int Renderer::get_viewport_width() const { return m_viewport_width; }

inline int Renderer::get_viewport_height() const { return m_viewport_height; }

inline void Renderer::set_viewport_width(const int viewport_width) {
    m_viewport_width = viewport_width;
}

inline void Renderer::set_viewport_height(const int viewport_height) {
    m_viewport_height = viewport_height;
}

/*----------------------------------------------------------------------------*/
} // namespace vq::graphics::renderer
