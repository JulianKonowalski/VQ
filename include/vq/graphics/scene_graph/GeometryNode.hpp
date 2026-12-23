#pragma once

#include "vq/core/resource/ResourceManager.hpp"
#include "vq/graphics/geometry/Geometry.hpp"
#include "vq/graphics/material/PhysicalMaterial.hpp"
#include "vq/graphics/scene_graph/INode.hpp"

namespace vq::graphics::scene_graph {

/*----------------------------------------------------------------------------*/

class GeometryNode final : public INode {
  public:
    GeometryNode(core::resource::ResourceHandle<geometry::Geometry>&&
                     geometry_resource_handle,
                 const material::PhysicalMaterial& material,
                 const std::string& name);
    ~GeometryNode() override = default;

    /** TODO: implement this */
    GeometryNode(GeometryNode&& other)                 = delete;
    GeometryNode(const GeometryNode& other)            = delete;
    GeometryNode& operator=(GeometryNode&& other)      = delete;
    GeometryNode& operator=(const GeometryNode& other) = delete;

    // inline const geometry::Geometry& get_geometry() const;
    inline const material::PhysicalMaterial& get_material() const;

  private:
    // const core::resource::ResourceHandle<geometry::Geometry>
    //     m_geometry_resource_handle;
    const material::PhysicalMaterial& m_material;
};

/*----------------------------------------------------------------------------*/

// inline const geometry::Geometry& GeometryNode::get_geometry() const {
//     return m_geometry_resource_handle.get();
// }

inline const material::PhysicalMaterial& GeometryNode::get_material() const {
    return m_material;
}

/*----------------------------------------------------------------------------*/

} // namespace vq::graphics::scene_graph
