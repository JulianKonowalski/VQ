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
    Renderer();
    ~Renderer() = default;

    void render(scene_graph::Scene& scene, camera::ICamera& camera);
};

/*----------------------------------------------------------------------------*/

} // namespace vq::graphics::renderer
